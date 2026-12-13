import { execFileSync } from "node:child_process";
import { mkdirSync, readFileSync, writeFileSync } from "node:fs";
import path from "node:path";
import type { ExtensionAPI } from "@earendil-works/pi-coding-agent";

const MAIN_REPO = "/root/projects/Nicktoons_Unite_Decomp";

const HACK_PATTERNS: Array<[RegExp, string]> = [
	[/\bVARIANT\b/, "leftover VARIANT block"],
	[/\bvolatile\b/, "volatile"],
	[/\bregister\b/, "register"],
	[/#\s*pragma\b/, "#pragma"],
	[/noinline|__attribute__|__attribute\b/, "attribute/noinline"],
	[/\bgoto\b/, "goto"],
	[/while\s*\(\s*0\s*\)/, "do-while(0)"],
];

function stripLineComments(line: string): string {
	const trimmed = line.trimStart();
	if (trimmed.startsWith("//") || trimmed.startsWith("*")) return "";
	let out = "";
	let inStr: string | null = null;
	for (let i = 0; i < line.length; i++) {
		const ch = line[i];
		if (inStr) {
			if (ch === "\\" && i + 1 < line.length) {
				i++;
				continue;
			}
			if (ch === inStr) inStr = null;
			continue;
		}
		if (ch === '"' || ch === "'") {
			inStr = ch;
			continue;
		}
		if (ch === "/" && line[i + 1] === "/") break;
		if (ch === "/" && line[i + 1] === "*") {
			const end = line.indexOf("*/", i + 2);
			if (end === -1) break;
			i = end + 1;
			continue;
		}
		out += ch;
	}
	return out;
}

function isAllowedWritePath(rawPath: string, wt: string, unit: string): boolean {
	const resolved = path.resolve(wt, rawPath);
	const rel = path.relative(wt, resolved);
	if (!rel.startsWith("..") && !path.isAbsolute(rel)) {
		if (rel === `src/${unit}.cpp`) return true;
		if (rel === "config/GNOE78/symbols.txt") return true;
		if (rel === `docs/units/${unit}.md` || rel === "docs/unit_notes.md") return true;
		if (rel.startsWith("include/") && !rel.endsWith(".orig")) return true;
		return false;
	}
	const tmpDir = process.env.TMPDIR || process.env.TMP || "/tmp";
	return (
		resolved.startsWith("/dev/shm/") ||
		resolved.startsWith("/tmp/") ||
		resolved.startsWith(path.resolve(tmpDir) + "/")
	);
}

function checkForbiddenBash(cmd: string, wt: string): string | null {
	if (/\bpermute\.py\b/.test(cmd)) {
		return "Blocked: tools/permute.py is forbidden in swarm workers.";
	}
	if (/\bgit\s+(commit|push|stash)\b/.test(cmd)) {
		return "Blocked: do not run git commit/push/stash in a swarm worktree.";
	}
	const mainMatch = cmd.match(/\/root\/projects\/Nicktoons_Unite_Decomp(?:\/[^\s"';&|()<>`$]*)?/g);
	if (mainMatch) {
		for (const p of mainMatch) {
			const ok =
				p.startsWith(`${MAIN_REPO}/.venv`) ||
				p.startsWith(`${MAIN_REPO}/build/tools`) ||
				p.startsWith(`${MAIN_REPO}/build/compilers`) ||
				p.startsWith(`${MAIN_REPO}/build/binutils`);
			if (!ok) {
				return `Blocked: work only inside your own worktree (${wt}), never ${MAIN_REPO}.`;
			}
		}
	}
	const wtMatches = cmd.match(/\/root\/projects\/nu-swarm\/fn\/wt\/[^\s"';&|()<>`$]*/g);
	if (wtMatches && wt) {
		for (const p of wtMatches) {
			if (p !== wt && !p.startsWith(`${wt}/`)) {
				return `Blocked: do not access other worktree ${p}; work only inside ${wt}.`;
			}
		}
	}
	return null;
}

function runPreflight(wt: string, unit: string): string[] {
	const problems: string[] = [];
	try {
		const status = execFileSync("git", ["status", "--porcelain", "--", "src", "include", "config", "docs"], {
			cwd: wt,
			encoding: "utf8",
		}).trimEnd();
		if (!status) return [];

		const changedFiles: string[] = [];
		const badPaths: string[] = [];
		for (const line of status.split("\n")) {
			if (!line.trim()) continue;
			const p = line.slice(3).split(" -> ").pop()!.trim();
			changedFiles.push(p);
			if (
				p !== `src/${unit}.cpp` &&
				p !== "config/GNOE78/symbols.txt" &&
				p !== `docs/units/${unit}.md` &&
				p !== "docs/unit_notes.md" &&
				!(p.startsWith("include/") && !p.endsWith(".orig"))
			) {
				badPaths.push(p);
			}
		}
		if (badPaths.length > 0) {
			problems.push(`Forbidden modified paths (revert them): ${badPaths.join(", ")}`);
		}

		// Scan unit source directly for leftover #if VARIANT lines
		const unitSrc = path.join(wt, `src/${unit}.cpp`);
		try {
			const srcLines = readFileSync(unitSrc, "utf8").split("\n");
			const variantLines: number[] = [];
			srcLines.forEach((l, idx) => {
				if (/^\s*#\s*(if|elif|ifdef|ifndef)\b.*\bVARIANT\b/.test(l)) {
					variantLines.push(idx + 1);
				}
			});
			if (variantLines.length > 0) {
				problems.push(
					`Leftover #if VARIANT blocks in src/${unit}.cpp (lines ${variantLines.slice(0, 6).join(", ")}). Remove them and keep only the clean winning code.`,
				);
			}
		} catch {
			// ignore unreadable
		}

		// Scan added diff lines in src/ and include/ for obvious gate-rejected hacks
		const codeFiles = changedFiles.filter((p) => p.startsWith("src/") || p.startsWith("include/"));
		if (codeFiles.length > 0) {
			const diff = execFileSync("git", ["diff", "-U0", "HEAD", "--", ...codeFiles], {
				cwd: wt,
				encoding: "utf8",
				maxBuffer: 4 * 1024 * 1024,
			});
			const hits: string[] = [];
			for (const line of diff.split("\n")) {
				if (!line.startsWith("+") || line.startsWith("+++")) continue;
				const code = stripLineComments(line.slice(1));
				if (!code.trim()) continue;
				for (const [pat, label] of HACK_PATTERNS) {
					if (pat.test(code)) {
						hits.push(`${label}: ${line.slice(1).trim().slice(0, 80)}`);
						break;
					}
				}
				if (hits.length >= 5) break;
			}
			if (hits.length > 0) {
				problems.push(`Gate-rejected hack pattern(s) in added lines:\n- ${hits.join("\n- ")}`);
			}
		}
	} catch {
		// don't block exit on preflight errors
	}
	return problems;
}

export default function swarmWorkerGuard(pi: ExtensionAPI) {
	const maxBashChars = Number(process.env.SWARM_MAX_BASH_CHARS ?? 12000);
	const warnTurn = Number(process.env.SWARM_WARN_TURN ?? 60);
	const maxTurns = Number(process.env.SWARM_MAX_TURNS ?? 80);
	const hardStopTurn = maxTurns + 8;

	let turns = 0;
	let warnedSoft = false;
	let warnedMax = false;
	let preflightNudges = 0;
	let outputSeq = 0;

	pi.on("tool_call", async (event, ctx) => {
		const wt = process.env.SWARM_WT || ctx.cwd;
		const unit = process.env.SWARM_UNIT || "";
		const input = (event.input ?? {}) as Record<string, unknown>;

		if (event.toolName === "bash" && typeof input.command === "string") {
			const blocked = checkForbiddenBash(input.command, wt);
			if (blocked) return { block: true, reason: blocked };
		}

		if (unit && (event.toolName === "edit" || event.toolName === "write") && typeof input.path === "string") {
			if (!isAllowedWritePath(input.path, wt, unit)) {
				return {
					block: true,
					reason: `Blocked: only src/${unit}.cpp, include/*, config/GNOE78/symbols.txt, docs/units/${unit}.md, or temp files may be edited.`,
				};
			}
		}
		return undefined;
	});

	pi.on("tool_result", async (event) => {
		if (event.toolName !== "bash") return undefined;
		const textParts = event.content.filter(
			(c): c is { type: "text"; text: string } => c.type === "text" && typeof c.text === "string",
		);
		if (textParts.length === 0) return undefined;
		const full = textParts.map((c) => c.text).join("\n");
		if (full.length <= maxBashChars) return undefined;

		outputSeq += 1;
		const tmpRoot = process.env.TMPDIR || process.env.TMP || "/tmp";
		let savedNote = "";
		try {
			mkdirSync(tmpRoot, { recursive: true });
			const outPath = path.join(tmpRoot, `pi-bash-${outputSeq}.txt`);
			writeFileSync(outPath, full, "utf8");
			savedNote = ` Full output saved to ${outPath}.`;
		} catch {
			// ignore save errors
		}

		const head = full.slice(0, 6000);
		const tail = full.slice(-4000);
		const omitted = full.length - head.length - tail.length;
		const clipped =
			`${head}\n\n... [${omitted} chars omitted to protect context.${savedNote} Use grep/read with offset+limit or fncmp -q.] ...\n\n${tail}`;
		return { content: [{ type: "text", text: clipped }] };
	});

	pi.on("turn_end", async (event, ctx) => {
		turns += 1;
		if (turns >= hardStopTurn) {
			ctx.abort();
			return undefined;
		}
		if (!warnedSoft && turns >= warnTurn) {
			warnedSoft = true;
			return {
				entries: [
					...event.entries,
					{
						type: "custom_message",
						customType: "swarm-turn-warn",
						content:
							`Turn budget notice (${turns}/${maxTurns}): stop experimenting on stuck functions, revert any unverified edits, strip all #if VARIANT blocks, run final fncmp --all -q and ninja, then reply.`,
						display: false,
					},
				],
			};
		}
		if (!warnedMax && turns >= maxTurns) {
			warnedMax = true;
			return {
				entries: [
					...event.entries,
					{
						type: "custom_message",
						customType: "swarm-turn-limit",
						content:
							`Turn budget reached (${turns}/${maxTurns}). Finish now: revert any function that does not VERIFY, strip #if VARIANT blocks, run final fncmp --all -q and ninja check, and give your short final reply.`,
						display: false,
					},
				],
			};
		}
		return undefined;
	});

	pi.on("agent_before_settle", async (event, ctx) => {
		if (preflightNudges >= 2 || turns >= hardStopTurn - 2) return undefined;
		const wt = process.env.SWARM_WT || ctx.cwd;
		const unit = process.env.SWARM_UNIT || "";
		if (!unit) return undefined;

		const problems = runPreflight(wt, unit);
		if (problems.length === 0) return undefined;

		preflightNudges += 1;
		return {
			entries: [
				...event.entries,
				{
					type: "custom_message",
					customType: "swarm-preflight",
					content:
						`Preflight check failed (gate.py will reject this patch unless fixed):\n${problems.join("\n")}\nFix the issue(s), re-verify with fncmp --all -q and ninja, then reply.`,
					display: false,
				},
			],
			continue: true,
		};
	});
}

// Writes Ghidra's functions as decomp-toolkit symbols.txt lines.
// Section names follow config/GNOE78/splits.txt: .init, .text (main.dol code), .vmtext.
// Usage (headless): -postScript ExportDtkSymbols.java OUT_FILE
//@category NicktoonsUnite
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import java.io.PrintWriter;

public class ExportDtkSymbols extends GhidraScript {
	private String sectionOf(long addr) {
		if (addr >= 0x7F004000L && addr < 0x7F604000L) return ".vmtext";
		if (addr >= 0x80003100L && addr < 0x800034A0L) return ".init";
		if (addr >= 0x800034A0L && addr < 0x80042480L) return ".text";
		return null;
	}

	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		int count = 0;
		try (PrintWriter out = new PrintWriter(args[0])) {
			for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
				long start = f.getEntryPoint().getOffset();
				String section = sectionOf(start);
				if (section == null) continue;
				// Only the contiguous part from the entry point; Ghidra may attach
				// far-away chunks to a function, which dtk can't represent.
				var range = f.getBody().getRangeContaining(f.getEntryPoint());
				long size = range.getMaxAddress().getOffset() + 1 - start;
				// Skip entries that aren't real code (e.g. a function Ghidra put on
				// zero padding) or that dtk can't write as whole instructions.
				var first = getInstructionAt(f.getEntryPoint());
				if (first == null || first.getBytes()[0] == 0 && first.getBytes()[1] == 0
						|| size % 4 != 0 || size == 0) {
					println(String.format("skipped %s at %08X size 0x%X", f.getName(), start, size));
					continue;
				}
				// Ghidra's own made-up names (FUN_x, thunk_FUN_x) aren't unique enough for a linker.
				String name = f.getName().contains("FUN_")
					? String.format("fn_%08X", start) : f.getName();
				out.printf("%s = %s:0x%08X; // type:function size:0x%X%n", name, section, start, size);
				count++;
			}
		}
		println("wrote " + count + " functions to " + args[0]);
	}
}

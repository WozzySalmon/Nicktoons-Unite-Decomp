#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import hashlib
import subprocess
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GNOE78",  # 0: Nicktoons Unite! (USA)
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
# The game was built with SN Systems ProDG (GCC), and most of its code lives in
# files/vmtext.bin. Upstream decomp-toolkit can't handle either, so the build uses
# a patched copy made by tools/build_dtk.sh (see tools/dtk-prodg.patch).
DTK_PRODG = args.build_dir / "tools" / "dtk-prodg"
config.dtk_path = args.dtk or DTK_PRODG
if args.dtk is None and not DTK_PRODG.exists():
    sys.exit(f"{DTK_PRODG} not found. Run tools/build_dtk.sh first.")
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.9.1"  # Unused: see DTK_PRODG above
config.objdiff_tag = "v3.8.3"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.2.0"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
# The DOL is linked with the SN linker (ngcld) and a GNU-style linker script.
# Metrowerks' linker can't reproduce the layout (.vmtext at 0x7F004000, and
# .sdata2 reached through r13).
config.prodg_ldscript = Path("config") / config.version / "ldscript.ld"
config.ldflags = []

# The build works on a combined DOL: main.dol plus files/vmtext.bin (its code as
# .vmtext, and its .ctors/.dtors lists). Make it from the disc files if it is
# missing, or if it doesn't have the hash config.yml expects (an older layout).
orig_dir = Path("orig") / config.version
combined_dol = orig_dir / "main_vm.dol"
expected_hash = next(
    line.split()[1] for line in open(config.config_path) if line.startswith("hash:")
)
if not combined_dol.exists() or hashlib.sha1(combined_dol.read_bytes()).hexdigest() != expected_hash:
    main_dol, vmtext = orig_dir / "sys" / "main.dol", orig_dir / "files" / "vmtext.bin"
    if not main_dol.exists() or not vmtext.exists():
        sys.exit(f"Put the disc's sys/main.dol and files/vmtext.bin in {orig_dir}/ (see README.md)")
    subprocess.run([sys.executable, "tools/vmdol.py", "merge", main_dol, vmtext, combined_dol], check=True)

# After linking, split the combined DOL back into main.dol and vmtext.bin.
# build.sha1 checks those two files against the retail ones.
build_out = config.build_dir / config.version
config.custom_build_rules = [
    {
        "name": "vmdol_split",
        "command": "$python tools/vmdol.py split $in $out",
        "description": "SPLIT $in",
    },
]
config.custom_build_steps = {
    "post-build": [
        {
            "rule": "vmdol_split",
            "inputs": build_out / "main_vm.dol",
            "outputs": [build_out / "main.dol", build_out / "vmtext.bin"],
            "implicit": Path("tools/vmdol.py"),
        },
    ],
}

# Use for any additional files that should cause a re-configure when modified
# configure.py reads class_stubs.txt to list the stub units.
config.reconfig_deps = [Path("config/GNOE78/class_stubs.txt")]

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Flags for the game code, compiled with SN Systems ProDG (ngccc, GCC 2.95).
# Only -O2 is confirmed so far; see docs/compiler.md.
cflags_game = [
    "-O2",
    # Without this, vtables go to .gnu.linkonce.d.* (writable data) and inline
    # functions to .gnu.linkonce.t.*; the game has its vtables in .rodata.
    "-fno-weak",
    # Template repository: each template instance is emitted once, as a global
    # function, in the unit the original link step chose (see tools/prodg_cc.py).
    "-frepo",
    # An inline template function the repository didn't give this unit is an
    # external reference, not a local copy: the original's second copies of a
    # template vtable point at the one global destructor (docs/prodg_notes.md).
    "-fno-implicit-inline-templates",
    "-Iinclude",
    f"-Ibuild/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# The same without the template repository, for a unit whose template static
# data members the original has as common symbols with a sentry counter in its
# static initialiser (toshi/TGlobalEmitter.cpp): -frepo gives a plain object.
cflags_game_norepo = [flag for flag in cflags_game if flag != "-frepo"]

# With -ffast-math, for the source files the original built with it (see
# docs/compiler.md, "-ffast-math in some files"): their floating-point
# branches are reversed outright (a loop's first test is the reverse of its
# last one), which plain -O2 never does, and with the flag they match. The
# other files don't use it: it breaks matching functions there (it also
# reorders float arithmetic).
cflags_game_fastmath = [*cflags_game, "-ffast-math"]

# Metrowerks flags, for Nintendo's SDK (built by Nintendo with CodeWarrior).
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# Version of the ProDG compiler used for the game code. Not settled yet:
# libsn in main.dol reports version 58. See docs/compiler.md.
PRODG_VERSION = "ProDG/3.7"
config.linker_version = PRODG_VERSION


# Helper function for the game's own code (ProDG)
# Game code goes in vmtext.bin, which the linker script builds from .vmtext
# sections, so the compiled .text is renamed to .vmtext.
def GameLib(lib_name: str, objects: List[Object], category: str = "game") -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": PRODG_VERSION,
        "cflags": cflags_game,
        "progress_category": category,
        "rename_sections": {".text": ".vmtext"},
        "objects": objects,
    }


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }




Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
# Add objects here as units get source files (unit names are in
# config/GNOE78/splits.txt). Everything else is built from the original bytes.
config.libs = [
    GameLib(
        "game",
        [
            Object(Matching, "game/AApplication.cpp"),
            Object(Matching, "game/ALoadTimeProfiler.cpp"),
            Object(Matching, "game/Unk7F00668C.cpp"),
            Object(Matching, "game/AModelViewState.cpp"),
            Object(Matching, "game/TUnk7F0147DC.cpp"),
            Object(Matching, "game/ADialogHudElement.cpp"),
            Object(Matching, "game/Unk7F015224.cpp"),
            Object(Matching, "game/AHudElement.cpp"),
            Object(Matching, "game/AWeaponGhostBaton.cpp"),
            Object(Matching, "game/AWeaponGhostCutlass.cpp"),
            Object(Matching, "game/AWeaponGhostMace.cpp"),
            Object(Matching, "game/AAnimationBreakpointAnimation.cpp"),
            Object(Matching, "game/AAnimationBreakpointDebug.cpp"),
            Object(Matching, "game/AAnimationBreakpointFrame.cpp"),
            Object(Matching, "game/ARandom.cpp"),
            Object(Matching, "game/ANavigatingComponent.cpp"),
            Object(Matching, "game/ANTEntityComponent.cpp"),
            Object(Matching, "game/AParticleEmitStrategy.cpp"),
            Object(Matching, "game/AMotorComponent.cpp"),
            Object(Matching, "game/AStaticMotor.cpp"),
            Object(NonMatching, "game/Unk7F0B6614.cpp"),
            Object(NonMatching, "game/AEnemy.cpp"),
            Object(Matching, "game/Unk7F0C0AE4.cpp"),
            Object(Matching, "game/AEnemyBehaviour.cpp"),
            Object(Matching, "game/AParticleTest.cpp"),
            Object(Matching, "game/AParticleAgeFractionTest.cpp"),
            Object(Matching, "game/AParticleFractionTest.cpp"),
            Object(Matching, "game/Unk7F0873E0.cpp"),
            Object(Matching, "game/Unk7F087768.cpp"),
            Object(Matching, "game/Unk7F087F70.cpp"),
            Object(Matching, "game/Unk7F0882E4.cpp"),
            Object(NonMatching, "game/Unk7F08861C.cpp"),
            Object(NonMatching, "game/Unk7F0895D8.cpp"),
            Object(Matching, "game/Unk7F0899C0.cpp"),
            Object(Matching, "game/Unk7F089CDC.cpp"),
            Object(Matching, "game/Unk7F08A78C.cpp"),
            Object(Matching, "game/Unk7F08AB2C.cpp"),
            Object(Matching, "game/Unk7F08ADB0.cpp"),
            Object(Matching, "game/Unk7F08B260.cpp"),
            Object(Matching, "game/TUnk7F202744.cpp"),
            Object(NonMatching, "game/TUnk7F2029D8.cpp"),
            Object(Matching, "game/TUnk7F203068.cpp"),
            Object(Matching, "game/TUnk7F2034D0.cpp"),
            Object(Matching, "game/TUnk7F203B2C.cpp"),
            Object(NonMatching, "game/TUnk7F203F38.cpp"),
            Object(Matching, "game/TUnk7F204B5C.cpp"),
            Object(Matching, "game/TUnk7F204C60.cpp"),
            Object(NonMatching, "game/TUnk7F204E20.cpp"),
            Object(NonMatching, "game/TUnk80195DE0.cpp"),
            Object(NonMatching, "game/TUnk7F20A894.cpp"),
            Object(Matching, "game/TUnk7F20B0CC.cpp"),
            Object(NonMatching, "game/TUnk7F20B2E8.cpp"),
            Object(Matching, "game/TUnk7F20BF94.cpp"),
            Object(Matching, "game/TUnk7F20C4B8.cpp"),
            Object(NonMatching, "game/TUnk7F20CD9C.cpp"),
            Object(Matching, "game/TUnk7F20D7D0.cpp"),
            Object(NonMatching, "game/TUnk7F20DA24.cpp"),
            Object(Matching, "game/TUnk7F20E260.cpp"),
            Object(Matching, "game/TUnk7F20E4B0.cpp"),
            Object(NonMatching, "game/TUnk7F20E668.cpp"),
            Object(NonMatching, "game/TUnk7F20EFA4.cpp"),
            Object(Matching, "game/TUnk7F2107E0.cpp"),
            Object(Matching, "game/TUnk7F211480.cpp"),
            Object(Matching, "game/TUnk7F21171C.cpp"),
            Object(NonMatching, "game/TUnk7F211DF8.cpp"),
            Object(Matching, "game/TUnk7F213EE8.cpp"),
            Object(NonMatching, "game/TUnk7F214FF0.cpp"),
            Object(NonMatching, "game/TUnk7F215A70.cpp"),
            Object(NonMatching, "game/Unk7F21863C.cpp"),
            Object(Matching, "game/TUnk7F218C84.cpp"),
            Object(NonMatching, "game/Unk7F218EAC.cpp"),
            Object(NonMatching, "game/Unk7F219740.cpp"),
            Object(NonMatching, "game/Unk7F21A4EC.cpp"),
            Object(NonMatching, "game/Unk7F21B410.cpp"),
            Object(Matching, "game/Unk7F21BEE4.cpp"),
            Object(Matching, "game/Unk7F21C30C.cpp"),
            Object(NonMatching, "game/Unk7F21C73C.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/Unk7F21FFD0.cpp"),
            Object(NonMatching, "game/Unk7F2204E4.cpp", cflags=cflags_game_norepo),
            Object(NonMatching, "game/Unk7F221854.cpp"),
            Object(NonMatching, "game/Unk7F2220F8.cpp", cflags=cflags_game_norepo),
            Object(NonMatching, "game/Unk7F2247B0.cpp", cflags=cflags_game_norepo),
            Object(NonMatching, "game/Unk7F226548.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/TUnk7F229810.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/TUnk7F229A0C.cpp", cflags=cflags_game_norepo),
            Object(NonMatching, "game/TUnk7F229F98.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/AParticle.cpp"),
            Object(Matching, "game/AParticleSystemGeneric.cpp"),
            Object(Matching, "game/AParticleAffector.cpp"),
            Object(Matching, "game/AParticleAlpha.cpp"),
            Object(Matching, "game/AParticleAttractor.cpp"),
            Object(Matching, "game/AParticleColour.cpp"),
            Object(Matching, "game/AParticleDrag.cpp"),
            Object(Matching, "game/AParticleGravity.cpp"),
            Object(Matching, "game/AParticleScale.cpp"),
            Object(Matching, "game/AStaticInstanceShader.cpp"),
            Object(Matching, "game/AGrassShader.cpp"),
            Object(Matching, "game/ANTWorldShader.cpp"),
            Object(Matching, "game/AMoviePlayer.cpp"),
            Object(NonMatching, "game/ABINKMoviePlayer.cpp"),
            Object(Matching, "game/Main.cpp"),
            Object(Matching, "game/ALineShader.cpp"),
            Object(Matching, "game/AFXShader.cpp"),
            Object(Matching, "game/AWorldShader.cpp"),
            Object(Matching, "game/ASkinShader.cpp"),
            Object(Matching, "game/AWaterShader.cpp"),
            Object(Matching, "game/AGameState.cpp"),
            Object(Matching, "game/AFrontEndState.cpp"),
            Object(NonMatching, "game/AFrontEndMovieState.cpp"),
            Object(Matching, "game/AFrontEndPreLevelMovieState.cpp"),
            Object(Matching, "game/AFrontEndSplashState.cpp"),
            Object(Matching, "game/Unk7F0115C4.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/Unk7F0123BC.cpp"),
            Object(Matching, "game/ANTGameState.cpp"),
            Object(Matching, "game/AMiniGameState.cpp"),
            Object(Matching, "game/ASysShader.cpp"),
            Object(Matching, "game/AParticleAgeTest.cpp"),
            Object(Matching, "game/ASSeqFlag.cpp"),
            Object(Matching, "game/ACameraHelper.cpp"),
            Object(Matching, "game/AGUIInputContext.cpp"),
            Object(Matching, "game/Unk7F2847A4.cpp"),
            Object(Matching, "game/Unk7F28E5DC.cpp"),
            Object(Matching, "game/Unk7F298148.cpp"),
            Object(Matching, "game/Unk7F299E00.cpp"),
            Object(Matching, "game/Unk7F299EC0.cpp"),
            Object(Matching, "game/Unk7F29A52C.cpp"),
            Object(Matching, "game/TUnk7F2ABEBCEntry.cpp"),
            Object(Matching, "game/TUnkGUIElement.cpp"),
            Object(NonMatching, "game/T2GUIFont.cpp"),
            Object(Matching, "game/T2GUIFontManager.cpp"),
            Object(Matching, "game/Unk7F2AE338.cpp"),
            Object(Matching, "game/Unk7F2AE5C0.cpp"),
            Object(Matching, "game/Unk7F2AE894.cpp"),
            Object(Matching, "game/Unk7F2AE940.cpp"),
            Object(Matching, "game/Unk7F2AEBC4.cpp"),
            Object(Matching, "toshi/T2GUITransform.cpp"),
            Object(Matching, "game/Unk7F2AF70C.cpp"),
            Object(Matching, "game/Unk7F2AF838.cpp"),
            Object(Matching, "game/AGUIRenderObject.cpp"),
            Object(Matching, "game/AAnimationBreakpointSound.cpp"),
            Object(Matching, "game/ANTWorldGameState.cpp"),
            Object(Matching, "game/AWeaponGhostPhaseable.cpp"),
            Object(Matching, "game/ASSeqFade.cpp"),
            Object(Matching, "game/AParticleEmitSphere.cpp"),
            Object(Matching, "game/Unk7F0154C0.cpp"),
            Object(Matching, "game/Unk7F015928.cpp"),
            Object(Matching, "game/AVideoHudElement.cpp"),
            Object(Matching, "game/AProjectile.cpp"),
            Object(Matching, "game/AGUIGameHudChange.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ALineShaderHAL.cpp"),
            Object(Matching, "game/AGUIEffectManager.cpp"),
            Object(Matching, "game/ACameraCollisionEdge.cpp"),
            Object(NonMatching, "game/Unk7F06FAC0.cpp"),
            Object(NonMatching, "game/AParticleEmitLine.cpp"),
            Object(Matching, "game/AWeaponFlareGun.cpp"),
            Object(NonMatching, "game/AParticleEmitCone.cpp"),
            Object(Matching, "game/AParticleEmitRing.cpp"),
            Object(Matching, "game/Unk7F18ADD0.cpp"),
            Object(Matching, "game/Unk8008C860.cpp"),
            Object(Matching, "game/ATimmyWeapon.cpp"),
            Object(Matching, "game/AAISchedule.cpp"),
            Object(Matching, "game/AAIDefaultSchedules.cpp"),
            Object(NonMatching, "game/AParticleEmitBox.cpp"),
            Object(Matching, "game/TUnk7F01C4FC.cpp"),
            Object(NonMatching, "game/ALetterBoxHudElement.cpp"),
            Object(Matching, "game/TUnk7F026294.cpp"),
            Object(Matching, "game/AAnimationBreakpointParticles.cpp"),
            Object(Matching, "game/ASBL1SandyEscortState.cpp"),
            Object(Matching, "game/TUnk7F1D7108.cpp"),
            Object(NonMatching, "game/AGoddardSaveState.cpp"),
            Object(NonMatching, "game/AGUISoundFactory.cpp"),
            Object(Matching, "game/AGUISystem.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/AActorComponent.cpp"),
            Object(Matching, "game/AWeapon.cpp"),
            Object(Matching, "game/Unk7F006B28.cpp"),
            Object(Matching, "game/Unk7F006C0C.cpp"),
            Object(Matching, "game/AFrontEndMainMenuState.cpp"),
            Object(Matching, "game/ARespawnPoint.cpp"),
            Object(Matching, "game/AWeaponWaterSpray.cpp"),
            Object(Matching, "game/AJimmySchedule.cpp"),
            Object(NonMatching, "game/ALoadingScreenState.cpp"),
            Object(NonMatching, "game/AParticleEmitterMesh.cpp"),
            Object(Matching, "game/ANamedAnimationSet.cpp"),
            Object(NonMatching, "game/Unk7F024610.cpp"),
            Object(Matching, "game/AWeaponGhostFist.cpp"),
            Object(Matching, "game/Unk7F1F31EC.cpp"),
            Object(Matching, "game/Unk7F1EDF54.cpp"),
            Object(Matching, "game/Unk7F1F4734.cpp"),
            Object(NonMatching, "game/Unk7F1F53C4.cpp"),
            Object(Matching, "game/Unk7F1F5F20.cpp"),
            Object(Matching, "game/Unk7F1F6318.cpp"),
            Object(Matching, "game/Unk7F1F6434.cpp"),
            Object(Matching, "game/Unk7F1E6E18.cpp"),
            Object(Matching, "game/Unk7F1E1E94.cpp"),
            Object(Matching, "game/Unk7F1E20F8.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/Unk7F1E2298.cpp", cflags=cflags_game_fastmath),
            Object(NonMatching, "game/Unk7F1E28BC.cpp"),
            Object(Matching, "game/Unk7F1E3154.cpp"),
            Object(Matching, "game/Unk7F1E34B0.cpp"),
            Object(Matching, "game/Unk7F1E37D8.cpp"),
            Object(Matching, "game/Unk7F1F8024.cpp"),
            Object(Matching, "game/Unk7F1F8380.cpp"),
            Object(Matching, "game/Unk7F1F8550.cpp"),
            Object(NonMatching, "game/Unk7F1F8870.cpp"),
            Object(NonMatching, "game/Unk7F1E3E68.cpp"),
            Object(Matching, "game/Unk7F1E4F50.cpp"),
            Object(Matching, "game/Unk7F1E50DC.cpp"),
            Object(Matching, "game/Unk7F1E52B8.cpp"),
            Object(Matching, "game/Unk7F1E5474.cpp"),
            Object(NonMatching, "game/Unk7F1E5D34.cpp"),
            Object(Matching, "game/Unk7F1E8A5C.cpp"),
            Object(Matching, "game/Unk7F1E8EDC.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/Unk7F1E939C.cpp"),
            Object(NonMatching, "game/Unk7F1EA950.cpp"),
            Object(NonMatching, "game/Unk7F1F4810.cpp"),
            Object(Matching, "game/AShieldCrockerValve.cpp"),
            Object(Matching, "game/AActorCarl.cpp"),
            Object(Matching, "game/APropDoorTriggerOnce.cpp"),
            Object(Matching, "game/AZombieFemale.cpp"),
            Object(Matching, "game/ASyndicateGruntBomber.cpp"),
            Object(Matching, "game/APropDoorManual.cpp"),
            Object(Matching, "game/APropTriggerReverb.cpp"),
            Object(Matching, "game/ATimmyBehaviour.cpp"),
            Object(Matching, "game/AActorSam.cpp"),
            Object(Matching, "game/AGiantClamSchedule.cpp"),
            Object(Matching, "game/AProjectileRemedy.cpp"),
            Object(Matching, "game/ASyndicateGruntUWBomber.cpp"),
            Object(Matching, "game/ADoodleBobBehaviour.cpp"),
            Object(Matching, "game/APropShrinkableWithTrigger.cpp"),
            Object(Matching, "game/ACrystalFireCrack.cpp"),
            Object(Matching, "game/ADoomsdayTrooperUW.cpp"),
            Object(Matching, "game/ASyndicateGruntMelee.cpp"),
            Object(Matching, "game/ASyndicateGruntUWMelee.cpp"),
            Object(Matching, "game/AZombieFemale2.cpp"),
            Object(Matching, "game/AZombieMale.cpp"),
            Object(Matching, "game/ADoomsdayTrooperShieldedUW.cpp"),
            Object(Matching, "game/APickupHealth.cpp"),
            Object(Matching, "game/APropGlowStatic.cpp"),
            Object(Matching, "game/APickupNickToken.cpp"),
            Object(Matching, "game/AEnemyBoss.cpp"),
            Object(Matching, "game/Unk7F0C3DA8.cpp"),
            Object(Matching, "game/Unk7F0C4D80.cpp"),
            Object(Matching, "game/AActorGary.cpp"),
            Object(Matching, "game/APickupMegaHealth.cpp"),
            Object(Matching, "game/AActorWanda.cpp"),
            Object(Matching, "game/AActorGoddard.cpp"),
            Object(Matching, "game/AActorTucker.cpp"),
            Object(Matching, "game/APropTriggerEndLevel.cpp"),
            Object(Matching, "game/AActorCindy.cpp"),
            Object(Matching, "game/AActorWorld.cpp"),
            Object(Matching, "game/AJellyFishHarvesterBottom.cpp"),
            Object(Matching, "game/AActorSandy.cpp"),
            Object(Matching, "game/AActorJorgen.cpp"),
            Object(Matching, "game/AActorCosmo.cpp"),
            Object(Matching, "game/AAlarmLight.cpp"),
            Object(Matching, "game/ABobBehaviour.cpp"),
            Object(Matching, "game/ATimer.cpp"),
            Object(Matching, "game/ACalamitousCollisionEntity.cpp"),
            Object(Matching, "game/AMusicTrigger.cpp"),
            Object(Matching, "game/APickupMegaPower.cpp"),
            Object(Matching, "game/APickupNickTokenGold.cpp"),
            Object(Matching, "game/APickupNickTokenSilver.cpp"),
            Object(Matching, "game/APickupPower.cpp"),
            Object(Matching, "game/APropSoundEmitter.cpp"),
            Object(Matching, "game/APropTriggerText.cpp"),
            Object(Matching, "game/ATeleporterHelper.cpp"),
            Object(Matching, "game/AActorPatrick.cpp"),
            Object(Matching, "game/AAvoidanceBarrier.cpp"),
            Object(Matching, "game/ABikiniBottomRebelSchedule.cpp"),
            Object(Matching, "game/ABarrier.cpp"),
            Object(Matching, "game/AJimmyBehaviour.cpp"),
            Object(Matching, "game/APropDoorTrigger.cpp"),
            Object(Matching, "game/APropTriggerTogether.cpp"),
            Object(Matching, "game/APropTriggerWaypoint.cpp"),
            Object(Matching, "game/APropMiniGameTrigger.cpp"),
            Object(Matching, "game/AFxGlow.cpp"),
            Object(Matching, "game/Unk7F1F34B4.cpp"),
            Object(Matching, "game/AShieldCalamitous.cpp"),
            Object(Matching, "game/APropSectionRespawnPoint.cpp"),
            Object(Matching, "game/ADoomsdayTrooperShielded.cpp"),
            Object(Matching, "game/APropDoorToggle.cpp"),
            Object(Matching, "game/AJellyFishHarvesterSchedule.cpp"),
            Object(Matching, "game/APickupSolid.cpp"),
            Object(Matching, "game/AGoddardISDSchedule.cpp"),
            Object(Matching, "game/ADannyBehaviour.cpp"),
            Object(NonMatching, "game/Unk7F1B6EEC.cpp"),
            Object(Matching, "game/AAIWaypoint.cpp"),
            Object(Matching, "game/Unk7F012F1C.cpp"),
            Object(Matching, "game/Unk7F013380.cpp"),
            Object(NonMatching, "game/Unk7F1ABBCC.cpp"),
            Object(Matching, "game/Unk7F1EE4F8.cpp"),
            Object(Matching, "game/Unk7F1EE95C.cpp"),
            Object(Matching, "game/Unk7F1ACA78.cpp"),
            Object(Matching, "game/Unk7F1AD0C0.cpp"),
            Object(NonMatching, "game/Unk7F1E7DC8.cpp"),
            Object(Matching, "game/Unk7F1D8960.cpp"),
            Object(NonMatching, "game/Unk7F1D8D04.cpp"),
            Object(Matching, "game/Unk7F1E69A4.cpp"),
            Object(NonMatching, "game/Unk7F1DFF10.cpp"),
            Object(Matching, "game/Unk7F1E0AA8.cpp"),
            Object(Matching, "game/Unk7F1E0E88.cpp"),
            Object(Matching, "game/Unk7F1E14E0.cpp"),
            Object(NonMatching, "game/Unk7F1E16F0.cpp"),
            Object(NonMatching, "game/Unk7F1ED53C.cpp"),
            Object(NonMatching, "game/Unk7F0A8010.cpp"),
            Object(Matching, "game/Unk7F1E6C70.cpp"),
            Object(NonMatching, "game/AAIPath.cpp"),
            Object(Matching, "game/AActorHarvesterSuck.cpp"),
            Object(Matching, "game/AActorBoxGhost.cpp"),
            Object(Matching, "game/APropFlyThroughTrigger.cpp"),
            Object(Matching, "game/AFlyThroughState.cpp"),
            Object(Matching, "game/Unk7F1C84DC.cpp"),
            Object(Matching, "game/Unk7F1C86F0.cpp"),
            Object(NonMatching, "game/Unk7F1C8B04.cpp"),
            Object(Matching, "game/Unk7F1C9628.cpp"),
            Object(Matching, "game/Unk7F1C976C.cpp"),
            Object(Matching, "game/AInGameMainMenuState.cpp"),
            Object(Matching, "game/ABoxGhost.cpp"),
            Object(Matching, "game/ACrystalIce.cpp"),
            Object(Matching, "game/ACrystalCentre.cpp"),
            Object(Matching, "game/ACrystalFire.cpp"),
            Object(Matching, "game/ADoodleBobSchedule.cpp"),
            Object(Matching, "game/AGhostGeneric.cpp"),
            Object(Matching, "game/AShieldDoomsday.cpp"),
            Object(Matching, "game/AShieldCalamitousCrocker.cpp"),
            Object(Matching, "game/AShieldCalamitousPlankton.cpp"),
            Object(Matching, "game/AFleabotBossSchedule.cpp"),
            Object(Matching, "game/AMiniFleabotSchedule.cpp"),
            Object(Matching, "game/AJackFentonBehaviour.cpp"),
            Object(Matching, "game/ABikiniBottomRebelBehaviour.cpp"),
            Object(Matching, "game/AGorillaBehaviour.cpp"),
            Object(Matching, "game/AProjectileDrip.cpp"),
            Object(Matching, "game/APropTriggerAnimation.cpp"),
            Object(Matching, "game/APropSnapTo.cpp"),
            Object(Matching, "game/Unk7F1F2734.cpp"),
            Object(Matching, "game/AShieldInvulnerability.cpp"),
            Object(Matching, "game/AGorillaSchedule.cpp"),
            Object(Matching, "game/ACalamitousSchedule.cpp"),
            Object(Matching, "game/APlanktonSchedule.cpp"),
            Object(Matching, "game/ASanyEscortSchedule.cpp"),
            Object(Matching, "game/APhaseSoldierSchedule.cpp"),
            Object(Matching, "game/AVladSchedule.cpp"),
            Object(Matching, "game/AGhostRatSchedule.cpp"),
            Object(Matching, "game/APropPausedPlatform.cpp"),
            Object(Matching, "game/AGhostPirateBehaviour.cpp"),
            Object(Matching, "game/ADripEmitter.cpp"),
            Object(Matching, "game/AProjectilePocketPoofer.cpp"),
            Object(NonMatching, "game/AWaypointEntity.cpp"),
            Object(NonMatching, "game/AParticleEffectTrigger.cpp"),
            Object(Matching, "game/APropSwitch.cpp"),
            Object(Matching, "game/ASpriteShaderHAL.cpp"),
            Object(Matching, "game/AShieldCalamitousVlad.cpp"),
            Object(Matching, "game/APropPlayerTeleport.cpp"),
            Object(NonMatching, "game/APropDoorHold.cpp"),
            Object(Matching, "game/ACalamitousTurret.cpp"),
            Object(Matching, "game/APropTransporter.cpp"),
            Object(NonMatching, "game/AZombieSchedule.cpp"),
            Object(Matching, "game/ASyndicateGruntSchedule.cpp"),
            Object(Matching, "game/ASBL1BoulderChaseState.cpp"),
            Object(Matching, "game/ASBL1RebelFindingState.cpp"),
            Object(Matching, "game/AFxTorch.cpp"),
            Object(NonMatching, "game/AProjectileGhostFist.cpp", cflags=cflags_game_fastmath),
            Object(NonMatching, "game/AProjectileCrockerSpawnGrunt.cpp"),
            Object(Matching, "game/AProjectileFlareFalling.cpp"),
            Object(Matching, "game/AProjectileGhostRageVortex.cpp"),
            Object(Matching, "game/APropBall.cpp"),
            Object(Matching, "game/APropPrismMain.cpp"),
            Object(Matching, "game/APropSwitchSlam.cpp"),
            Object(Matching, "game/APropTutorial.cpp"),
            Object(Matching, "game/ASyndicateGruntW.cpp"),
            Object(Matching, "game/AWeaponShrinkGun.cpp"),
            Object(Matching, "game/AShieldPopper.cpp"),
            Object(Matching, "game/AWalkerSchedule.cpp"),
            Object(Matching, "game/AActorFlyingDutchmanShip.cpp"),
            Object(Matching, "game/AFlyingDutchman.cpp"),
            Object(Matching, "game/AHardDeathZone.cpp"),
            Object(Matching, "game/AJellyFishSchedule.cpp"),
            Object(Matching, "game/APickupLife.cpp"),
            Object(Matching, "game/APopperSchedule.cpp"),
            Object(Matching, "game/AProjectileAirBlastVortex.cpp"),
            Object(Matching, "game/Unk7F1F9CB0.cpp"),
            Object(Matching, "game/ACrystal.cpp"),
            Object(Matching, "game/APropTriggerSS.cpp"),
            Object(Matching, "game/Unk7F07496C.cpp"),
            Object(Matching, "game/Unk7F074A30.cpp"),
            Object(Matching, "game/Unk7F074A90.cpp"),
            Object(Matching, "game/AEntityAnimUnitTest.cpp"),
            Object(NonMatching, "game/AGhostRat.cpp"),
            Object(Matching, "game/AFreeCamera.cpp"),
            Object(NonMatching, "game/AAnimatableObject.cpp"),
            Object(Matching, "game/AGhostPirateSchedule.cpp"),
            Object(Matching, "game/ASandyBehaviourEscort.cpp"),
            Object(Matching, "game/AProjectileWaterBomb.cpp"),
            Object(Matching, "game/AShieldDanny.cpp"),
            Object(Matching, "game/AProjectileDebris.cpp"),
            Object(NonMatching, "game/AGUITextureFactory.cpp"),
            Object(NonMatching, "game/AAINavigator.cpp"),
            Object(Matching, "game/AFairy.cpp"),
            Object(Matching, "game/APlayerInputComponent.cpp"),
            Object(NonMatching, "game/AProjectileAirBlast.cpp"),
            Object(NonMatching, "game/APropFleabossGenerator.cpp"),
            Object(NonMatching, "game/APropSeesaw.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/TUnk7F1F69B8.cpp"),
            Object(Matching, "game/TUnk7F1F6A24.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/TUnk7F1F6C94.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/TUnk7F1F6E64.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/AWalkerShield.cpp"),
            Object(Matching, "game/Unk7F14934C.cpp"),
            Object(Matching, "game/TUnk7F149AF8.cpp"),
            Object(Matching, "game/APickupSubquestToken.cpp"),
            Object(Matching, "game/ACrockerSchedule.cpp"),
            Object(Matching, "game/AGhostSchedule.cpp"),
            Object(NonMatching, "game/AProjectileAirBlastGrenade.cpp"),
            Object(Matching, "game/TUnk7F1277E8.cpp"),
            Object(Matching, "game/APropCalamitousBarrier.cpp"),
            Object(NonMatching, "game/ASpriteShader.cpp"),
            Object(NonMatching, "game/APropPrism.cpp"),
            Object(Matching, "game/Unk7F16C7F8.cpp"),
            Object(NonMatching, "game/Unk7F16D8D4.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/AProjectileCrockerPowerDrain.cpp"),
            Object(NonMatching, "game/AZombieBase.cpp"),
            Object(NonMatching, "game/AProjectileCrockerSeekerMissile.cpp"),
            Object(Matching, "game/ASysShaderHAL.cpp"),
            Object(Matching, "game/APropPortal.cpp"),
            Object(Matching, "game/ADoomsdayTrooperSchedule.cpp"),
            Object(Matching, "game/Unk7F1AA84C.cpp"),
            Object(Matching, "game/ATeleportBlocker.cpp"),
            Object(Matching, "game/AZombieBehaviour.cpp"),
            Object(NonMatching, "game/AWeaponFreezeRay.cpp"),
            Object(Matching, "game/AJellyFishBehaviour.cpp"),
            Object(NonMatching, "game/PPropertyWriter.cpp"),
            Object(Matching, "game/AProjectileGhostWail.cpp"),
            Object(Matching, "game/AProjectileFlare.cpp"),
            Object(Matching, "game/APropAnemone.cpp"),
            Object(Matching, "game/APropCrockerValve.cpp"),
            Object(NonMatching, "game/APropShrinkable.cpp"),
            Object(NonMatching, "game/AParticleEmitterQuad.cpp"),
            Object(Matching, "game/AProjectilePlanktonPulseGrenade.cpp"),
            Object(NonMatching, "game/AParticleEmitterSprite.cpp"),
            Object(Matching, "game/AProjectileFleabotBossBomb.cpp"),
            Object(Matching, "game/AShield.cpp"),
            Object(Matching, "game/APropTrigger.cpp"),
            Object(Matching, "game/ANTWorldEntity.cpp"),
            Object(NonMatching, "game/ANTWorldEntityAnimated.cpp"),
            Object(NonMatching, "game/ANTWorldEntityStaticMesh.cpp"),
            Object(Matching, "game/APickupDamageBoost.cpp"),
            Object(Matching, "game/TUnk7F1FBFBC.cpp"),
            Object(Matching, "game/AIceCube.cpp"),
            Object(Matching, "game/TUnk7F1F1AF4.cpp"),
            Object(Matching, "game/AShieldVlad.cpp"),
            Object(Matching, "game/Unk7F14152C.cpp"),
            Object(Matching, "game/APropDoorElectric.cpp"),
            Object(Matching, "game/AProjectileFreezeRayCharged.cpp"),
            Object(Matching, "game/AProjectileCleft.cpp"),
            Object(Matching, "game/APickupUnlimitedPower.cpp"),
            Object(Matching, "game/APatrick.cpp"),
            Object(NonMatching, "game/AProjectileCrockerToyBlast.cpp"),
            Object(Matching, "game/AWorldPropAnimated.cpp"),
            Object(Matching, "game/AWorldPropStatic.cpp"),
            Object(Matching, "game/AWalkerShockwave.cpp"),
            Object(NonMatching, "game/AWeaponQuarterBackGear.cpp"),
            Object(Matching, "game/APropSmallBubblePlatform.cpp"),
            Object(Matching, "game/APropWater.cpp"),
            Object(Matching, "game/TUnk7F015BD8.cpp"),
            Object(Matching, "game/TUnk7F015E8C.cpp"),
            Object(Matching, "game/ABarHudElement.cpp"),
            Object(Matching, "game/TUnk7F016E88.cpp"),
            Object(NonMatching, "game/TUnk7F017890.cpp"),
            Object(Matching, "game/AShieldTimmy.cpp"),
            Object(NonMatching, "game/AActor.cpp"),
            Object(NonMatching, "game/TGUIActionMap.cpp"),
            Object(Matching, "game/ADamageBarrier.cpp"),
            Object(Matching, "game/Unk7F13ED24.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/APropDoor.cpp"),
            Object(NonMatching, "game/Unk7F135708.cpp"),
            Object(Matching, "game/AProjectileVladFastAttackMissile.cpp"),
            Object(Matching, "game/APhaseSoldierBehaviour.cpp"),
            Object(Matching, "game/AFleabotBossBehaviour.cpp"),
            Object(Matching, "game/AActorTokenMiniGame.cpp"),
            Object(Matching, "game/AGhostGuard.cpp"),
            Object(Matching, "game/APropSwitchPressure.cpp"),
            Object(Matching, "game/APropSwitchQuarterBackSmash.cpp"),
            Object(Matching, "game/APropSwitchTarget.cpp"),
            Object(NonMatching, "game/ACalamitousBehaviour.cpp"),
            Object(Matching, "game/APropSwitchSlamRepeating.cpp"),
            Object(Matching, "game/APropLever.cpp"),
            Object(Matching, "game/APickupSphere.cpp"),
            Object(Matching, "game/AProjectileGruntBomb.cpp"),
            Object(NonMatching, "game/APropWaterCrater.cpp"),
            Object(NonMatching, "game/AWeaponCleftBoyWonder.cpp"),
            Object(Matching, "game/AWeaponDoodleBob.cpp"),
            Object(Matching, "game/ACrockerBehaviour.cpp"),
            Object(Matching, "game/AJellyFishHarvesterBehaviour.cpp"),
            Object(NonMatching, "game/AWeaponAirBlaster.cpp"),
            Object(NonMatching, "game/APickup2.cpp"),
            Object(Matching, "game/AWorldShaderHAL.cpp"),
            Object(Matching, "game/APopperBehaviour.cpp"),
            Object(Matching, "game/AProjectileFleabotBomb.cpp"),
            Object(Matching, "game/AVladBehaviour.cpp"),
            Object(Matching, "game/ATriggerCounter.cpp"),
            Object(Matching, "game/APropValve.cpp"),
            Object(Matching, "game/Unk7F02132C.cpp"),
            Object(Matching, "game/Unk7F021D50.cpp"),
            Object(Matching, "game/AAnimationBreakpoint.cpp"),
            Object(Matching, "game/Unk7F022DFC.cpp"),
            Object(Matching, "game/ANamedAnimation.cpp"),
            Object(Matching, "game/Unk7F24547C.cpp"),
            Object(Matching, "game/Unk7F245558.cpp"),
            Object(Matching, "game/ALocaleManager.cpp"),
            Object(Matching, "game/AConsoleVar.cpp"),
            Object(Matching, "game/Unk7F2458BC.cpp"),
            Object(Matching, "game/Unk7F245D70.cpp"),
            Object(Matching, "game/Unk7F246108.cpp"),
            Object(Matching, "game/ABikiniBottomRebelEntity.cpp"),
            Object(Matching, "game/AGhostRatBehaviour.cpp"),
            Object(Matching, "game/ADeathZone.cpp"),
            Object(Matching, "game/APropTrampPlatform.cpp"),
            Object(Matching, "game/Unk7F14746C.cpp"),
            Object(Matching, "game/APickupSmall.cpp"),
            Object(NonMatching, "game/AKeyFrameLibraryManager.cpp"),
            Object(Matching, "game/AGiantClamBehaviour.cpp"),
            Object(NonMatching, "game/TUnk7F14BA28.cpp"),
            Object(Matching, "game/APropBubblePlatform.cpp"),
            Object(NonMatching, "game/APropBomb.cpp"),
            Object(NonMatching, "game/AProjectilePopperMine.cpp"),
            Object(Matching, "game/AProjectileWaterSpray.cpp"),
            Object(Matching, "game/APropGoddard.cpp"),
            Object(NonMatching, "game/APropIgnitableBreakable.cpp"),
            Object(NonMatching, "game/ANTEntityManager.cpp"),
            Object(NonMatching, "game/ASSeqState.cpp"),
            Object(Matching, "game/TGUIComponent.cpp"),
            Object(Matching, "game/AGoddardISDBehaviour.cpp"),
            Object(Matching, "game/TUnk7F1CAEC0.cpp"),
            Object(NonMatching, "game/TUnk7F1CBB30.cpp"),
            Object(Matching, "game/TUnk7F1CD46C.cpp"),
            Object(Matching, "game/TUnk7F1CDE44.cpp"),
            Object(Matching, "game/TUnk7F1CE4A4.cpp"),
            Object(NonMatching, "game/TUnk7F1CE810.cpp"),
            Object(Matching, "game/TUnk7F1CEA3C.cpp"),
            Object(Matching, "game/TUnk7F1CEFE4.cpp"),
            Object(Matching, "game/TUnk7F1CF054.cpp"),
            Object(Matching, "game/TUnk7F1D0750.cpp"),
            Object(NonMatching, "game/Unk7F1D08E0.cpp"),
            Object(Matching, "game/Unk7F1D3A94.cpp"),
            Object(Matching, "game/Unk7F1D41B4.cpp"),
            Object(Matching, "game/Unk7F1D9410.cpp"),
            Object(Matching, "game/Unk8009AB30.cpp"),
            Object(NonMatching, "game/Unk7F1D9754.cpp"),
            Object(Matching, "game/Unk7F1D9EBC.cpp"),
            Object(Matching, "game/Unk7F1DA5E4.cpp"),
            Object(Matching, "game/Unk7F1DAB10.cpp"),
            Object(Matching, "game/Unk7F1DB0E0.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/Unk7F1DB2C4.cpp"),
            Object(NonMatching, "game/Unk7F1DB3D8.cpp"),
            Object(NonMatching, "game/Unk7F1DC898.cpp"),
            Object(Matching, "game/Unk7F1DDAA8.cpp"),
            Object(Matching, "game/Unk7F1DE9D0.cpp"),
            Object(NonMatching, "game/Unk7F1DF694.cpp"),
            Object(NonMatching, "game/TUnk7F1D517C.cpp"),
            Object(Matching, "game/AWeaponUpgradeInfoState.cpp"),
            Object(Matching, "game/AProjectileVlad.cpp"),
            Object(NonMatching, "game/AProjectileDoodleBob.cpp"),
            Object(Matching, "game/APropLift.cpp"),
            Object(NonMatching, "game/Unk7F1522BC.cpp"),
            Object(Matching, "game/AMiniFleabotBehaviour.cpp"),
            Object(NonMatching, "game/APropCurvePlatform.cpp"),
            Object(Matching, "game/AWalkerBehaviour.cpp"),
            Object(Matching, "game/Unk7F238680.cpp"),
            Object(Matching, "game/ASSeq.cpp"),
            Object(NonMatching, "game/AGhostPirate.cpp"),
            Object(NonMatching, "game/TGUIWidget.cpp"),
            Object(NonMatching, "game/TGUIWindow.cpp"),
            Object(Matching, "game/APropSprinkler.cpp"),
            Object(NonMatching, "game/AWeaponGhostWail.cpp"),
            Object(NonMatching, "game/TUnk80195C40.cpp"),
            Object(Matching, "game/AWeaponPhaseShift.cpp"),
            Object(Matching, "game/ADoomsdayTrooperBehaviour.cpp"),
            Object(NonMatching, "game/APropShakable.cpp"),
            Object(NonMatching, "game/AJellyFish.cpp"),
            Object(NonMatching, "game/Unk7F129738.cpp"),
            Object(Matching, "game/TUnk7F12AB84.cpp"),
            Object(Matching, "game/APropEndLevel.cpp"),
            Object(Matching, "game/APickupInvulnerability.cpp"),
            Object(NonMatching, "game/AEntityHash.cpp"),
            Object(NonMatching, "game/AProjectileWaterCannon.cpp"),
            Object(Matching, "game/AWeaponStarFlinger.cpp"),
            Object(Matching, "game/AProjectileFreezeRay.cpp"),
            Object(NonMatching, "game/TUnk80195698.cpp"),
            Object(Matching, "game/TUnk801956A0.cpp"),
            Object(Matching, "game/TUnk7F028174.cpp"),
            Object(Matching, "game/AInputMap.cpp"),
            Object(NonMatching, "game/AGiantClam.cpp"),
            Object(Matching, "game/Unk7F076214.cpp"),
            Object(Matching, "game/AFriendEntity.cpp"),
            Object(NonMatching, "game/AWeaponFoamGloves.cpp"),
            Object(NonMatching, "game/ATerrainInterface.cpp"),
            Object(Matching, "game/TGUIIconComponent.cpp"),
            Object(Matching, "game/TGUIVerticalTripletComponent.cpp"),
            Object(Matching, "game/APlanktonBehaviour.cpp"),
            Object(Matching, "game/Unk7F27ADA4.cpp"),
            Object(NonMatching, "game/TGUIFrameComponent.cpp"),
            Object(NonMatching, "game/APropGeneratorMain.cpp"),
            Object(NonMatching, "game/APropBreakable.cpp"),
            Object(NonMatching, "game/APropTramp.cpp"),
            Object(NonMatching, "game/APhaseSoldier.cpp"),
            Object(Matching, "game/ASyndicateGruntBehaviour.cpp"),
            Object(NonMatching, "game/AProjectileDoomsdayLaser.cpp"),
            Object(NonMatching, "game/AAIPathFinder.cpp"),
            Object(Matching, "game/AShieldJimmy.cpp"),
            Object(Matching, "game/ASkinShaderHAL.cpp"),
            Object(NonMatching, "game/AJackFenton.cpp"),
            Object(NonMatching, "game/AGoddardSlotSelect.cpp"),
            Object(Matching, "game/TGUIHorizontalTripletComponent.cpp"),
            Object(Matching, "game/TGUIStretch1x5Component.cpp"),
            Object(NonMatching, "game/AWeaponRemedy.cpp"),
            Object(Matching, "game/AGorilla.cpp"),
            Object(Matching, "game/TUnk7F1F0768.cpp"),
            Object(Matching, "game/TUnk7F1F0CBC.cpp"),
            Object(Matching, "game/AShieldBob.cpp"),
            Object(Matching, "game/AEnemySchedule.cpp"),
            Object(Matching, "game/APickupMega.cpp"),
            Object(NonMatching, "game/AWalker.cpp"),
            Object(NonMatching, "game/LexerT.cpp"),
            Object(NonMatching, "game/AEnemyTrigger.cpp"),
            Object(Matching, "game/Unk8005E2F0.cpp"),
            Object(NonMatching, "game/AGoddardISD.cpp"),
            Object(Matching, "game/AGhostBehaviour.cpp"),
            Object(Matching, "game/TGUITextComponent.cpp"),
            Object(Matching, "game/TLightingNode.cpp"),
            Object(Matching, "game/APhaseSoldierSummon.cpp"),
            Object(Matching, "game/AControllerRemovedState.cpp"),
            Object(NonMatching, "game/APlayerSchedule.cpp"),
            Object(NonMatching, "game/APropPickupable.cpp"),
            Object(NonMatching, "game/APropStamper.cpp"),
            Object(Matching, "game/TUnk80195F10.cpp"),
            Object(Matching, "game/TUnk7F23FA40.cpp"),
            Object(Matching, "game/TUnk7F2402AC.cpp"),
            Object(Matching, "game/TUnk7F240314.cpp"),
            Object(Matching, "game/SaveLoad.cpp"),
            Object(Matching, "game/SaveLoadSKU.cpp"),
            Object(Matching, "game/Unk7F24187C.cpp"),
            Object(Matching, "game/Unk7F24214C.cpp"),
            Object(Matching, "game/Unk7F24272C.cpp"),
            Object(Matching, "game/Unk7F242B9C.cpp"),
            Object(Matching, "game/Unk7F243160.cpp"),
            Object(Matching, "game/Unk7F24359C.cpp"),
            Object(Matching, "game/Unk7F243808.cpp"),
            Object(Matching, "game/Unk7F243AB0.cpp"),
            Object(Matching, "game/Unk7F243BF8.cpp"),
            Object(Matching, "game/Unk7F2441E0.cpp"),
            Object(Matching, "game/GCSaveLoadState.cpp"),
            Object(NonMatching, "game/AJellyFishHarvester.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/AWeaponUpgradeState.cpp"),
            Object(Matching, "game/Unk7F062D44.cpp"),
            Object(NonMatching, "game/Unk7F064A8C.cpp"),
            Object(Matching, "game/Unk7F067CF8.cpp"),
            Object(NonMatching, "game/Unk7F068444.cpp"),
            Object(Matching, "game/Unk7F069444.cpp"),
            Object(Matching, "game/Unk7F069724.cpp"),
            Object(Matching, "game/Unk7F069938.cpp"),
            Object(Matching, "game/Unk7F0699C0.cpp"),
            Object(NonMatching, "game/Unk7F06A114.cpp"),
            Object(Matching, "game/Unk7F06D3C0.cpp"),
            Object(NonMatching, "game/ANickToonsWorldState.cpp"),
            Object(NonMatching, "game/Unk7F11C6BC.cpp"),
            Object(NonMatching, "game/APropPlatform.cpp"),
            Object(NonMatching, "game/AModelLoader.cpp"),
            Object(NonMatching, "game/Unk7F05EF50.cpp"),
            Object(Matching, "game/Unk7F060420.cpp"),
            Object(NonMatching, "game/Unk7F060754.cpp"),
            Object(NonMatching, "game/Unk7F06095C.cpp"),
            Object(NonMatching, "game/Unk7F060AB4.cpp"),
            Object(Matching, "game/Unk7F060BF0.cpp"),
            Object(Matching, "game/Unk7F060D94.cpp"),
            Object(NonMatching, "game/Unk7F06139C.cpp"),
            Object(NonMatching, "game/Unk7F062310.cpp"),
            Object(Matching, "game/Unk7F062634.cpp"),
            Object(Matching, "game/TUnk801956B4.cpp"),
            Object(NonMatching, "game/Unk7F02E34C.cpp"),
            Object(Matching, "game/Unk7F02FE88.cpp"),
            Object(Matching, "game/AGUIAudioContext.cpp"),
            Object(Matching, "toshi/TGUIPropertySpec.cpp"),
            Object(Matching, "game/TGUIScreen.cpp"),
            Object(Matching, "game/TGUIManager.cpp"),
            Object(NonMatching, "game/TGUIStyle.cpp"),
            Object(NonMatching, "game/AAIBehaviour.cpp"),
            Object(NonMatching, "game/ADoomsdayTrooper.cpp"),
            Object(Matching, "game/TUnk7F0C8CD0.cpp"),
            Object(Matching, "game/ASyndicateGrunt.cpp"),
            Object(NonMatching, "game/APopper.cpp"),
            Object(NonMatching, "game/AFleabotBoss.cpp"),
            Object(Matching, "game/ASandy.cpp"),
            Object(Matching, "game/TUnk7F01CAE0.cpp"),
            Object(Matching, "game/TUnk7F01CC28.cpp"),
            Object(Matching, "game/TUnk7F01D234.cpp"),
            Object(Matching, "game/TUnk7F01D5E0.cpp"),
            Object(Matching, "game/TUnk7F01D9B8.cpp"),
            Object(Matching, "game/TUnk7F01DBCC.cpp"),
            Object(Matching, "game/TUnk7F01F00C.cpp"),
            Object(Matching, "game/TUnk7F01F154.cpp"),
            Object(Matching, "game/ACamera.cpp"),
            Object(Matching, "game/Unk8005AFE8.cpp"),
            Object(NonMatching, "game/APlayerBehaviour.cpp"),
            Object(NonMatching, "game/ABob.cpp"),
            Object(Matching, "game/ADanny.cpp"),
            Object(NonMatching, "game/ATimmy.cpp"),
            Object(NonMatching, "game/ACalamitous.cpp"),
            Object(NonMatching, "game/ACrocker.cpp", cflags=cflags_game_fastmath),
            Object(Matching, "game/Unk7F1FD52C.cpp"),
            Object(NonMatching, "game/Unk7F1FD720.cpp"),
            Object(Matching, "game/TUnk7F1FE320.cpp"),
            Object(NonMatching, "game/TUnk7F1FE5D0.cpp"),
            Object(Matching, "game/TUnk80195DB8.cpp"),
            Object(NonMatching, "game/TUnk7F1FFB9C.cpp"),
            Object(Matching, "game/ADPL1RatCatchingState.cpp"),
            Object(NonMatching, "game/Unk7F04F9F8.cpp"),
            Object(NonMatching, "game/AGUIDisplayContext.cpp"),
            Object(NonMatching, "game/Unk7F1617F0.cpp"),
            Object(NonMatching, "game/AGhost.cpp"),
            Object(NonMatching, "game/AMiniFleabot.cpp"),
            Object(Matching, "game/AWeaponBubbleWand.cpp"),
            Object(NonMatching, "game/TUnk7F018898.cpp"),
            Object(Matching, "game/TUnk7F019BD4.cpp"),
            Object(NonMatching, "game/TUnk801959B8.cpp"),
            Object(Matching, "game/TUnk7F01B184.cpp"),
            Object(Matching, "game/TUnk7F01B398.cpp"),
            Object(NonMatching, "game/AFloatHudElement.cpp"),
            Object(NonMatching, "game/TUnk7F053798.cpp"),
            Object(NonMatching, "game/Unk7F054400.cpp"),
            Object(Matching, "game/AMultiViewportManager.cpp"),
            Object(NonMatching, "game/TUnk7F055728.cpp"),
            Object(NonMatching, "game/Unk7F0574E4.cpp"),
            Object(NonMatching, "game/TUnk7F057970.cpp"),
            Object(NonMatching, "game/TUnk7F059C10.cpp"),
            Object(Matching, "game/TUnk7F05A498.cpp"),
            Object(NonMatching, "game/TUnk7F05ABDC.cpp"),
            Object(NonMatching, "game/AModelInstance.cpp"),
            Object(NonMatching, "game/APlankton.cpp"),
            Object(Matching, "game/TUnk7F23A0D8.cpp"),
            Object(NonMatching, "game/ASSeqController.cpp"),
            Object(Matching, "game/TUnk7F0958F0.cpp"),
            Object(Matching, "game/AJimmy.cpp"),
            Object(NonMatching, "game/AVlad.cpp"),
            Object(NonMatching, "game/AInputMapManager.cpp"),
            Object(Matching, "game/AAINode.cpp"),
            Object(NonMatching, "game/AAINodeHash.cpp"),
            Object(NonMatching, "game/ANetworkEditState.cpp"),
            Object(NonMatching, "game/AAISteer.cpp"),
            Object(NonMatching, "game/AParticleEmitter.cpp"),
            Object(NonMatching, "game/AAIMoveSolver.cpp"),
            Object(NonMatching, "game/AAINetwork.cpp"),
            Object(NonMatching, "game/AAINetworkCreationState.cpp"),
            Object(NonMatching, "game/AAIMoveProbe.cpp"),
            Object(Matching, "game/Unk7F009F24.cpp"),
            Object(Matching, "game/Unk7F00A4E0.cpp"),
            Object(Matching, "game/Unk7F00A9AC.cpp"),
            Object(Matching, "game/Unk7F00ACE8.cpp"),
            Object(Matching, "game/Unk7F00AFB8.cpp"),
            Object(Matching, "game/Unk7F00B204.cpp"),
            Object(Matching, "game/Unk7F00B270.cpp"),
            Object(Matching, "game/Unk7F00DD40.cpp"),
            Object(Matching, "game/Unk7F00E174.cpp"),
            Object(Matching, "game/Unk7F00E458.cpp"),
            Object(NonMatching, "game/Unk7F00E674.cpp"),
            Object(Matching, "game/Unk7F00F128.cpp"),
            Object(Matching, "game/Unk7F00F598.cpp"),
            Object(Matching, "game/Unk7F00F70C.cpp"),
            Object(Matching, "game/Unk7F00F7F0.cpp"),
            Object(Matching, "game/Unk7F00B874.cpp"),
            Object(Matching, "game/Unk7F00C614.cpp"),
            Object(Matching, "game/Unk7F00BD3C.cpp"),
            Object(Matching, "game/Unk7F00D43C.cpp"),
            Object(Matching, "game/Unk7F00FBB4.cpp"),
            Object(Matching, "game/AGameLoader.cpp"),
            Object(Matching, "game/Unk7F0768D4.cpp"),
            Object(NonMatching, "game/Unk7F0777E4.cpp"),
            Object(NonMatching, "game/ANTCharEntity.cpp"),
            Object(Matching, "game/TUnk7F037D6C.cpp"),
            Object(NonMatching, "game/TUnk7F03800C.cpp"),
            Object(Matching, "game/TUnk7F038698.cpp"),
            Object(Matching, "game/TUnk7F038B90.cpp"),
            Object(Matching, "game/TUnk7F038C88.cpp"),
            Object(Matching, "game/TUnk7F038DD8.cpp"),
            Object(Matching, "game/TUnk7F038FAC.cpp"),
            Object(NonMatching, "game/TUnk7F038FFC.cpp"),
            Object(Matching, "game/TUnk8019570C.cpp"),
            Object(Matching, "game/TUnk80195710.cpp"),
            Object(NonMatching, "game/ASoundManager.cpp"),
            Object(NonMatching, "game/Unk7F042AD0.cpp"),
            Object(NonMatching, "game/Unk7F044684.cpp"),
            Object(Matching, "game/Unk7F045B60.cpp"),
            Object(NonMatching, "game/APlayerEntity.cpp"),
            Object(Matching, "game/TUnk7F1C27E4Record.cpp"),
            Object(Matching, "game/TUnk7F1C2810.cpp"),
            Object(Matching, "game/TUnk7F1C2928.cpp"),
            Object(NonMatching, "game/TUnk80195D08.cpp"),
            Object(Matching, "game/TUnk80195D0C.cpp"),
            Object(NonMatching, "game/TUnk80195D14.cpp"),
            Object(Matching, "game/TUnk80195D1C.cpp"),
            Object(Matching, "game/AFadeTransitionState.cpp"),
            # Stub sources with only the class registration (tools/gen_class_stubs.py).
            *[
                Object(NonMatching, line.strip())
                for line in open("config/GNOE78/class_stubs.txt")
                if line.strip() and not line.startswith("#")
            ],
        ],
    ),
    GameLib(
        "toshi",
        [
            Object(Matching, "toshi/TMatrix44.cpp"),
            Object(Matching, "toshi/TMinterm.cpp"),
            Object(Matching, "toshi/T2Locale.cpp"),
            Object(Matching, "toshi/TOrderTable.cpp"),
            Object(Matching, "toshi/TObject.cpp"),
            Object(Matching, "toshi/PPropertyName.cpp"),
            Object(Matching, "toshi/PPropertyValue.cpp"),
            Object(Matching, "toshi/PPropertyReader.cpp"),
            Object(Matching, "toshi/TUnk7F2B38EC.cpp"),
            Object(Matching, "toshi/TUnk7F2B3F60.cpp"),
            Object(NonMatching, "toshi/TUnk7F2B45F4.cpp"),
            Object(Matching, "toshi/TVertexFactoryResource.cpp"),
            Object(NonMatching, "toshi/PProperties.cpp"),
            Object(Matching, "toshi/TGUIStretch5x1Component.cpp"),
            Object(NonMatching, "toshi/TGUIFont.cpp"),
            Object(NonMatching, "toshi/TGUIInputContext.cpp"),
            Object(NonMatching, "toshi/TGUIDeserialisable.cpp"),
            Object(NonMatching, "toshi/TGUITextureAnimationBlock.cpp"),
            Object(Matching, "toshi/TGUILayoutManager.cpp"),
            Object(Matching, "toshi/TGUIMemory.cpp"),
            Object(Matching, "toshi/TRenderGCInterface.cpp"),
            Object(Matching, "toshi/TRenderInterface.cpp"),
            Object(NonMatching, "toshi/TViewport_GC.cpp"),
            Object(Matching, "toshi/TViewport.cpp"),
            Object(Matching, "toshi/TIndexFactoryResource.cpp"),
            Object(Matching, "toshi/TGUITextureSectionBlock.cpp"),
            Object(Matching, "toshi/TGUIEffectManager.cpp"),
            Object(Matching, "toshi/TGUITextureAnimation.cpp"),
            Object(Matching, "toshi/TGUIDialogBlock.cpp"),
            Object(Matching, "toshi/TGUIStyleBlock.cpp"),
            Object(Matching, "toshi/TVertexPoolResource.cpp"),
            Object(Matching, "toshi/TGUITextureSection.cpp"),
            Object(Matching, "toshi/TIndexPoolResource.cpp"),
            Object(NonMatching, "toshi/TSceneObject.cpp"),
            Object(Matching, "toshi/TGUIDisplayContext.cpp"),
            Object(Matching, "toshi/TScene.cpp"),
            Object(Matching, "toshi/PPropertyBlock.cpp"),
            Object(NonMatching, "toshi/TUnk7F28DF4C.cpp"),
            Object(Matching, "toshi/TApplication.cpp"),
            Object(Matching, "toshi/TBitArray.cpp"),
            Object(Matching, "toshi/TCameraObject.cpp"),
            Object(Matching, "toshi/TDebug.cpp"),
            Object(Matching, "toshi/TDList.cpp"),
            Object(Matching, "toshi/TEvent.cpp"),
            Object(NonMatching, "toshi/TFile.cpp"),
            Object(Matching, "toshi/TFileManager_GC.cpp"),
            Object(Matching, "toshi/TNativeFile_GC.cpp"),
            Object(Matching, "toshi/TFileStream.cpp"),
            Object(Matching, "toshi/TFreeList.cpp"),
            Object(Matching, "toshi/TGUIAudioContext.cpp"),
            Object(Matching, "toshi/TGUISoundFactory.cpp"),
            Object(Matching, "toshi/TGUITextureFactory.cpp"),
            Object(Matching, "toshi/TGUITextureBlock.cpp"),
            Object(Matching, "toshi/TGlobalEmitter.cpp", cflags=cflags_game_norepo),
            Object(Matching, "toshi/THPTimer.cpp"),
            Object(Matching, "toshi/TIndexFactoryResourceInterface.cpp"),
            Object(Matching, "toshi/TIndexPoolResourceInterface.cpp"),
            Object(Matching, "toshi/TKernelInterface.cpp"),
            Object(Matching, "toshi/TLogFile.cpp"),
            Object(Matching, "toshi/TManagedModel.cpp"),
            Object(NonMatching, "toshi/TModel.cpp"),
            Object(Matching, "toshi/TManagedPtr.cpp"),
            Object(NonMatching, "toshi/TMath.cpp"),
            Object(NonMatching, "toshi/TMemory.cpp"),
            Object(Matching, "toshi/TMutexLock.cpp"),
            Object(Matching, "toshi/TPile.cpp"),
            Object(Matching, "toshi/TPlane.cpp"),
            Object(Matching, "toshi/TProfiler.cpp"),
            Object(NonMatching, "toshi/TQuaternion.cpp"),
            Object(Matching, "toshi/TRandom.cpp"),
            Object(Matching, "toshi/TRenderContext.cpp"),
            Object(Matching, "toshi/TResource.cpp"),
            Object(Matching, "toshi/T2DynamicVector.cpp"),
            Object(Matching, "toshi/T2RedBlackTree.cpp"),
            Object(Matching, "toshi/T2SList.cpp"),
            Object(Matching, "toshi/TPString16.cpp"),
            Object(Matching, "toshi/TPString8.cpp"),
            Object(Matching, "toshi/TScheduler.cpp"),
            Object(Matching, "toshi/TShader.cpp"),
            Object(NonMatching, "toshi/TTextureFactory.cpp"),
            Object(Matching, "toshi/TTextureResource.cpp"),
            Object(Matching, "toshi/TTransformObject.cpp"),
            Object(Matching, "toshi/TVertexFactoryResourceInterface.cpp"),
            Object(Matching, "toshi/TVertexPoolResourceInterface.cpp"),
            Object(Matching, "toshi/Unk7F2A7E70.cpp"),
            Object(Matching, "toshi/TInputDevice.cpp"),
            Object(NonMatching, "toshi/TInputDeviceController.cpp"),
            Object(Matching, "toshi/TInputDeviceKeyboard.cpp"),
            Object(Matching, "toshi/TInputDeviceMouse.cpp"),
            Object(Matching, "toshi/TInputInterface.cpp"),
            Object(Matching, "toshi/TInputGCDeviceController.cpp"),
            Object(Matching, "toshi/TInputGCInterface.cpp"),
            Object(NonMatching, "toshi/TSkeleton.cpp"),
            Object(NonMatching, "toshi/TString.cpp"),
            Object(Matching, "toshi/TStringManager.cpp"),
            Object(Matching, "toshi/TTask.cpp"),
            Object(Matching, "toshi/TTimer.cpp"),
            Object(Matching, "toshi/TTRB.cpp"),
            Object(Matching, "toshi/TTSF.cpp"),
            Object(Matching, "toshi/TUtil.cpp"),
            Object(Matching, "toshi/TVector2.cpp"),
            Object(Matching, "toshi/TVector3.cpp"),
            Object(Matching, "toshi/TVector4.cpp"),
            Object(Matching, "toshi/Unk7F28ED54.cpp"),
            Object(Matching, "toshi/Unk7F2A178C.cpp"),
            Object(Matching, "toshi/Unk7F2A1950.cpp"),
            Object(NonMatching, "toshi/Unk7F2A40E0.cpp"),
        ],
        category="toshi",
    ),
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("toshi", "Toshi Engine"),
    ProgressCategory("sdk", "SDK Code"),
    ProgressCategory("libs", "Middleware (FMOD, Bink)"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Count a function only when every relocation points at the same symbol and
    # address, and referenced data has the same value. The default ("none")
    # counted functions that store to the wrong global or call the wrong function.
    "--config",
    "functionRelocDiffs=all",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)

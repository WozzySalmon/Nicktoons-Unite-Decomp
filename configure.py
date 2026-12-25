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
cflags_game = [
    "-O2",
    # The whole game was built with it (docs/compiler.md, "-ffast-math"): float
    # code is written the natural way (`a < b`, `x / 0.27f`), and it changes some
    # integer loops too.
    "-ffast-math",
    # Debug info, stripped again after compiling (tools/project.py). Its line
    # notes count toward the first scheduling pass's loop size limit, so it
    # changes code: loops near the limit only match with it (docs/compiler.md,
    # "`-g` (debug info)").
    "-g",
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
PRODG_VERSION = "ProDG/3.9.3"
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


# The game's few C files, whose code is in main.dol. They are C, not C++: the
# strings of a table are written in reverse, and memset with a constant size is
# called without a prototype. Their globals sit in each file's own .bss and .sbss,
# not in the common area, so the original had -fno-common for C (g++ never uses it).
cflags_game_c = [
    "-O2",
    "-ffast-math",
    "-fno-common",
    "-Iinclude",
    f"-Ibuild/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]


def GameCLib(lib_name: str, objects: List[Object], category: str = "game", section: str = ".text") -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": PRODG_VERSION,
        "cflags": cflags_game_c,
        "progress_category": category,
        "rename_sections": {".text": section},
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
            Object(Matching, "game/AMemoryPools.cpp"),
            Object(Matching, "game/AModelViewState.cpp"),
            Object(Matching, "game/AQuestionDialogState.cpp"),
            Object(Matching, "game/ADialogHudElement.cpp"),
            Object(Matching, "game/AHudDataFile.cpp"),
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
            Object(Matching, "game/AGndMotorComponent.cpp"),
            Object(Matching, "game/AEnemy.cpp"),
            Object(Matching, "game/Unk7F0C0AE4.cpp"),
            Object(Matching, "game/AEnemyBehaviour.cpp"),
            Object(Matching, "game/AParticleTest.cpp"),
            Object(Matching, "game/AParticleAgeFractionTest.cpp"),
            Object(Matching, "game/AParticleFractionTest.cpp"),
            Object(Matching, "game/ACharacterVoice.cpp"),
            Object(Matching, "game/AModelMarker.cpp"),
            Object(Matching, "game/ACleftMarkers.cpp"),
            Object(Matching, "game/ATargetMarker.cpp"),
            Object(Matching, "game/ATargetMarkers.cpp"),
            Object(Matching, "game/AInteractionMarkers.cpp"),
            Object(Matching, "game/APossessMarkers.cpp"),
            Object(Matching, "game/AShrinkMarker.cpp"),
            Object(Matching, "game/AShrinkMarkers.cpp"),
            Object(Matching, "game/ASnapToMarkers.cpp"),
            Object(Matching, "game/AParticleMarker.cpp"),
            Object(Matching, "game/AWaterMarkers.cpp"),
            Object(Matching, "game/ACreditsLine.cpp"),
            Object(Matching, "game/APlasmaBackground.cpp"),
            Object(Matching, "game/ADebugButton.cpp"),
            Object(Matching, "game/AButtonHintRow.cpp"),
            Object(Matching, "game/AButtonHint.cpp"),
            Object(Matching, "game/AHudIcon.cpp"),
            Object(Matching, "game/AGUIMaterialPicture.cpp"),
            Object(Matching, "game/AHudHealthIcon.cpp"),
            Object(Matching, "game/ACharacterHud.cpp"),
            Object(Matching, "game/AInGameHud.cpp"),
            Object(Matching, "game/AHudLivesCounter.cpp"),
            Object(Matching, "game/AHudEnergyIcon.cpp"),
            Object(Matching, "game/AHudCharacterIcon.cpp"),
            Object(Matching, "game/AHudPlayerIconRow.cpp"),
            Object(Matching, "game/AHudPlayerIcon.cpp"),
            Object(Matching, "game/AHudWeaponIcon.cpp"),
            Object(Matching, "game/AGUIQuestionBox.cpp"),
            Object(Matching, "game/AGUIFader.cpp"),
            Object(Matching, "game/AGUIFadingPicture.cpp"),
            Object(Matching, "game/AGUIFadingText.cpp"),
            Object(Matching, "game/AHudCountIcon.cpp"),
            Object(Matching, "game/AGUIMenu.cpp"),
            Object(Matching, "game/AGUIMenuToggle.cpp"),
            Object(Matching, "game/AGUIPictureEntry.cpp"),
            Object(Matching, "game/AGUIMenuButton.cpp"),
            Object(Matching, "game/AGUISaveSlot.cpp"),
            Object(Matching, "game/AGUIMenuSlider.cpp"),
            Object(Matching, "game/AGUIFramedText.cpp"),
            Object(Matching, "game/AMessageBoxHudElement.cpp"),
            Object(Matching, "game/AGUIMessagePrompt.cpp"),
            Object(Matching, "game/AHudTimer.cpp"),
            Object(Matching, "game/AEndLevelScores.cpp"),
            Object(Matching, "game/AEndLevelScoreRow.cpp"),
            Object(Matching, "game/AGUIFrame.cpp"),
            Object(Matching, "game/ALocationIcon.cpp"),
            Object(Matching, "game/AParticleQuadBatch.cpp"),
            Object(Matching, "game/AParticleSystemTypes.cpp"),
            Object(Matching, "game/AParticleManager.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/AGenericParticles.cpp"),
            Object(Matching, "game/AMilkParticles.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/AParticleSystemBase.cpp"),
            Object(Matching, "game/APagedParticles.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ASmokeParticles.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ASplashParticles.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ABoneRibbonParticles.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/AInterpRibbonParticles.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ARibbonParticles.cpp", cflags=cflags_game_norepo),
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
            Object(Matching, "game/ABINKMoviePlayer.cpp"),
            Object(Matching, "game/Main.cpp"),
            Object(Matching, "game/ALineShader.cpp"),
            Object(Matching, "game/AFXShader.cpp"),
            Object(Matching, "game/AWorldShader.cpp"),
            Object(Matching, "game/ASkinShader.cpp"),
            Object(Matching, "game/AWaterShader.cpp"),
            Object(Matching, "game/AGameState.cpp"),
            Object(Matching, "game/AFrontEndState.cpp"),
            Object(Matching, "game/AFrontEndMovieState.cpp"),
            Object(Matching, "game/AFrontEndPreLevelMovieState.cpp"),
            Object(Matching, "game/AFrontEndSplashState.cpp"),
            Object(Matching, "game/AGameStateController.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ATextFormat.cpp"),
            Object(Matching, "game/ANTGameState.cpp"),
            Object(Matching, "game/AMiniGameState.cpp"),
            Object(Matching, "game/ASysShader.cpp"),
            Object(Matching, "game/AParticleAgeTest.cpp"),
            Object(Matching, "game/ASSeqFlag.cpp"),
            Object(Matching, "game/ACameraHelper.cpp"),
            Object(Matching, "game/AGUIInputContext.cpp"),
            Object(Matching, "game/TGUIPooledStrings.cpp"),
            Object(Matching, "game/TLoadingCallback.cpp"),
            Object(Matching, "game/Unk7F298148.cpp"),
            Object(Matching, "game/T2GenericDList.cpp"),
            Object(Matching, "game/T2GenericDynamicStack.cpp"),
            Object(Matching, "game/T2ObjectPool.cpp"),
            Object(Matching, "game/TVibrator.cpp"),
            Object(Matching, "game/T2GUIElement.cpp"),
            Object(Matching, "game/T2GUIFont.cpp"),
            Object(Matching, "game/T2GUIFontManager.cpp"),
            Object(Matching, "game/T2GUIPolygon.cpp"),
            Object(Matching, "game/T2GUIRectangle.cpp"),
            Object(Matching, "game/T2GUIRenderer.cpp"),
            Object(Matching, "game/T2GUITextBox.cpp"),
            Object(Matching, "game/T2GUITextureSectionManager.cpp"),
            Object(Matching, "toshi/T2GUITransform.cpp"),
            Object(Matching, "game/TResetMonitor.cpp"),
            Object(Matching, "game/TResetThread.cpp"),
            Object(Matching, "game/AGUIRenderObject.cpp"),
            Object(Matching, "game/AAnimationBreakpointSound.cpp"),
            Object(Matching, "game/ANickToonsWorldStateInput.cpp"),
            Object(Matching, "game/ANTWorldGameState.cpp"),
            Object(Matching, "game/AWeaponGhostPhaseable.cpp"),
            Object(Matching, "game/ASSeqFade.cpp"),
            Object(Matching, "game/AParticleEmitSphere.cpp"),
            Object(Matching, "game/AHudElementManager.cpp"),
            Object(Matching, "game/Unk7F015928.cpp"),
            Object(Matching, "game/AVideoHudElement.cpp"),
            Object(Matching, "game/APickupKindNames.cpp"),
            Object(Matching, "game/AMaterialKindNames.cpp"),
            Object(Matching, "game/AProjectile.cpp"),
            Object(Matching, "game/AGUIGameHudChange.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/ALineShaderHAL.cpp"),
            Object(Matching, "game/AGUIEffectManager.cpp"),
            Object(Matching, "game/ACameraCollisionEdge.cpp"),
            Object(Matching, "game/ACameraController.cpp"),
            Object(Matching, "game/AParticleEmitLine.cpp"),
            Object(Matching, "game/AWeaponFlareGun.cpp"),
            Object(Matching, "game/AParticleEmitCone.cpp"),
            Object(Matching, "game/AParticleEmitRing.cpp"),
            Object(Matching, "game/APowerupDataFile.cpp"),
            Object(Matching, "game/Unk8008C860.cpp"),
            Object(Matching, "game/ATimmyWeapon.cpp"),
            Object(Matching, "game/AAISchedule.cpp"),
            Object(Matching, "game/AAIDefaultSchedules.cpp"),
            Object(Matching, "game/AParticleEmitBox.cpp"),
            Object(Matching, "game/AHarvesterWalkBar.cpp"),
            Object(Matching, "game/ALetterBoxHudElement.cpp"),
            Object(Matching, "game/AParticleTargetOption.cpp"),
            Object(Matching, "game/AAnimationBreakpointParticles.cpp"),
            Object(Matching, "game/ASBL1SandyEscortState.cpp"),
            Object(Matching, "game/ASlotSave.cpp"),
            Object(Matching, "game/AGoddardSaveState.cpp"),
            Object(Matching, "game/AGUISoundFactory.cpp"),
            Object(Matching, "game/AGUISystem.cpp", cflags=cflags_game_norepo),
            Object(Matching, "game/AActorComponent.cpp"),
            Object(Matching, "game/AWeapon.cpp"),
            Object(Matching, "game/ATRBLoad.cpp"),
            Object(Matching, "game/Unk7F006C0C.cpp"),
            Object(Matching, "game/AFrontEndMainMenuState.cpp"),
            Object(Matching, "game/ARespawnPoint.cpp"),
            Object(Matching, "game/AWeaponNames.cpp"),
            Object(Matching, "game/AWeaponWaterSpray.cpp"),
            Object(Matching, "game/AJimmySchedule.cpp"),
            Object(Matching, "game/ALoadingScreenState.cpp"),
            Object(Matching, "game/AParticleEmitterMesh.cpp"),
            Object(Matching, "game/ANamedAnimationSet.cpp"),
            Object(Matching, "game/AToshiAnimationInterface.cpp"),
            Object(Matching, "game/AWeaponGhostFist.cpp"),
            Object(Matching, "game/ADoomsdayShieldEffect.cpp"),
            Object(Matching, "game/AJimmyShieldImpact.cpp"),
            Object(Matching, "game/ACrockerShieldEffect.cpp"),
            Object(Matching, "game/ASoakSlamShockwave.cpp"),
            Object(Matching, "game/ASoakSlamModel.cpp"),
            Object(Matching, "game/ADoubleRingEffect.cpp"),
            Object(Matching, "game/AScreenRingEffect.cpp"),
            Object(Matching, "game/AParticleBurst.cpp"),
            Object(Matching, "game/APlacedParticle.cpp"),
            Object(Matching, "game/AWanderingValue.cpp"),
            Object(Matching, "game/Unk7F1E2298.cpp"),
            Object(Matching, "game/AShrinkRayEffect.cpp"),
            Object(Matching, "game/AVladAttackEffect.cpp"),
            Object(Matching, "game/ADashEffect.cpp"),
            Object(Matching, "game/AParticleTrail.cpp"),
            Object(Matching, "game/AShieldFlame.cpp"),
            Object(Matching, "game/AEntityFollowParticle.cpp"),
            Object(Matching, "game/AFollowerEffectManager.cpp"),
            Object(Matching, "game/APowerupEffect.cpp"),
            Object(Matching, "game/AFleabotShockwave.cpp"),
            Object(Matching, "game/AKeyframedValue.cpp"),
            Object(Matching, "game/AKeyframedSpeed.cpp"),
            Object(Matching, "game/ATwinParticleEffect.cpp"),
            Object(Matching, "game/APopperVacuum.cpp"),
            Object(Matching, "game/ADizzyStars.cpp"),
            Object(Matching, "game/AInvulnerabilityRipples.cpp"),
            Object(Matching, "game/AGroundParticle.cpp"),
            Object(Matching, "game/AVladFistAttack.cpp"),
            Object(Matching, "game/AWalkerChains.cpp"),
            Object(Matching, "game/APopperShieldEffect.cpp"),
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
            Object(Matching, "game/AEnemyManager.cpp"),
            Object(Matching, "game/AHitAnimations.cpp"),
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
            Object(Matching, "game/ACalamitousShieldEffect.cpp"),
            Object(Matching, "game/AShieldCalamitous.cpp"),
            Object(Matching, "game/APropSectionRespawnPoint.cpp"),
            Object(Matching, "game/ADoomsdayTrooperShielded.cpp"),
            Object(Matching, "game/APropDoorToggle.cpp"),
            Object(Matching, "game/AJellyFishHarvesterSchedule.cpp"),
            Object(Matching, "game/APickupSolid.cpp"),
            Object(Matching, "game/AGoddardISDSchedule.cpp"),
            Object(Matching, "game/ADannyBehaviour.cpp"),
            Object(Matching, "game/ADirectionHelpers.cpp"),
            Object(Matching, "game/AAIWaypoint.cpp"),
            Object(Matching, "game/AInputHelpers.cpp"),
            Object(Matching, "game/ALoadingIcon.cpp"),
            Object(Matching, "game/ALevelPieceManager.cpp"),
            Object(Matching, "game/AShieldTurningEffect.cpp"),
            Object(Matching, "game/ATimmyShieldGlow.cpp"),
            Object(Matching, "game/AAIJumpTrajectory.cpp"),
            Object(Matching, "game/AIMoveGoal_t.cpp"),
            Object(Matching, "game/APlanktonShockwave.cpp"),
            Object(Matching, "game/AEffectManagers.cpp"),
            Object(Matching, "game/AEntityShadow.cpp"),
            Object(Matching, "game/AMissileEffect.cpp"),
            Object(Matching, "game/AShockwave.cpp"),
            Object(Matching, "game/AShockwaveManager.cpp"),
            Object(Matching, "game/AWaterSplash.cpp"),
            Object(Matching, "game/AWaterSplashManager.cpp"),
            Object(Matching, "game/AProjectileShadow.cpp"),
            Object(Matching, "game/AShieldEffect.cpp"),
            Object(Matching, "game/AFollowPositions.cpp"),
            Object(Matching, "game/AOscillatingValue.cpp"),
            Object(Matching, "game/AAIPath.cpp"),
            Object(Matching, "game/AActorHarvesterSuck.cpp"),
            Object(Matching, "game/AActorBoxGhost.cpp"),
            Object(Matching, "game/APropFlyThroughTrigger.cpp"),
            Object(Matching, "game/AFlyThroughState.cpp"),
            Object(Matching, "game/AInGameTwoEntryScreen.cpp"),
            Object(Matching, "game/ADropOutScreen.cpp"),
            Object(Matching, "game/AControllerMessageScreen.cpp"),
            Object(Matching, "game/AControllerLostScreen.cpp"),
            Object(Matching, "game/AInGameQuitScreen.cpp"),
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
            Object(Matching, "game/AInvulnerabilityImpact.cpp"),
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
            Object(Matching, "game/AWaypointEntity.cpp"),
            Object(Matching, "game/AParticleEffectTrigger.cpp"),
            Object(Matching, "game/APropSwitch.cpp"),
            Object(Matching, "game/ASpriteShaderHAL.cpp"),
            Object(Matching, "game/AShieldCalamitousVlad.cpp"),
            Object(Matching, "game/APropPlayerTeleport.cpp"),
            Object(Matching, "game/APropDoorHold.cpp"),
            Object(Matching, "game/ACalamitousTurret.cpp"),
            Object(Matching, "game/APropTransporter.cpp"),
            Object(Matching, "game/AZombieSchedule.cpp"),
            Object(Matching, "game/ASyndicateGruntSchedule.cpp"),
            Object(Matching, "game/ASBL1BoulderChaseState.cpp"),
            Object(Matching, "game/ASBL1RebelFindingState.cpp"),
            Object(Matching, "game/AFxTorch.cpp"),
            Object(Matching, "game/AProjectileGhostFist.cpp"),
            Object(Matching, "game/AProjectileCrockerSpawnGrunt.cpp"),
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
            Object(Matching, "game/APowerupEffectManager.cpp"),
            Object(Matching, "game/ACrystal.cpp"),
            Object(Matching, "game/APropTriggerSS.cpp"),
            Object(Matching, "game/AEntityData.cpp"),
            Object(Matching, "game/ACharStates.cpp"),
            Object(Matching, "game/AEntityComponentList.cpp"),
            Object(Matching, "game/AEntityAnimUnitTest.cpp"),
            Object(Matching, "game/AGhostRat.cpp"),
            Object(Matching, "game/AFreeCamera.cpp"),
            Object(Matching, "game/AAnimatableObject.cpp"),
            Object(Matching, "game/AGhostPirateSchedule.cpp"),
            Object(Matching, "game/ASandyBehaviourEscort.cpp"),
            Object(Matching, "game/AProjectileWaterBomb.cpp"),
            Object(Matching, "game/AShieldDanny.cpp"),
            Object(Matching, "game/AProjectileDebris.cpp"),
            Object(Matching, "game/AGUITextureFactory.cpp"),
            Object(Matching, "game/AAINavigator.cpp"),
            Object(Matching, "game/AFairy.cpp"),
            Object(Matching, "game/APlayerInputComponent.cpp"),
            Object(Matching, "game/AProjectileAirBlast.cpp"),
            Object(Matching, "game/APropFleabossGenerator.cpp"),
            Object(Matching, "game/APropSeesaw.cpp"),
            Object(Matching, "game/AAnimatedPair.cpp"),
            Object(Matching, "game/AKeyframedPair.cpp"),
            Object(Matching, "game/ARandomKeyframedPair.cpp"),
            Object(Matching, "game/ALinearPair.cpp"),
            Object(Matching, "game/AWalkerShield.cpp"),
            Object(Matching, "game/AUnlimitedPowerEffect.cpp"),
            Object(Matching, "game/ADamageBoostEffect.cpp"),
            Object(Matching, "game/APickupSubquestToken.cpp"),
            Object(Matching, "game/ACrockerSchedule.cpp"),
            Object(Matching, "game/AGhostSchedule.cpp"),
            Object(Matching, "game/AProjectileAirBlastGrenade.cpp"),
            Object(Matching, "game/ABombManager.cpp"),
            Object(Matching, "game/APropCalamitousBarrier.cpp"),
            Object(Matching, "game/ASpriteShader.cpp"),
            Object(Matching, "game/APropPrism.cpp"),
            Object(Matching, "game/AProjectileManager.cpp"),
            Object(Matching, "game/AAxisFrame.cpp"),
            Object(Matching, "game/AProjectileCrockerPowerDrain.cpp"),
            Object(Matching, "game/AZombieBase.cpp"),
            Object(Matching, "game/AProjectileCrockerSeekerMissile.cpp"),
            Object(Matching, "game/ASysShaderHAL.cpp"),
            Object(Matching, "game/APropPortal.cpp"),
            Object(Matching, "game/ADoomsdayTrooperSchedule.cpp"),
            Object(Matching, "game/ARandomHelpers.cpp"),
            Object(Matching, "game/ATeleportBlocker.cpp"),
            Object(Matching, "game/AZombieBehaviour.cpp"),
            Object(Matching, "game/AWeaponFreezeRay.cpp"),
            Object(Matching, "game/AJellyFishBehaviour.cpp"),
            Object(Matching, "game/PPropertyWriter.cpp"),
            Object(Matching, "game/AProjectileGhostWail.cpp"),
            Object(Matching, "game/AProjectileFlare.cpp"),
            Object(Matching, "game/APropAnemone.cpp"),
            Object(Matching, "game/APropCrockerValve.cpp"),
            Object(Matching, "game/APropShrinkable.cpp"),
            Object(Matching, "game/AParticleEmitterQuad.cpp"),
            Object(Matching, "game/AProjectilePlanktonPulseGrenade.cpp"),
            Object(Matching, "game/AParticleEmitterSprite.cpp"),
            Object(Matching, "game/AProjectileFleabotBossBomb.cpp"),
            Object(Matching, "game/AShield.cpp"),
            Object(Matching, "game/APropTrigger.cpp"),
            Object(Matching, "game/ANTWorldEntity.cpp"),
            Object(Matching, "game/ANTWorldEntityAnimated.cpp"),
            Object(Matching, "game/ANTWorldEntityStaticMesh.cpp"),
            Object(Matching, "game/APickupDamageBoost.cpp"),
            Object(Matching, "game/ACrystalPool.cpp"),
            Object(Matching, "game/AIceCube.cpp"),
            Object(Matching, "game/ABobShieldImpact.cpp"),
            Object(Matching, "game/AShieldVlad.cpp"),
            Object(Matching, "game/AElectricBeam.cpp"),
            Object(Matching, "game/APropDoorElectric.cpp"),
            Object(Matching, "game/AProjectileFreezeRayCharged.cpp"),
            Object(Matching, "game/AProjectileCleft.cpp"),
            Object(Matching, "game/APickupPoolSizes.cpp"),
            Object(Matching, "game/APickupUnlimitedPower.cpp"),
            Object(Matching, "game/APatrick.cpp"),
            Object(Matching, "game/AProjectileCrockerToyBlast.cpp"),
            Object(Matching, "game/AWorldPropAnimated.cpp"),
            Object(Matching, "game/AWorldPropStatic.cpp"),
            Object(Matching, "game/AWalkerShockwave.cpp"),
            Object(Matching, "game/AWeaponQuarterBackGear.cpp"),
            Object(Matching, "game/APropSmallBubblePlatform.cpp"),
            Object(Matching, "game/APropWater.cpp"),
            Object(Matching, "game/TUnk7F015BD8.cpp"),
            Object(Matching, "game/TUnk7F015E8C.cpp"),
            Object(Matching, "game/ABarHudElement.cpp"),
            Object(Matching, "game/ABossBarHudElement.cpp"),
            Object(Matching, "game/AWalkBarHudElement.cpp"),
            Object(Matching, "game/AShieldTimmy.cpp"),
            Object(Matching, "game/AActor.cpp"),
            Object(Matching, "game/TGUIActionMap.cpp"),
            Object(Matching, "game/ADamageBarrier.cpp"),
            Object(Matching, "game/ATriggerUtil.cpp"),
            Object(Matching, "game/APropDoor.cpp"),
            Object(Matching, "game/APropShieldGenerator.cpp"),
            Object(Matching, "game/AProjectileVladFastAttackMissile.cpp"),
            Object(Matching, "game/APhaseSoldierBehaviour.cpp"),
            Object(Matching, "game/AFleabotBossBehaviour.cpp"),
            Object(Matching, "game/AActorTokenMiniGame.cpp"),
            Object(Matching, "game/AGhostGuard.cpp"),
            Object(Matching, "game/APropSwitchPressure.cpp"),
            Object(Matching, "game/APropSwitchQuarterBackSmash.cpp"),
            Object(Matching, "game/APropSwitchTarget.cpp"),
            Object(Matching, "game/ACalamitousBehaviour.cpp"),
            Object(Matching, "game/APropSwitchSlamRepeating.cpp"),
            Object(Matching, "game/APropLever.cpp"),
            Object(Matching, "game/APickupSphere.cpp"),
            Object(Matching, "game/AProjectileGruntBomb.cpp"),
            Object(Matching, "game/APropWaterCrater.cpp"),
            Object(Matching, "game/AWeaponCleftBoyWonder.cpp"),
            Object(Matching, "game/AWeaponDoodleBob.cpp"),
            Object(Matching, "game/ACrockerBehaviour.cpp"),
            Object(Matching, "game/AJellyFishHarvesterBehaviour.cpp"),
            Object(Matching, "game/AWeaponAirBlaster.cpp"),
            Object(Matching, "game/APickup2.cpp"),
            Object(Matching, "game/AWorldShaderHAL.cpp"),
            Object(Matching, "game/APopperBehaviour.cpp"),
            Object(Matching, "game/AProjectileFleabotBomb.cpp"),
            Object(Matching, "game/AVladBehaviour.cpp"),
            Object(Matching, "game/ATriggerCounter.cpp"),
            Object(Matching, "game/APropValve.cpp"),
            Object(Matching, "game/AAnimatableObjectManager.cpp"),
            Object(Matching, "game/AAnimatableObjectType.cpp"),
            Object(Matching, "game/AAnimationBreakpoint.cpp"),
            Object(Matching, "game/AAnimationEvent.cpp"),
            Object(Matching, "game/ANamedAnimation.cpp"),
            Object(Matching, "game/ATPLFile.cpp"),
            Object(Matching, "game/ALocaleEnumMap.cpp"),
            Object(Matching, "game/ALocaleManager.cpp"),
            Object(Matching, "game/AConsoleVar.cpp"),
            Object(Matching, "game/ADebugDisplay.cpp"),
            Object(Matching, "game/AConsoleVars.cpp"),
            Object(Matching, "game/ADiscErrorScreen.cpp"),
            Object(Matching, "game/ABikiniBottomRebelEntity.cpp"),
            Object(Matching, "game/AGhostRatBehaviour.cpp"),
            Object(Matching, "game/ADeathZone.cpp"),
            Object(Matching, "game/APropTrampPlatform.cpp"),
            Object(Matching, "game/ABoneGlow.cpp"),
            Object(Matching, "game/APickupSmall.cpp"),
            Object(Matching, "game/AKeyFrameLibraryManager.cpp"),
            Object(Matching, "game/AGiantClamBehaviour.cpp"),
            Object(Matching, "game/APowerupData.cpp"),
            Object(Matching, "game/APropBubblePlatform.cpp"),
            Object(Matching, "game/APropBomb.cpp"),
            Object(Matching, "game/AProjectilePopperMine.cpp"),
            Object(Matching, "game/AProjectileWaterSpray.cpp"),
            Object(Matching, "game/APropGoddard.cpp"),
            Object(Matching, "game/APropIgnitableBreakable.cpp"),
            Object(Matching, "game/ANTEntityManager.cpp"),
            Object(Matching, "game/ASSeqState.cpp"),
            Object(Matching, "game/TGUIComponent.cpp"),
            Object(Matching, "game/AGoddardISDBehaviour.cpp"),
            Object(Matching, "game/AInGameMenuScreen.cpp"),
            Object(Matching, "game/AInGameOptionsScreen.cpp"),
            Object(Matching, "game/AInGamePlayerScreen.cpp"),
            Object(Matching, "game/AInGamePauseScreen.cpp"),
            Object(Matching, "game/AInGameHintScreen.cpp"),
            Object(Matching, "game/AInGameCharacterScreen.cpp"),
            Object(Matching, "game/AInGameMessageScreen.cpp"),
            Object(Matching, "game/AUpgradePanel.cpp"),
            Object(Matching, "game/AUpgradeMenuPanel.cpp"),
            Object(Matching, "game/AUpgradeSavePanel.cpp"),
            Object(Matching, "game/AWeaponUpgradeList.cpp"),
            Object(Matching, "game/AUpgradeLists.cpp"),
            Object(Matching, "game/AUpgradeListsPanel.cpp"),
            Object(Matching, "game/AShadowManager.cpp"),
            Object(Matching, "game/Unk8009AB30.cpp"),
            Object(Matching, "game/AGlowManager.cpp"),
            Object(Matching, "game/APhaseGlow.cpp"),
            Object(Matching, "game/ARingEffect.cpp"),
            Object(Matching, "game/ATwinEffect.cpp"),
            Object(Matching, "game/APulsingTwinEffect.cpp"),
            Object(Matching, "game/Unk7F1DB2C4.cpp"),
            Object(Matching, "game/AWalkerGrabBeam.cpp"),
            Object(Matching, "game/ABeamEffect.cpp"),
            Object(Matching, "game/AShrinkAimEffect.cpp"),
            Object(Matching, "game/ALineEffect.cpp"),
            Object(Matching, "game/AColourMarkers.cpp"),
            Object(Matching, "game/AUpgradeQuestionPanel.cpp"),
            Object(Matching, "game/AWeaponUpgradeInfoState.cpp"),
            Object(Matching, "game/AProjectileVlad.cpp"),
            Object(Matching, "game/AProjectileDoodleBob.cpp"),
            Object(Matching, "game/APropLift.cpp"),
            Object(Matching, "game/APropTravelator.cpp"),
            Object(Matching, "game/AMiniFleabotBehaviour.cpp"),
            Object(Matching, "game/APropCurvePlatform.cpp"),
            Object(Matching, "game/AWalkerBehaviour.cpp"),
            Object(Matching, "game/Unk7F238680.cpp"),
            Object(Matching, "game/ASSeq.cpp"),
            Object(Matching, "game/AGhostPirate.cpp"),
            Object(Matching, "game/TGUIWidget.cpp"),
            Object(Matching, "game/TGUIWindow.cpp"),
            Object(Matching, "game/APropSprinkler.cpp"),
            Object(Matching, "game/AWeaponGhostWail.cpp"),
            Object(Matching, "game/AWeaponManager.cpp"),
            Object(Matching, "game/AWeaponPhaseShift.cpp"),
            Object(Matching, "game/ADoomsdayTrooperBehaviour.cpp"),
            Object(Matching, "game/APropShakable.cpp"),
            Object(Matching, "game/AJellyFish.cpp"),
            Object(Matching, "game/ADoodleLure.cpp"),
            Object(Matching, "game/ADoodleBobPool.cpp"),
            Object(Matching, "game/APropEndLevel.cpp"),
            Object(Matching, "game/APickupInvulnerability.cpp"),
            Object(Matching, "game/AEntityHash.cpp"),
            Object(Matching, "game/AProjectileWaterCannon.cpp"),
            Object(Matching, "game/AWeaponStarFlinger.cpp"),
            Object(Matching, "game/AProjectileFreezeRay.cpp"),
            Object(Matching, "game/ACheatManager.cpp"),
            Object(Matching, "game/AInputDeviceManager.cpp"),
            Object(Matching, "game/TUnk7F028174.cpp"),
            Object(Matching, "game/AInputMap.cpp"),
            Object(Matching, "game/AGiantClam.cpp"),
            Object(Matching, "game/ASortedRefs.cpp"),
            Object(Matching, "game/AFriendEntity.cpp"),
            Object(Matching, "game/AWeaponFoamGloves.cpp"),
            Object(Matching, "game/ATerrainInterface.cpp"),
            Object(Matching, "game/TGUIIconComponent.cpp"),
            Object(Matching, "game/TGUIVerticalTripletComponent.cpp"),
            Object(Matching, "game/APlanktonBehaviour.cpp"),
            Object(Matching, "game/TGUIElement.cpp"),
            Object(Matching, "game/TGUIFrameComponent.cpp"),
            Object(Matching, "game/APropGeneratorMain.cpp"),
            Object(Matching, "game/APropBreakable.cpp"),
            Object(Matching, "game/APropTramp.cpp"),
            Object(Matching, "game/APhaseSoldier.cpp"),
            Object(Matching, "game/ASyndicateGruntBehaviour.cpp"),
            Object(Matching, "game/AProjectileDoomsdayLaser.cpp"),
            Object(Matching, "game/AAIPathFinder.cpp"),
            Object(Matching, "game/AShieldJimmy.cpp"),
            Object(Matching, "game/ASkinShaderHAL.cpp"),
            Object(Matching, "game/AJackFenton.cpp"),
            Object(Matching, "game/AGoddardSlotSelect.cpp"),
            Object(Matching, "game/TGUIHorizontalTripletComponent.cpp"),
            Object(Matching, "game/TGUIStretch1x5Component.cpp"),
            Object(Matching, "game/AWeaponRemedy.cpp"),
            Object(Matching, "game/AGorilla.cpp"),
            Object(Matching, "game/AShieldGhostEffect.cpp"),
            Object(Matching, "game/AShieldImpactEffect.cpp"),
            Object(Matching, "game/AShieldBob.cpp"),
            Object(Matching, "game/AEnemySchedule.cpp"),
            Object(Matching, "game/APickupMega.cpp"),
            Object(Matching, "game/AWalker.cpp"),
            Object(Matching, "game/LexerT.cpp"),
            Object(Matching, "game/AEnemyTrigger.cpp"),
            Object(Matching, "game/Unk8005E2F0.cpp"),
            Object(Matching, "game/AGoddardISD.cpp"),
            Object(Matching, "game/AGhostBehaviour.cpp"),
            Object(Matching, "game/TGUITextComponent.cpp"),
            Object(Matching, "game/TLightingNode.cpp"),
            Object(Matching, "game/APhaseSoldierSummon.cpp"),
            Object(Matching, "game/AControllerRemovedState.cpp"),
            Object(Matching, "game/APlayerSchedule.cpp"),
            Object(Matching, "game/APropPickupable.cpp"),
            Object(Matching, "game/APropStamper.cpp"),
            Object(Matching, "game/AAssetStreaming.cpp"),
            Object(Matching, "game/ALevelPackLoader.cpp"),
            Object(Matching, "game/AGameProgress.cpp"),
            Object(Matching, "game/ASaveFile.cpp"),
            Object(Matching, "game/SaveLoad.cpp"),
            Object(Matching, "game/SaveLoadSKU.cpp"),
            Object(Matching, "game/GCCheckCardState.cpp"),
            Object(Matching, "game/GCFindFileState.cpp"),
            Object(Matching, "game/GCDeleteFileState.cpp"),
            Object(Matching, "game/GCFormatCardState.cpp"),
            Object(Matching, "game/GCLoadFileState.cpp"),
            Object(Matching, "game/GCFinishedState.cpp"),
            Object(Matching, "game/GCMessageState.cpp"),
            Object(Matching, "game/GCCardRemovedState.cpp"),
            Object(Matching, "game/GCSaveFileState.cpp"),
            Object(Matching, "game/GCSaveFinishedState.cpp"),
            Object(Matching, "game/GCSaveLoadState.cpp"),
            Object(Matching, "game/AJellyFishHarvester.cpp"),
            Object(Matching, "game/AWeaponUpgradeState.cpp"),
            Object(Matching, "game/ACollisionManager2.cpp"),
            Object(Matching, "game/ACollisionModel.cpp"),
            Object(Matching, "game/ACollisionModelInstance.cpp"),
            Object(Matching, "game/ACollisionObject.cpp"),
            Object(Matching, "game/ACollisionHelpers.cpp"),
            Object(Matching, "game/APhaseFunctor.cpp"),
            Object(Matching, "game/ACollisionFunctor.cpp"),
            Object(Matching, "game/AEntityParams.cpp"),
            Object(Matching, "game/ALevelWorld.cpp"),
            Object(Matching, "game/ALevelTable.cpp"),
            Object(Matching, "game/ANickToonsWorldState.cpp"),
            Object(Matching, "game/AAbilityPod.cpp"),
            Object(Matching, "game/APropPlatform.cpp"),
            Object(Matching, "game/AModelLoader.cpp"),
            Object(Matching, "game/AModelManager.cpp"),
            Object(Matching, "game/AModelLoaderTRB.cpp"),
            Object(Matching, "game/AModelLoaderFX.cpp"),
            Object(Matching, "game/AModelLoaderSkin.cpp"),
            Object(Matching, "game/AModelLoaderWorld.cpp"),
            Object(Matching, "game/AMaterialLibraryManagerList.cpp"),
            Object(Matching, "game/AMaterialLibrary.cpp"),
            Object(Matching, "game/ALoadingScreenViewport.cpp"),
            Object(Matching, "game/ARendererCreate.cpp"),
            Object(Matching, "game/ACollisionHitPool.cpp"),
            Object(Matching, "game/AJoinManager.cpp"),
            # Files without code: settings that others load.
            Object(Matching, "game/AVoiceData.cpp"),
            Object(Matching, "game/ADoomsdayTrooperData.cpp"),
            Object(Matching, "game/ABossData.cpp"),
            Object(Matching, "game/AGhostData.cpp"),
            Object(Matching, "game/AGhostPirateData.cpp"),
            Object(Matching, "game/AGhostRatData.cpp"),
            Object(Matching, "game/AGoddardISDData.cpp"),
            Object(Matching, "game/AMiniFleabotData.cpp"),
            Object(Matching, "game/APhaseSoldierData.cpp"),
            Object(Matching, "game/APopperData.cpp"),
            Object(Matching, "game/ASyndicateGruntData.cpp"),
            Object(Matching, "game/AZombieData.cpp"),
            Object(Matching, "game/AVibrationManager.cpp"),
            Object(Matching, "game/AFonts.cpp"),
            Object(Matching, "game/AGUIAudioContext.cpp"),
            Object(Matching, "toshi/TGUIPropertySpec.cpp"),
            Object(Matching, "game/TGUIScreen.cpp"),
            Object(Matching, "game/TGUIManager.cpp"),
            Object(Matching, "game/TGUIStyle.cpp"),
            Object(Matching, "game/AAIBehaviour.cpp"),
            Object(Matching, "game/ADoomsdayTrooper.cpp"),
            Object(Matching, "game/AToyPool.cpp"),
            Object(Matching, "game/ASyndicateGrunt.cpp"),
            Object(Matching, "game/APopper.cpp"),
            Object(Matching, "game/AFleabotBoss.cpp"),
            Object(Matching, "game/ASandy.cpp"),
            Object(Matching, "game/APlanktonWalkBar.cpp"),
            Object(Matching, "game/AScrewHudElement.cpp"),
            Object(Matching, "game/ACharacterHudElement.cpp"),
            Object(Matching, "game/ALivesHudElement.cpp"),
            Object(Matching, "game/ASandyHudBar.cpp"),
            Object(Matching, "game/APlayerMarkerHudElement.cpp"),
            Object(Matching, "game/AVladWalkBar.cpp"),
            Object(Matching, "game/AWalkerBossBar.cpp"),
            Object(Matching, "game/ACamera.cpp"),
            Object(Matching, "game/Unk8005AFE8.cpp"),
            Object(Matching, "game/APlayerBehaviour.cpp"),
            Object(Matching, "game/ABob.cpp"),
            Object(Matching, "game/ADanny.cpp"),
            Object(Matching, "game/ATimmy.cpp"),
            Object(Matching, "game/ACalamitous.cpp"),
            Object(Matching, "game/ACrocker.cpp"),
            Object(Matching, "game/AIceCubeManager.cpp"),
            Object(Matching, "game/ASpawnRingEffect.cpp"),
            Object(Matching, "game/ASpawnRingManager.cpp"),
            Object(Matching, "game/AExplosionEffect.cpp"),
            Object(Matching, "game/AExplosionManager.cpp"),
            Object(Matching, "game/AWeatherManager.cpp"),
            Object(Matching, "game/ADPL1RatCatchingState.cpp"),
            Object(Matching, "game/AFXShaderHAL.cpp"),
            Object(Matching, "game/AGUIDisplayContext.cpp"),
            Object(Matching, "game/APropInteractable.cpp"),
            Object(Matching, "game/AGhost.cpp"),
            Object(Matching, "game/AMiniFleabot.cpp"),
            Object(Matching, "game/AWeaponBubbleWand.cpp"),
            Object(Matching, "game/APictureHudElement.cpp"),
            Object(Matching, "game/ACalamitousWalkBar.cpp"),
            Object(Matching, "game/ACounterHudElement.cpp"),
            Object(Matching, "game/ACrockerBossBar.cpp"),
            Object(Matching, "game/AFleabotBossBar.cpp"),
            Object(Matching, "game/AFloatHudElement.cpp"),
            Object(Matching, "game/AModelLighting.cpp"),
            Object(NonMatching, "game/ASkinRender.cpp"),
            Object(Matching, "game/AMultiViewportManager.cpp"),
            Object(Matching, "game/ARenderer.cpp"),
            Object(Matching, "game/ARendererLighting.cpp"),
            Object(Matching, "game/ASkyDome.cpp"),
            Object(Matching, "game/AStaticMesh.cpp"),
            Object(Matching, "game/ATextureLibraryManager.cpp"),
            Object(Matching, "game/AModel.cpp"),
            Object(Matching, "game/AModelInstance.cpp"),
            Object(Matching, "game/APlankton.cpp"),
            Object(Matching, "game/ASSeqActor.cpp"),
            Object(Matching, "game/ASSeqController.cpp"),
            Object(Matching, "game/AAttackSlots.cpp"),
            Object(Matching, "game/AJimmy.cpp"),
            Object(Matching, "game/AVlad.cpp"),
            Object(Matching, "game/AInputMapManager.cpp"),
            Object(Matching, "game/AAINode.cpp"),
            Object(Matching, "game/AAIConstants.cpp"),
            Object(Matching, "game/AAINodeHash.cpp"),
            Object(Matching, "game/ANetworkEditState.cpp"),
            Object(Matching, "game/AAISteer.cpp"),
            Object(Matching, "game/AParticleEmitter.cpp"),
            Object(Matching, "game/AAIMoveSolver.cpp"),
            Object(Matching, "game/AAINetwork.cpp"),
            Object(Matching, "game/AAINetworkCreationState.cpp"),
            Object(Matching, "game/AAIMoveProbe.cpp"),
            Object(Matching, "game/AOptionsScreen.cpp"),
            Object(Matching, "game/ACreditsScreen.cpp"),
            Object(Matching, "game/AUnlocksScreen.cpp"),
            Object(Matching, "game/AExtrasScreen.cpp"),
            Object(Matching, "game/ALoadGameScreen.cpp"),
            Object(Matching, "game/Unk7F00B204.cpp"),
            Object(Matching, "game/AMainMenuScreen.cpp"),
            Object(Matching, "game/AUnlockOptionScreen.cpp"),
            Object(Matching, "game/AConceptArtScreen.cpp"),
            Object(Matching, "game/AGalleryScreen.cpp"),
            Object(Matching, "game/ASaveSlotScreen.cpp"),
            Object(Matching, "game/AMoviesScreen.cpp"),
            Object(Matching, "game/AFrontEndSaveCheck.cpp"),
            Object(Matching, "game/ASavePrompt.cpp"),
            Object(Matching, "game/ASaveGameScreen.cpp"),
            Object(Matching, "game/AMainMenuStartScreen.cpp"),
            Object(Matching, "game/ALevelSelectScreen.cpp"),
            Object(Matching, "game/AMainMenuDialogState.cpp"),
            Object(Matching, "game/ASaveLoadScreen.cpp"),
            Object(Matching, "game/Unk7F00FBB4.cpp"),
            Object(Matching, "game/AGameLoader.cpp"),
            Object(Matching, "game/AAttackTables.cpp"),
            Object(Matching, "game/ACharCollision.cpp"),
            Object(Matching, "game/ANTCharEntity.cpp"),
            Object(Matching, "game/AGUIAnimatedPicture.cpp"),
            Object(Matching, "game/AGUIBackdrop.cpp"),
            Object(Matching, "game/AGUIHighlightBar.cpp"),
            Object(Matching, "game/AGUIMenuEntry.cpp"),
            Object(Matching, "game/AGUIPicture.cpp"),
            Object(Matching, "game/AGUIText.cpp"),
            Object(Matching, "game/ASelfRemovingRectangle.cpp"),
            Object(Matching, "game/A2GUIRenderer.cpp"),
            Object(Matching, "game/ASoundBankLoader.cpp"),
            Object(Matching, "game/AMusicManager.cpp"),
            Object(Matching, "game/ASoundManager.cpp"),
            Object(Matching, "game/ASoundBank.cpp"),
            Object(Matching, "game/ASoundBankFile.cpp"),
            Object(Matching, "game/APooledStrings.cpp"),
            Object(Matching, "game/APlayerEntity.cpp"),
            Object(Matching, "game/AAIScheduleRecord.cpp"),
            Object(Matching, "game/AAIScheduleManager.cpp"),
            Object(Matching, "game/AAITargetRegistry.cpp"),
            Object(Matching, "game/ASubquestItemManager.cpp"),
            Object(Matching, "game/ALivesManager.cpp"),
            Object(Matching, "game/APlayerManager.cpp"),
            Object(Matching, "game/ATokenManager.cpp"),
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
            Object(Matching, "toshi/TGCBuffer.cpp"),
            Object(Matching, "toshi/TRenderContextGC.cpp"),
            Object(Matching, "toshi/TTextureResourceHAL.cpp"),
            Object(Matching, "toshi/TVertexFactoryResource.cpp"),
            Object(Matching, "toshi/PProperties.cpp"),
            Object(Matching, "toshi/TGUIStretch5x1Component.cpp"),
            Object(Matching, "toshi/TGUIFont.cpp"),
            Object(Matching, "toshi/TGUIInputContext.cpp"),
            Object(Matching, "toshi/TGUIDeserialisable.cpp"),
            Object(Matching, "toshi/TGUITextureAnimationBlock.cpp"),
            Object(Matching, "toshi/TGUILayoutManager.cpp"),
            Object(Matching, "toshi/TGUIMemory.cpp"),
            Object(Matching, "toshi/TRenderGCInterface.cpp"),
            Object(Matching, "toshi/TRenderInterface.cpp"),
            Object(Matching, "toshi/TViewport_GC.cpp"),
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
            Object(Matching, "toshi/TSceneObject.cpp"),
            Object(Matching, "toshi/TGUIDisplayContext.cpp"),
            Object(Matching, "toshi/TScene.cpp"),
            Object(Matching, "toshi/PPropertyBlock.cpp"),
            Object(Matching, "toshi/TBoundingBox.cpp"),
            Object(Matching, "toshi/TApplication.cpp"),
            Object(Matching, "toshi/TBitArray.cpp"),
            Object(Matching, "toshi/TCameraObject.cpp"),
            Object(Matching, "toshi/TDebug.cpp"),
            Object(Matching, "toshi/TDList.cpp"),
            Object(Matching, "toshi/TEvent.cpp"),
            Object(Matching, "toshi/TFile.cpp"),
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
            Object(Matching, "toshi/TModel.cpp"),
            Object(Matching, "toshi/TManagedPtr.cpp"),
            Object(Matching, "toshi/TMath.cpp"),
            Object(Matching, "toshi/TMemory.cpp"),
            Object(Matching, "toshi/TMutexLock.cpp"),
            Object(Matching, "toshi/TPile.cpp"),
            Object(Matching, "toshi/TPlane.cpp"),
            Object(Matching, "toshi/TProfiler.cpp"),
            Object(Matching, "toshi/TQuaternion.cpp"),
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
            Object(Matching, "toshi/TTextureFactory.cpp"),
            Object(Matching, "toshi/TTextureResource.cpp"),
            Object(Matching, "toshi/TTransformObject.cpp"),
            Object(Matching, "toshi/TVertexFactoryResourceInterface.cpp"),
            Object(Matching, "toshi/TVertexPoolResourceInterface.cpp"),
            Object(Matching, "toshi/Unk7F2A7E70.cpp"),
            Object(Matching, "toshi/TInputDevice.cpp"),
            Object(Matching, "toshi/TInputDeviceController.cpp"),
            Object(Matching, "toshi/TInputDeviceKeyboard.cpp"),
            Object(Matching, "toshi/TInputDeviceMouse.cpp"),
            Object(Matching, "toshi/TInputInterface.cpp"),
            Object(Matching, "toshi/TInputGCDeviceController.cpp"),
            Object(Matching, "toshi/TInputGCInterface.cpp"),
            Object(Matching, "toshi/TSkeleton.cpp"),
            Object(Matching, "toshi/TString.cpp"),
            Object(Matching, "toshi/TStringManager.cpp"),
            Object(Matching, "toshi/TTask.cpp"),
            Object(Matching, "toshi/TTimer.cpp"),
            Object(Matching, "toshi/TTRB.cpp"),
            Object(Matching, "toshi/TTSF.cpp"),
            Object(Matching, "toshi/TUtil.cpp"),
            Object(Matching, "toshi/TVector2.cpp"),
            Object(Matching, "toshi/TVector3.cpp"),
            Object(Matching, "toshi/TVector4.cpp"),
            Object(Matching, "toshi/ACurve.cpp"),
            Object(Matching, "toshi/TWideString.cpp"),
            Object(Matching, "toshi/GCInit.cpp"),
            Object(Matching, "toshi/TModelSceneObject.cpp"),
        ],
        category="toshi",
    ),
    GameCLib("startup", [
        Object(Matching, "game/initvm.c"),
        Object(Matching, "game/DiscErrorText.c"),
    ]),
    # Code that the linker script puts after the other .text (config/GNOE78/ldscript.ld).
    GameCLib("tgfx", [Object(Matching, "toshi/TGFX_GC.c")], category="toshi", section=".text2"),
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

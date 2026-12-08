// Unit 0x7F074A30-0x7F074A90: two activity-index predicates, and the
// activity names of a function the linker removed (its strings "Walk" ...
// "Unknown activity" are all that is left of it in .rodata).

#include <new>
#include "toshi/Defines.h"

TBOOL Unk7F074A30(TINT a_iIndex);
TBOOL Unk7F074A30(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0x14: case 0x15: case 0x16: case 0x17:
    case 0x85: case 0x86:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TBOOL Unk7F074A60(TINT a_iIndex);
TBOOL Unk7F074A60(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0: case 1: case 0xF: case 0x10:
        return TTRUE;
    default:
        return TFALSE;
    }
}

// The removed function: returns an activity's name. The case values are a
// guess (in the order of the strings); only the strings remain.
const TCHAR *UnkStrippedActivityName(TINT a_iActivity) TSTRIPPED;
const TCHAR *UnkStrippedActivityName(TINT a_iActivity)
{
    switch (a_iActivity) {
    case 0x0: return "Walk";
    case 0x1: return "Idle";
    case 0x2: return "Run";
    case 0x3: return "Recoil";
    case 0x4: return "Scripted";
    case 0x5: return "SSIdle";
    case 0x6: return "Switch";
    case 0x7: return "Skid";
    case 0x8: return "SkidTurn";
    case 0x9: return "ChainedStruggle";
    case 0xA: return "ReceiveAbility";
    case 0xB: return "JumpUp";
    case 0xC: return "JumpApex";
    case 0xD: return "JumpDown";
    case 0xE: return "JumpEnd";
    case 0xF: return "AirBlastCharge";
    case 0x10: return "AirBlastCharging";
    case 0x11: return "AirBlastFire";
    case 0x12: return "SandyEscortIdle";
    case 0x13: return "EnemySpawn";
    case 0x14: return "LookAtEntity";
    case 0x15: return "StunnedStart";
    case 0x16: return "StunnedFlinch";
    case 0x17: return "Stunned";
    case 0x18: return "StunnedAwaken";
    case 0x19: return "Flee";
    case 0x1A: return "GruntShock";
    case 0x1B: return "GruntSpark";
    case 0x1C: return "DoomSpin";
    case 0x1D: return "DoomMissileAim";
    case 0x1E: return "DoomMissileCharge";
    case 0x1F: return "DoomMissileFire";
    case 0x20: return "GhostRageStart";
    case 0x21: return "GhostRageAttack";
    case 0x22: return "GhostRageEnd";
    case 0x23: return "JellyZap";
    case 0x24: return "JellyStun";
    case 0x25: return "JellyRecover";
    case 0x26: return "KnockBUp";
    case 0x27: return "KnockBApex";
    case 0x28: return "KnockBDown";
    case 0x29: return "KnockFUp";
    case 0x2A: return "KnockFApex";
    case 0x2B: return "KnockFDown";
    case 0x2C: return "KnockStand";
    case 0x2D: return "KnockForward";
    case 0x2E: return "Death";
    case 0x2F: return "Attack";
    case 0x30: return "GiantClamSnap";
    case 0x31: return "GiantClamRumble";
    case 0x32: return "GiantClamSpit";
    case 0x33: return "GiantClamTrampoline";
    case 0x34: return "PSoldierFlicker";
    case 0x35: return "PSoldierStrike";
    case 0x36: return "PSoldierWave";
    case 0x37: return "PSoldierSummonB";
    case 0x38: return "PSoldierSummon";
    case 0x39: return "PSoldierSummonE";
    case 0x3A: return "HarvesterFace";
    case 0x3B: return "HarvesterChase";
    case 0x3C: return "HarvesterSpitOut";
    case 0x3D: return "GoddardISDPulse";
    case 0x3E: return "GoddardISDBeam";
    case 0x3F: return "GoddardISDClaw";
    case 0x40: return "GoddardISDSpawn";
    case 0x41: return "GoddardISDSpawnOut";
    case 0x42: return "GhostSwing";
    case 0x43: return "GhostCharge";
    case 0x44: return "GhostPossess";
    case 0x45: return "GhostReappear";
    case 0x46: return "Summon";
    case 0x47: return "VladMissle";
    case 0x48: return "VladCluster";
    case 0x49: return "VladTeleportIn";
    case 0x4A: return "VladTeleportOut";
    case 0x4B: return "VladShield";
    case 0x4C: return "WalkerSlam";
    case 0x4D: return "WalkerJumpSlam";
    case 0x4E: return "WalkerDash";
    case 0x4F: return "WalkerDashCharge";
    case 0x50: return "WalkerGhostBlast";
    case 0x51: return "ACTIVITY_WalkerPhaseIn";
    case 0x52: return "ACTIVITY_WalkerPhaseOut";
    case 0x53: return "JackFentonPunch1";
    case 0x54: return "JackFentonStunned";
    case 0x55: return "JackFentonStunnedWalk";
    case 0x56: return "FleabotJumpUpStart";
    case 0x57: return "FleabotJumpUp";
    case 0x58: return "FleabotJumpDown";
    case 0x59: return "FleabotJumpDownEnd";
    case 0x5A: return "FleabotTurn";
    case 0x5B: return "FleabotMissile";
    case 0x5C: return "FleabotRecharge";
    case 0x5D: return "GorillaSmashAttack";
    case 0x5E: return "GorillaScarySmash";
    case 0x5F: return "FastMissile";
    case 0x60: return "SlowMissile";
    case 0x61: return "PopperTurn";
    case 0x62: return "Defend";
    case 0x63: return "JumpAttack";
    case 0x64: return "JumpAttackEnd";
    case 0x65: return "PickUp";
    case 0x66: return "PutDown";
    case 0x67: return "Throw";
    case 0x68: return "KnockBack";
    case 0x69: return "KnockDown";
    case 0x6A: return "Smashed";
    case 0x6B: return "KnockSmash";
    case 0x6C: return "QuarterBackSmash";
    case 0x6D: return "QuarterBackSmashRun";
    case 0x6E: return "QuarterBackCharging";
    case 0x6F: return "Soaking";
    case 0x70: return "Squirting";
    case 0x71: return "WaterJump";
    case 0x72: return "DoodleBobLure";
    case 0x73: return "GhostWail";
    case 0x74: return "Remedy";
    case 0x75: return "CrockerFall";
    case 0x76: return "CrockerFallEnd";
    case 0x77: return "CrockerReturn";
    case 0x78: return "CrockerPowerDrain";
    case 0x79: return "CrockerRapidMissiles";
    case 0x7A: return "CrockerToyBlast";
    case 0x7B: return "CrockerSpawnGrunts";
    case 0x7C: return "CrockerLaugh";
    case 0x7D: return "CrockerRiseOffScreen";
    case 0x7E: return "CrockerDescendToCentre";
    case 0x7F: return "CrockerRecover";
    case 0x80: return "CrockerMoveToStrafePosition";
    case 0x81: return "CrockerStrafe";
    case 0x82: return "CrockerStrafeEnd";
    case 0x83: return "CalamitousCycle";
    case 0x84: return "CalamitousRetaliate";
    case 0x85: return "CalamitousMissile";
    case 0x86: return "CalamitousChargedAttack";
    case 0x87: return "CalamitousStunned";
    case 0x88: return "CalamitousSummonStart";
    case 0x89: return "CalamitousSummonIdle";
    case 0x8A: return "CalamitousSummonEnd";
    case 0x8B: return "PlanktonSlam";
    case 0x8C: return "PlanktonFlee";
    case 0x8D: return "PlanktonDashIn";
    case 0x8E: return "PlanktonDashCharge";
    case 0x8F: return "PlanktonDash";
    case 0x90: return "PlanktonDashOut";
    default: return "Unknown activity";
    }
}

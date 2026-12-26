#ifndef GAME_AGAMEPLAYDATA_H
#define GAME_AGAMEPLAYDATA_H

#include "toshi/Defines.h"

// The tables behind AGameplayData, each its own object in the file. The
// original's names are unknown: classes and members are named after what the
// code does with them, and only what the code reads is here.

// The characters' health.
class AHealthTuning {
public:
    TINT m_iJimmy; // 0x0
    TINT m_iDanny; // 0x4
    TINT m_iTimmy; // 0x8
    TINT m_iBob; // 0xC
    TINT m_iDoomsdayTrooperUW; // 0x10
    void *m_pJackFenton; // 0x14: an int: his constructor copies it as a pointer
    TINT m_iSandy; // 0x18
    TINT m_iUnused1C; // 0x1C: 100, not read
};

// The weapons (what the shots and effects do is in AEffectTuning).
class AWeaponTuning {
public:
    TFLOAT m_fPhaseGravityScale; // 0x0: AWeaponPhaseShift: Danny's gravity while phased
    TFLOAT m_fPhaseMaxTime; // 0x4: how long the second mode lasts
    TFLOAT m_fPhaseDelay; // 0x8: the time before it can be used again
    TINT m_iPhaseEnergyRate; // 0xC: the energy the second mode takes per second
    TFLOAT m_fStarComboTime; // 0x10: ATimmy's combo window
    TFLOAT m_fCleftUpgradedRange; // 0x14: AWeaponCleftBoyWonder's shot range (upgraded)
    TFLOAT m_fCleftRange; // 0x18
    TFLOAT m_fDoodleThrowDrop; // 0x1C: AWeaponDoodleBob reads these three
    TFLOAT m_fDoodleThrowMin; // 0x20
    TFLOAT m_fDoodleThrowMax; // 0x24
    TFLOAT m_fDoodleBounceTime; // 0x28: AProjectileDoodleBob's bounce timer
    TFLOAT m_fDoodleGravity; // 0x2C: its falling acceleration
    TFLOAT m_fDoodleImpulse; // 0x30: its forward impulse
    TFLOAT m_fDoodleSpread; // 0x34: its random spread
    TFLOAT m_fDoodleSwitchAngle; // 0x38: its maximum switch angle
    TFLOAT m_fDoodleSwitchRadius; // 0x3C: its switch search radius
    TFLOAT m_fDoodleBounceImpulse; // 0x40: its bounce impulse; ADoodleLure divides its fade by it
    TFLOAT m_fDoodleBigScale; // 0x44: ADoodleLure's scale when it is big
    TFLOAT m_fUnused48; // 0x48: 0.1, not read
    TFLOAT m_fBombPickupTime; // 0x4C: the bomb's pickup timer
    TFLOAT m_fBubbleSpeed; // 0x50: AWeaponBubbleWand's bubble speed
    TFLOAT m_fBubbleCheckDistance; // 0x54: AWeaponBubbleWand reads it
    TFLOAT m_fBombSearchRadius; // 0x58: the bomb's search radius
    TFLOAT m_fBombThrownRadius; // 0x5C: its radius when thrown
    TFLOAT m_fBombPlanktonRadius; // 0x60: its search radius for Plankton
    TFLOAT m_fRemedyDelay; // 0x64: ATimmy's remedy-box delay
    TFLOAT m_fUnused68; // 0x68: 1.0, not read
    TINT m_iRemedyLife1; // 0x6C: the life AWeaponRemedy gives per second, by its level
    TINT m_iRemedyLife2; // 0x70
    TINT m_iRemedyLife3; // 0x74
    TFLOAT m_fGloveEffectSpeed; // 0x78: AWeaponFoamGloves' glove effect speed
    TFLOAT m_fGloveEffectSpeed2; // 0x7C: the same for its other kind of effect
    TFLOAT m_fShrinkTime; // 0x80: how long a shrunk character stays small (attack kind 4)
    TFLOAT m_fShrinkTime2; // 0x84: (attack kind 5)
    TFLOAT m_fShrinkScale; // 0x88: the scale AEnemy shrinks to
    TFLOAT m_fShrinkGunCharge; // 0x8C: AJimmy's shrink-gun charge time
    TFLOAT m_fShrinkAimRange; // 0x90: AWeaponShrinkGun's aiming code reads it
    TINT m_iUnused94; // 0x94: 5, not read
    TFLOAT m_fShrinkRange; // 0x98: the shrink ray's length (AJimmyBehaviour's attack range)
    TFLOAT m_fShrinkRangeExtra; // 0x9C: added to it for APlayerEntity's enemy search (kind 7)
    TFLOAT m_fShrinkJumpRadius; // 0xA0: how far the ray jumps to the next character
};

// The players' markers and bars.
class AHudTuning {
public:
    TFLOAT m_fMarkerFadeTime; // 0x0
    TFLOAT m_fUnused04; // 0x4: 0.25, not read
    TFLOAT m_fMarkerMinDistance; // 0x8: APlayerMarkerHudElement clamps the camera's distance to these two
    TFLOAT m_fMarkerMaxDistance; // 0xC
    TFLOAT m_fMarkerOffset; // 0x10
    TFLOAT m_fMarkerOffset2; // 0x14
    TFLOAT m_fMarkerNear; // 0x18
    TFLOAT m_fMarkerFar; // 0x1C
    TINT m_iEnergyStep; // 0x20: how much energy APlayerEntity adds or takes at a time
    TFLOAT m_fLifeStep; // 0x24: the same for life (ANTCharEntity::GetLifeStep)
    TFLOAT m_fEnemyLifeStep; // 0x28
    TFLOAT m_fMarkerFadeSpeed; // 0x2C
    TFLOAT m_fMarkerRed; // 0x30
    TFLOAT m_fMarkerGreen; // 0x34
    TFLOAT m_fMarkerBlue; // 0x38
};

// A distance or a time for each kind of knockback (ANTCharEntity::m_iKnockbackKind).
class AKnockbackTuning {
public:
    TFLOAT m_fKind1; // 0x0
    TFLOAT m_fKind2; // 0x4
    TFLOAT m_fKind3; // 0x8
    TFLOAT m_fKind4; // 0xC
    TFLOAT m_fKind5; // 0x10
    TFLOAT m_fKind6; // 0x14
    TFLOAT m_fKind7; // 0x18
    TFLOAT m_fKind8; // 0x1C
    TFLOAT m_fKind9; // 0x20
};

// Things that fit in none of the others.
class AGeneralTuning {
public:
    TFLOAT m_fDeathZoneTime; // 0x0
    TFLOAT m_fEnemySpawnTime; // 0x4: AEnemyTrigger: divided among the enemies
    TFLOAT m_fEscortSpread; // 0x8
    TFLOAT m_fEscortDistance; // 0xC: ASandyBehaviourEscort's distance threshold
    TFLOAT m_afUnused10[3]; // 0x10: 6.0, 7.0 and 15.0, not read
    TFLOAT m_fGearTargetLimit; // 0x1C: AWeaponQuarterBackGear
    TFLOAT m_fGearDashSpeed; // 0x20
    TFLOAT m_fUnused24; // 0x24: 0.5, not read
    TFLOAT m_fKnockbackFall4; // 0x28: the downward speed of the knockback kinds 4 to 9
    TFLOAT m_fKnockbackFall5; // 0x2C
    TFLOAT m_fKnockbackFall6; // 0x30
    TFLOAT m_fKnockbackFall7; // 0x34
    TFLOAT m_fKnockbackFall8; // 0x38
    TFLOAT m_fKnockbackFall9; // 0x3C
    TFLOAT m_fGearMaxSpeed; // 0x40
    TFLOAT m_fGearTraction; // 0x44
    TFLOAT m_fGearAttackTime; // 0x48
    TFLOAT m_fGearTurnX; // 0x4C: AJimmy's turn settings during the attack
    TFLOAT m_fGearTurnY; // 0x50
    TFLOAT m_afGearTurnZW[2]; // 0x54
    TFLOAT m_fRespawnTime; // 0x5C: a countdown of APlayerEntity (0x504)
    TFLOAT m_fUnused60; // 0x60: 3.0, not read
    TINT m_iLives; // 0x64: the lives at the start
    TFLOAT m_fRespawnHealth; // 0x68: the part of its health a player comes back with
    TINT m_iUnused6C; // 0x6C: 0, not read (so its type is a guess)
    TFLOAT m_fAttackMemory; // 0x70: APlayerEntity: compared with the time since the last attack
    TFLOAT m_afUnused74[5]; // 0x74: 1.0, 0.5, 0.05, 0.1 and 0.2, not read
    TFLOAT m_fEnergyPerDamage; // 0x88
    TFLOAT m_fLureRadius; // 0x8C: ADoodleLure
    TFLOAT m_fLureTime; // 0x90
    TFLOAT m_fLuredTime; // 0x94: how long an enemy looks at the lure
    TFLOAT m_fDoodleSwitchFall; // 0x98: AProjectileDoodleBob: the falling speed onto a switch
    TFLOAT m_fClamView; // 0x9C: AGiantClamBehaviour's bearing limit (degrees)
    TFLOAT m_fClamSearchCone; // 0xA0: its search cone (degrees)
    TFLOAT m_fUnusedA4; // 0xA4: 0.5, not read
    TFLOAT m_fPlayerNearDistanceSq; // 0xA8: compared with a player's squared XZ distance
    TFLOAT m_fEnemyHideTime; // 0xAC: AEnemy: started when it is hidden
    TFLOAT m_fLowEnergyTime; // 0xB0: APlayerEntity: compared with the time on low energy
    TFLOAT m_fChargeRumbleTime; // 0xB4: APlayerEntity's slot 11
};

// APropWater's tuning.
class AWaterTuning {
public:
    TFLOAT m_fChangeDelay; // 0x0: the time before the level starts to move
    TFLOAT m_fRiseDelay; // 0x4: the time between two rises by the water spray
    TINT m_iHitsToRise; // 0x8: the spray hits that raise it one level
    TFLOAT m_fLevelSpeed; // 0xC
};

// Two values per player character (APlayerEntity's slots 124 and 125).
class APerCharacterTuning {
public:
    TFLOAT m_fJimmy1; // 0x0
    TFLOAT m_fDanny1; // 0x4
    TFLOAT m_fTimmy1; // 0x8
    TFLOAT m_fBob1; // 0xC
    TFLOAT m_fJimmy2; // 0x10
    TFLOAT m_fDanny2; // 0x14
    TFLOAT m_fTimmy2; // 0x18
    TFLOAT m_fBob2; // 0x1C
};

// The pickups.
class APickupTuning {
public:
    TFLOAT m_fAcceleration; // 0x0: APickup2's, towards the player who collects it
    TFLOAT m_fSearchRadius; // 0x4
    TFLOAT m_fBlinkTime; // 0x8: APickupSolid::StartBlink copies these two
    TINT m_iNumBlinks; // 0xC
    TINT m_iMinDroppedTokens; // 0x10: the tokens a player loses (APlayerEntity::DropTokens)
    TINT m_iMaxDroppedTokens; // 0x14
    TFLOAT m_fDropChance; // 0x18: in percent (AEnemy)
};

// AGndMotorComponent's friction.
class AGroundTuning {
public:
    TFLOAT m_fGroundFriction; // 0x0
    TFLOAT m_fGroundTraction; // 0x4
    TFLOAT m_fAirFriction; // 0x8
};

// The effects, projectiles and what the weapons fire.
class AEffectTuning {
public:
    TFLOAT m_fDustRingDelay; // 0x0: AShockwave's burst of dust particles
    TINT m_iDustRingCount; // 0x4
    TFLOAT m_fShockwaveHeight; // 0x8: above the ground
    TFLOAT m_fGlowRingScale; // 0xC: AGlowManager
    TFLOAT m_fIceCubeScale; // 0x10: times the frozen entity's size
    TFLOAT m_fIceCubeTime; // 0x14
    TFLOAT m_fCrystalIceTime; // 0x18
    TFLOAT m_fCrystalIceFadeTime; // 0x1C
    TFLOAT m_fCrystalIceTilt; // 0x20: the most it leans, to either side
    TFLOAT m_fAirBlastSpin; // 0x24
    TFLOAT m_fAirBlastTime1; // 0x28: AProjectileAirBlast subtracts these three from its duration
    TFLOAT m_fAirBlastTime2; // 0x2C
    TFLOAT m_fAirBlastTime3; // 0x30
    TFLOAT m_fAirBlastConeScale; // 0x34
    TFLOAT m_fAirBlastConeOffset; // 0x38
    TFLOAT m_fGrenadeScaleTime; // 0x3C: the air-blast grenade
    TFLOAT m_fGrenadeAcceleration; // 0x40
    TFLOAT m_fGrenadePitch; // 0x44: the angle it is thrown at (degrees)
    TFLOAT m_fGrenadeSpeed; // 0x48
    TFLOAT m_fGrenadeHitTime; // 0x4C: its life after a hit
    TFLOAT m_fGrenadeBlastRadius; // 0x50
    TFLOAT m_afVortexSpins[2]; // 0x54: the vortex models' rotation speeds
    TFLOAT m_fVortexGrowTime; // 0x5C
    TFLOAT m_fVortexTime; // 0x60
    TFLOAT m_fVortexDrop; // 0x64: subtracted from the vortex effect's y
    TFLOAT m_fFlarePitch; // 0x68: the angle AWeaponFlareGun fires at (degrees)
    TFLOAT m_fStarSpeed; // 0x6C: AWeaponStarFlinger's projectile speed
    TFLOAT m_fStarAngle; // 0x70: the angle between its projectiles
    TFLOAT m_fPooferTime; // 0x74: AProjectilePocketPoofer
    TFLOAT m_fFreezeChargedSpeed; // 0x78: AWeaponFreezeRay
    TFLOAT m_fFreezeSpeed; // 0x7C
    TFLOAT m_fFreezePitch; // 0x80: (degrees)
    TFLOAT m_fSnowflakeTurnSpeed; // 0x84
    TFLOAT m_fSnowflakeScale; // 0x88
    TFLOAT m_fFreezeGlowWidth; // 0x8C
    TFLOAT m_fFreezeGlowLength; // 0x90
    TFLOAT m_fFreezeTraceTime2; // 0x94: AProjectileFreezeRay
    TFLOAT m_fFreezeTraceTime; // 0x98
    TFLOAT m_fFreezeTraceDistance; // 0x9C
    TFLOAT m_fFreezeTrailMinTime; // 0xA0
    TFLOAT m_fFreezeTrailMaxTime; // 0xA4
    TFLOAT m_fFreezeTrailSpread; // 0xA8
    TFLOAT m_fFreezeChargedSpin; // 0xAC: AProjectileFreezeRayCharged
    TFLOAT m_fFreezeChargedAcceleration; // 0xB0
    TINT m_iFreezeShards; // 0xB4: the number of shards it fires
    TFLOAT m_fFreezeShardHeight; // 0xB8
    TFLOAT m_fFreezeShardSpread; // 0xBC
    TFLOAT m_fFreezeRadius; // 0xC0
    TFLOAT m_fFreezeCrystalTime; // 0xC4
    TFLOAT m_fFreezeMinScale1; // 0xC8: the bounds of its two models' scales
    TFLOAT m_fFreezeMinScale2; // 0xCC
    TFLOAT m_fFreezeMaxScale1; // 0xD0
    TFLOAT m_fFreezeMaxScale2; // 0xD4
    TFLOAT m_fCleftHitDistance; // 0xD8: AProjectileCleft's enemy collision distance
    TFLOAT m_fUnusedDC; // 0xDC: 2.0, not read
    TFLOAT m_fCleftCrackMin; // 0xE0: the bounds of a random time of AProjectileCleft (0x48)
    TFLOAT m_fCleftCrackMax; // 0xE4
    TFLOAT m_fCleftShotSpeed; // 0xE8: AWeaponCleftBoyWonder's shot speed
    TFLOAT m_fCrystalFireMin; // 0xEC: ACrystalFire reads these two bounds
    TFLOAT m_fCrystalFireMax; // 0xF0
    TFLOAT m_fCleftShotHeight; // 0xF4: AWeaponCleftBoyWonder's shot height
    TFLOAT m_fCleftGroundDistance; // 0xF8: its ground search distance
    TFLOAT m_fCleftGroundHeight; // 0xFC: the shot's height above the ground
    TFLOAT m_fRemedyMinTime; // 0x100: AWeaponRemedy: the time between two particles
    TFLOAT m_fRemedyMaxTime; // 0x104
    TFLOAT m_fRemedySpread; // 0x108
    TFLOAT m_fRemedyMinSpeed; // 0x10C
    TFLOAT m_fRemedyMaxSpeed; // 0x110
    TFLOAT m_fRemedyGroundSize; // 0x114
    TFLOAT m_fRemedyGlowWidth; // 0x118
    TFLOAT m_fRemedyGlowHeight; // 0x11C
    TFLOAT m_fRemedyEffectHeight; // 0x120
    TFLOAT m_fRemedyStartTime; // 0x124
    TFLOAT m_fRemedyRangeX; // 0x128
    TFLOAT m_fRemedyRangeZ; // 0x12C
    TFLOAT m_fRemedySwing; // 0x130: the first two arguments of its swinging value (0x90)
    TFLOAT m_fRemedySwingPull; // 0x134
    TFLOAT m_fDannyFollowerSize; // 0x138: ADanny::GetFollowerSize
    TFLOAT m_fGhostFistShotSpeed; // 0x13C
    TFLOAT m_afUnused140[5]; // 0x140: 0.5, 1.0 and three times 0.2, not read
    TFLOAT m_fGhostFistSpeed; // 0x154: the ghost fist's speed when flag 4 is set
    TFLOAT m_fUnused158; // 0x158: 0.75, not read
    TFLOAT m_afWailDelays[2]; // 0x15C: AWeaponGhostWail's starting values (negated)
    TFLOAT m_afWailIntervals[2]; // 0x164: AWeaponGhostWail's firing intervals
    TFLOAT m_fUnused16C; // 0x16C: 0.6, not read
    TFLOAT m_fJimmyEffectHeight; // 0x170: the characters' slot 158
    TFLOAT m_fTimmyEffectHeight; // 0x174
    TFLOAT m_fDannyEffectHeight; // 0x178
    TFLOAT m_fBobEffectHeight; // 0x17C
    TFLOAT m_fPhaseRingSize; // 0x180: APhaseSoldierSummon
    TFLOAT m_fPhaseStartTime; // 0x184
    TFLOAT m_fPhaseEndTime; // 0x188
    TFLOAT m_fPickupRibbonTime; // 0x18C: APickupSolid's ribbon
};

// The players' idle animations.
class AIdleTuning {
public:
    TINT m_iOneIn; // 0x0: the chance: one in this many
    TFLOAT m_fMinDelay; // 0x4
    TFLOAT m_fMaxDelay; // 0x8
};

// How long each kind of attack stuns (AEnemy::Stun, AZombieBase::StartStun).
class AStunTuning {
public:
    TFLOAT m_fUnk00; // 0x0: AEnemy
    TFLOAT m_fUnk04; // 0x4: attacks 0x28 to 0x2B
    TFLOAT m_afUnused08[2]; // 0x8: 2.0 both, not read
    TFLOAT m_fUnk10; // 0x10: 0x1B, 0x1C
    TFLOAT m_fUnused14; // 0x14: 4.0, not read
    TFLOAT m_fUnk18; // 0x18: 0x27
    TFLOAT m_fUnk1C; // 0x1C: 0x21
    TFLOAT m_fUnk20; // 0x20: 3
    TFLOAT m_fUnk24; // 0x24: 6
    TFLOAT m_fUnk28; // 0x28
    TFLOAT m_fUnk2C; // 0x2C: 12
    TFLOAT m_fUnk30; // 0x30: 13
};

// How far each enemy sees, or attacks from.
class ARangeTuning {
public:
    TFLOAT m_fDoomsdayTrooper; // 0x0
    TFLOAT m_fGiantClam; // 0x4
};

// The attack range of each player character's weapons (GetAttackRange).
class APlayerRangeTuning {
public:
    TFLOAT m_fJimmyWeapon0; // 0x0
    TFLOAT m_fJimmyWeapon3; // 0x4
    TFLOAT m_fJimmyWeapon2; // 0x8
    TFLOAT m_fTimmyTarget; // 0xC: APlayerEntity's search radius for Timmy with weapon 0
    TFLOAT m_fTimmyWeapon0; // 0x10
    TFLOAT m_fTimmyWeapon3; // 0x14
    TFLOAT m_fTimmyWeapon2; // 0x18
    TFLOAT m_fDannyWeapon0; // 0x1C
    TFLOAT m_fDannyWeapon3; // 0x20
    TFLOAT m_fDannyWeapon2; // 0x24
    TFLOAT m_fBobWeapon0; // 0x28
    TFLOAT m_fBobWeapon3; // 0x2C
    TFLOAT m_fBobWeapon1; // 0x30
    TFLOAT m_fBobWeapon2; // 0x34
};

// How far each close-range attack reaches, and how wide.
class AAimTuning {
public:
    TFLOAT m_fGhostFistReach1; // 0x0: AWeaponGhostFist: a reach and an aim angle (degrees) for each kind of hit
    TFLOAT m_fGhostFistAngle1; // 0x4
    TFLOAT m_fGhostFistReach2; // 0x8
    TFLOAT m_fGhostFistAngle2; // 0xC
    TFLOAT m_fGhostFistReach3; // 0x10
    TFLOAT m_fGhostFistAngle3; // 0x14
    TFLOAT m_fGhostFistReach4; // 0x18
    TFLOAT m_fGhostFistAngle4; // 0x1C
    TFLOAT m_fCleftReach1; // 0x20: AWeaponCleftBoyWonder's two combo hits and its slam
    TFLOAT m_fCleftAngle1; // 0x24
    TFLOAT m_fCleftReach2; // 0x28
    TFLOAT m_fCleftAngle2; // 0x2C
    TFLOAT m_fCleftSlamReach; // 0x30
    TFLOAT m_fCleftSlamAngle; // 0x34
    TFLOAT m_fGlovesReach; // 0x38: AWeaponFoamGloves
    TFLOAT m_fGlovesAngle; // 0x3C
    TFLOAT m_fKarateLungeSpeed; // 0x40: ABob
    TFLOAT m_fStarReach; // 0x44: AWeaponStarFlinger
    TFLOAT m_fStarAngle; // 0x48
    TFLOAT m_fAirBlasterReach; // 0x4C: AWeaponAirBlaster
    TFLOAT m_fAirBlasterAngle; // 0x50
};

// The gameplay tuning (the TRB symbol lbl_80053078 is resolved into the
// pointer AGameplayData::ms_pSingleton at start-up).
class AGameplayData {
public:
    AHealthTuning *m_pHealth; // 0x0
    // 0x4: a table of ints: GetAttackDamage reads a hit's damage from it, and
    // AEnemy scales the damage by its first word (a percentage).
    TINT *m_piAttackDamage;
    AWeaponTuning *m_pWeapons; // 0x8
    AHudTuning *m_pHud;        // 0xC
    TINT *m_piKnockbackKinds;  // 0x10: a kind of knockback for each attack (GetAttackKnockback)
    AKnockbackTuning *m_pKnockbackDistances; // 0x14: divided by the times: the speed
    AKnockbackTuning *m_pKnockbackTimes;     // 0x18
    TINT *m_piEnergyCosts;                   // 0x1C: AWeaponManager::GetEnergyCost's table
    AGeneralTuning *m_pGeneral;              // 0x20
    AWaterTuning *m_pWater;                  // 0x24
    APerCharacterTuning *m_pPerCharacter;    // 0x28
    APickupTuning *m_pPickups;               // 0x2C
    AGroundTuning *m_pGround;                // 0x30
    AEffectTuning *m_pEffects;               // 0x34
    AIdleTuning *m_pIdle;                    // 0x38
    AStunTuning *m_pStunTimes;               // 0x3C
    ARangeTuning *m_pSightRanges;            // 0x40
    ARangeTuning *m_pAttackRanges;           // 0x44
    APlayerRangeTuning *m_pPlayerRanges;     // 0x48
    AAimTuning *m_pAiming;                   // 0x4C

    AHudTuning *GetHud() const;

    static AGameplayData *ms_pSingleton;
};

inline AHudTuning *AGameplayData::GetHud() const
{
    return m_pHud;
}

#endif

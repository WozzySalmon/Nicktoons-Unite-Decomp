#ifndef GAME_ABOSSDATA_H
#define GAME_ABOSSDATA_H

#include "toshi/Defines.h"

class TTRB;

// The bosses' tuning, behind the pointer at 0x80195B1C. The original's names
// are unknown: classes and members are named after what the code does with
// them, and only what the code reads is here.

// How far each boss sees.
class ABossSightTuning {
public:
    TFLOAT m_fVlad; // 0x0
    TFLOAT m_fWalker; // 0x4
    TFLOAT m_fFleabotBoss; // 0x8
    TFLOAT m_fHarvester; // 0xC
};

// The ranges of the bosses' attacks.
class ABossAttackTuning {
public:
    TFLOAT m_fWalkerGrabRange; // 0x0: the length of AWalkerGrabBeam
    TFLOAT m_fWalkerFar; // 0x4: AWalkerBehaviour's attack range: from m_fWalkerNear to this
    TFLOAT m_fWalkerNear; // 0x8
    TFLOAT m_fFleabotRadius; // 0xC: AFleabotBossBehaviour's search radius
    TFLOAT m_fFleabotSpeed; // 0x10
    TFLOAT m_fHarvesterRange; // 0x14
    TFLOAT m_fCalamitousAimMin; // 0x18: the nearest and farthest player ACalamitous picks, for each of its weapons
    TFLOAT m_fCalamitousNear; // 0x1C
    TFLOAT m_fCalamitousTargetMin1; // 0x20
    TFLOAT m_fCalamitousTargetMax; // 0x24
    TFLOAT m_fCalamitousTargetMin2; // 0x28
    TFLOAT m_fCalamitousAimMax; // 0x2C
    TFLOAT m_fShrinkRayRadius; // 0x30: AShrinkRayEffect's search radius
};

// What the bosses' attacks look like and how they move.
class ABossEffectTuning {
public:
    TFLOAT m_fWalkerShockwaveWidth; // 0x0: subtracted from AWalkerShockwave's radius: its inner one
    TFLOAT m_fWalkerTrailStep; // 0x4
    TFLOAT m_fVladShotSpeed; // 0x8: the speed of the shots from the hand (AActor, ACalamitous)
    TFLOAT m_fVladShotRadius; // 0xC: AProjectileVlad's search radius
    TFLOAT m_afFistScaleSpeeds[2]; // 0x10: Vlad's fist models' scale speeds (AVladFistAttack)
    TFLOAT m_fFistGlowLow; // 0x18: the fist glow's low scale
    TFLOAT m_fFistGlowHigh; // 0x1C: its high scale
    TFLOAT m_fFistPulseTime; // 0x20: its pulse time
    TFLOAT m_fFirstMissileDelay; // 0x24: the first missile's delay
    TFLOAT m_fMinMissileDelay; // 0x28: the shortest and longest delays between missiles
    TFLOAT m_fMaxMissileDelay; // 0x2C
    TFLOAT m_fMissileRangeX; // 0x30: where the missiles start, around the hands
    TFLOAT m_fMissileRangeZ; // 0x34
    TFLOAT m_fMissileHeight; // 0x38
    TFLOAT m_fMissileOffsetZ; // 0x3C
    TFLOAT m_fFistMissileSpeed; // 0x40: the fist missiles' speed
    TFLOAT m_fFistMissileSize; // 0x44
    TFLOAT m_fFistMissilePulse; // 0x48: the first two arguments of its pulse
    TFLOAT m_fFistMissilePulsePull; // 0x4C
    TFLOAT m_fUnk50; // 0x50: the last argument of its hit object
    TFLOAT m_fFleabotShockwaveSpeed; // 0x54: the fleabot boss's shockwave speed (mode 0)
    TFLOAT m_fFleabotShockwaveSpeedUp; // 0x58
    TFLOAT m_fFleabotShockwaveSize; // 0x5C
    TFLOAT m_fShockwaveWidth; // 0x60: its inner radius is this much smaller (APlanktonShockwave too)
    TFLOAT m_fGrenadeShockwave1; // 0x64: the last three arguments of the shockwave of Plankton's and the fleabot boss's bombs
    TFLOAT m_fGrenadeShockwave2; // 0x68
    TFLOAT m_fGrenadeShockwave3; // 0x6C
    TFLOAT m_fVacuumScaleSpeed1; // 0x70: APopperVacuum's two scale speeds
    TFLOAT m_fVacuumScaleSpeed2; // 0x74
    TFLOAT m_fBeamLength; // 0x78: APlankton's beam length
};

// The object at +0xC of ABossData. This is distinct from the object at
// +0x4/+0x8/+0x10: AWalkerBehaviour::SelectSchedule loads its first word with `lwz` and compares
// it with a pointer, so that word is an integer here. The rest of the fields
// are the ones the other units read through this pointer, at their offsets.
struct ABossTuning {
    TINT m_iWalkerMaxHits;        // 0x00
    TINT m_iWalkerPhaseDamageLeft;        // 0x04: read with lwz by AWalker
    TFLOAT m_fWalkerMinDelay;       // 0x08
    TFLOAT m_fWalkerMaxDelay;       // 0x0C
    TFLOAT m_fState3TimeLow;      // 0x10: AWalker's state 3 time range (low)
    TFLOAT m_fState3TimeHigh;      // 0x14: (high)
    TFLOAT m_fWalkerTaskTime1;      // 0x18
    TFLOAT m_fWalkerTaskTime2;      // 0x1C
    TFLOAT m_fWaterCannonLimits;      // 0x20: AJellyFishHarvester's water-cannon limits
    TFLOAT m_fHarvesterBubblePeriod;
    TFLOAT m_fBubblePopTime;
    TFLOAT m_fHarvesterShotSpeed;
    TFLOAT m_fWaterCannonRadius;      // 0x30: AProjectileWaterCannon's search radius
    TFLOAT m_fSuckAcceleration;      // 0x34: AJellyFishHarvester's suck acceleration
    TFLOAT m_fHarvesterCannonDelay;      // 0x38
    TFLOAT m_fGrabLimit;      // 0x3C: AJellyFishHarvester's grab limit
    TFLOAT m_fHarvesterRechargeTime;      // 0x40
    TFLOAT m_fHarvesterRechargeWait;      // 0x44
    TFLOAT m_fHarvesterRiseTime;      // 0x48
    TFLOAT m_fHarvesterSpeed;      // 0x4C
    TFLOAT m_fFleabotJumpTime;      // 0x50
    TFLOAT m_fFleabotParticleColour;      // 0x54: the fleabot boss's particle colour
    TFLOAT m_fFleabotMinDelay1;      // 0x58
    TFLOAT m_fFleabotMaxDelay1;      // 0x5C
    TFLOAT m_fFleabotMinDelay2;      // 0x60
    TFLOAT m_fFleabotMaxDelay2;      // 0x64
    TFLOAT m_fFleabotLowHealth;      // 0x68
    TFLOAT m_fFleabotStaggerDamage;      // 0x6C
    TFLOAT m_fFleabotRechargeTime;      // 0x70
    TFLOAT m_fFleabotRechargeFraction;      // 0x74
    union {
        TFLOAT m_fUnk78;  // 0x78: APlankton's beam length
        TINT m_iFleabotHitLimit;    // 0x78: the fleabot boss's hit count before its phase change
    };
    TINT m_iMaxMiniFleabots;        // 0x7C
    TFLOAT m_fFleabotShakeDegrees;      // 0x80
    TFLOAT m_fFleabotShakeDelay;      // 0x84
    TFLOAT m_fFleabotShakePeriod;      // 0x88
    TFLOAT m_fFleabotShakeStart;      // 0x8C
    TFLOAT m_fFleabotShakeYaw;      // 0x90
    TFLOAT m_fFleabotShakePitch;      // 0x94
    TFLOAT m_fFleabotShake1;      // 0x98
    TFLOAT m_fFleabotShake2;      // 0x9C
    TFLOAT m_fFleabotShake3;      // 0xA0
    TFLOAT m_fDelayAfterFist;      // 0xA4: the delay after Vlad's fist attack
    TFLOAT m_fVladBarSpeed;      // 0xA8: AVlad's health-bar interpolation
    TFLOAT m_fVladBarSpeedHigh;      // 0xAC
    TFLOAT m_fVladMinDelay1;      // 0xB0
    TFLOAT m_fVladMaxDelay1;      // 0xB4
    TFLOAT m_fVladMinDelay2;      // 0xB8
    TFLOAT m_fVladMaxDelay2;      // 0xBC
    TFLOAT m_fVladMinDelay3;      // 0xC0
    TFLOAT m_fVladMaxDelay3;      // 0xC4
    TFLOAT m_fVladDelay4;      // 0xC8
    TINT m_iVladStunDamage;        // 0xCC: the damage that stuns Vlad (AVlad::m_iUnk42C)
    TFLOAT m_fVladStunRecovery;      // 0xD0: how often Vlad's stun damage (AVlad::m_iUnk42C) goes down by one
    TFLOAT m_fCrockerStageTime0;      // 0xD4
    TFLOAT m_fCrockerStageTime1;      // 0xD8
    TFLOAT m_fCrockerStageTime2;      // 0xDC
    TFLOAT m_fPossessionTime;      // 0xE0: how long Danny can possess a character (APlayerEntity)
    TFLOAT m_fSeekerMissileTime;      // 0xE4
    TFLOAT m_fPlanktonWaitTime;       // 0xE8
    TFLOAT m_fPlanktonChargeTime1;       // 0xEC
    TFLOAT m_fPlanktonChargeTime2;       // 0xF0
    TFLOAT m_fPlanktonGrenadeSpeed;       // 0xF4
    TFLOAT m_fPlanktonTaskTime;      // 0xF8
    TFLOAT m_fPlanktonMinionTime;       // 0xFC: read by APlankton::GetMinionTime
    TFLOAT m_fCrockerGunSpread;      // 0x100: ACalamitous's Crocker gun: the spread of a burst, in degrees
    TINT m_iCrockerGunShots;        // 0x104: ... and its number of shots
    TFLOAT m_fVladGunSpread;      // 0x108: ACalamitous's Vlad gun: the spread of a burst, in degrees
    TINT m_iVladGunShots;        // 0x10C: ... and its number of shots
    TFLOAT m_fFirstShrinkRayTime;      // 0x110: ACalamitous's time to the first shrink ray
    TFLOAT m_fMinShrinkRayTime;      // 0x114: ACalamitous's shortest time between two shrink rays
    TFLOAT m_fMaxShrinkRayTime;      // 0x118: ACalamitous's longest time between two shrink rays
    TFLOAT m_fShrinkRayStart;      // 0x11C: the shrink ray's first time (AShrinkRayEffect)
    TFLOAT m_fShrinkRaySearchTime;      // 0x120: the shrink ray's time between two searches
    TFLOAT m_fCalamitousShieldTime;     // 0x124
    TFLOAT m_fCalamitousTimeLimit;     // 0x128
    TFLOAT m_fCalamitousMoveBackDelay;     // 0x12C: ACalamitous's delay before it moves back
};

struct ABossData {
    static ABossData *ms_pSingleton;

    TINT *m_piHealth;            // 0x00: AVlad's constructor reads its health from here
    // AFleabotBossBehaviour's slot 29 reads this object's float at +0x8;
    // AJellyFishHarvesterBehaviour's slots 67, 68 and 29 read floats from
    // the objects behind m_pUnk4 and m_pUnk8; AVladBehaviour's slot 29
    // returns m_pUnk4's float at +0x0.
    ABossSightTuning *m_pSightRanges; // 0x04
    // AFleabotBossBehaviour's slot 14 reads this object's float at +0xC.
    ABossAttackTuning *m_pAttackRanges; // 0x08
    ABossTuning *m_pTuning; // 0x0C
    ABossEffectTuning *m_pEffects; // 0x10: the aiming values read by the pulse grenade
};

// The file they come from and its name (game/ABossData.cpp).
extern TTRB *g_pBossDataTRB;
extern const TCHAR *g_szEnemyBossDataFile;

#endif

#ifndef GAME_ABOSSDATA_H
#define GAME_ABOSSDATA_H

#include "toshi/Defines.h"

// What the schedules read through the sdata pointer at 0x80195B1C: a
// pointer at +0xC to an object whose float at +0x128 is the time limit for
// ACalamitousSchedule's 0xAF interrupt (APlanktonSchedule's slot 19 reads
// the float at +0xF8). AProjectileCrockerSeekerMissile's slot 3 reads the
// float at +0xE4.
struct TUnk80195B1CObject {
    TFLOAT m_fUnk00;       // 0x00: AWalkerShockwave subtracts this from its radius
    TFLOAT m_fUnk04;       // 0x04: AWalkerBehaviour's slots 25/29 read this
    // AActor's c_r_hand breakpoint scales its direction by this float.
    TFLOAT m_fUnk8;        // 0x08
    // AFleabotBossBehaviour's slot 14 scales its search radius with this.
    TFLOAT m_fUnkC;        // 0x0C: also AJellyFishHarvesterBehaviour's slot 29
    TFLOAT m_afFistScaleSpeeds[2];   // 0x10: Vlad's fist models' scale speeds (AVladFistAttack); AJellyFishHarvesterBehaviour's slots 67/68 read 0x14
    TFLOAT m_fFistGlowLow;       // 0x18: AWalkerSchedule's slot 15 copies this; the fist glow's low scale
    TFLOAT m_fFistGlowHigh;       // 0x1C: AWalkerSchedule's slot 15 copies this; the fist glow's high scale
    TFLOAT m_fFistPulseTime;       // 0x20: the fist glow's pulse time
    TFLOAT m_fFirstMissileDelay;       // 0x24: the first missile's delay
    TFLOAT m_fMissileDelays;       // 0x28: the shortest and longest delays between missiles
    TFLOAT m_fUnk2C;       // 0x2C
    TFLOAT m_fWaterCannonRadius;       // 0x30: AProjectileWaterCannon's search radius
    TFLOAT m_fUnk34;       // 0x34
    TFLOAT m_fUnk38;       // 0x38: read by the Vlad fast-attack missile
    TFLOAT m_fUnk3C;       // 0x3C
    TFLOAT m_fFistMissileSpeed;       // 0x40: the fist missiles' speed
    TFLOAT m_fUnk44;       // 0x44
    TFLOAT m_fUnk48;       // 0x48
    TFLOAT m_fUnk4C;       // 0x4C
    TFLOAT m_fUnk50;       // 0x50
    TFLOAT m_fFleabotShockwaveSpeed;       // 0x54: the fleabot boss's shockwave speed (mode 0)
    TFLOAT m_fUnk58;       // 0x58
    TFLOAT m_fUnk5C;       // 0x5C
    TFLOAT m_fUnk60;       // 0x60
    TFLOAT m_fUnk64;       // 0x64: the pulse grenade reads these three
    TFLOAT m_fUnk68;       // 0x68
    TFLOAT m_fUnk6C;       // 0x6C
    TFLOAT m_fVacuumScaleSpeeds;      // 0x70: APopperVacuum's two scale speeds
    TFLOAT m_fUnk74;      // 0x74
    TFLOAT m_fBeamLength;      // 0x78: APlankton's beam length
    // AFleabotBossBehaviour's slot-4 case compares the slot-27 result with
    // this word.
    TINT m_iUnk7C;        // 0x7C
    TUINT8 m_aUnk80[0x54]; // 0x80..0xD3
    TFLOAT m_fCrockerStageTime;       // 0xD4: read by ACrockerBehaviour's GetStageTime
    TFLOAT m_fUnkD8;       // 0xD8
    TFLOAT m_fUnkDC;       // 0xDC
    TUINT8 m_aUnkE0[0x4];  // 0xE0..0xE3
    TFLOAT m_fUnkE4;       // 0xE4
    TFLOAT m_fUnkE8;       // 0xE8
    TFLOAT m_fUnkEC;       // 0xEC
    TFLOAT m_fUnkF0;       // 0xF0
    TFLOAT m_fUnkF4;       // 0xF4
    TFLOAT m_fUnkF8;       // 0xF8
    TUINT8 m_aUnkFC[0x28]; // 0xFC..0x123
    TFLOAT m_fGeneratorFadeOut;      // 0x124: APropShieldGenerator's fade-out limit
    TFLOAT m_fCalamitousTimeLimit;      // 0x128: ACalamitousSchedule's time limit
};

// The object at +0xC of ABossData. This is distinct from the object at
// +0x4/+0x8/+0x10: fn_7F0F5E48 loads its first word with `lwz` and compares
// it with a pointer, so that word is an integer here. The rest of the fields
// are the ones the other units read through this pointer, at their offsets.
struct AWalkerData {
    TINT m_iUnk00;        // 0x00
    TINT m_iUnk04;        // 0x04: read with lwz by AWalker
    TFLOAT m_fUnk8;       // 0x08
    TFLOAT m_fUnkC;       // 0x0C
    TFLOAT m_fState3TimeLow;      // 0x10: AWalker's state 3 time range (low)
    TFLOAT m_fState3TimeHigh;      // 0x14: (high)
    TFLOAT m_fUnk18;      // 0x18
    TFLOAT m_fUnk1C;      // 0x1C
    TFLOAT m_fWaterCannonLimits;      // 0x20: AJellyFishHarvester's water-cannon limits
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fWaterCannonRadius;      // 0x30: AProjectileWaterCannon's search radius
    TFLOAT m_fSuckAcceleration;      // 0x34: AJellyFishHarvester's suck acceleration
    TFLOAT m_fUnk38;      // 0x38
    TFLOAT m_fGrabLimit;      // 0x3C: AJellyFishHarvester's grab limit
    TFLOAT m_fUnk40;      // 0x40
    TFLOAT m_fUnk44;      // 0x44
    TFLOAT m_fUnk48;      // 0x48
    TFLOAT m_fUnk4C;      // 0x4C
    TFLOAT m_fUnk50;      // 0x50
    TFLOAT m_fFleabotParticleColour;      // 0x54: the fleabot boss's particle colour
    TFLOAT m_fUnk58;      // 0x58
    TFLOAT m_fUnk5C;      // 0x5C
    TFLOAT m_fUnk60;      // 0x60
    TFLOAT m_fUnk64;      // 0x64
    TFLOAT m_fUnk68;      // 0x68
    TFLOAT m_fUnk6C;      // 0x6C
    TFLOAT m_fUnk70;      // 0x70
    TFLOAT m_fUnk74;      // 0x74
    union {
        TFLOAT m_fUnk78;  // 0x78: APlankton's beam length
        TINT m_iUnk78;    // 0x78: the fleabot boss's hit count before its phase change
    };
    TINT m_iUnk7C;        // 0x7C
    TFLOAT m_fUnk80;      // 0x80
    TFLOAT m_fUnk84;      // 0x84
    TFLOAT m_fUnk88;      // 0x88
    TFLOAT m_fUnk8C;      // 0x8C
    TFLOAT m_fUnk90;      // 0x90
    TFLOAT m_fUnk94;      // 0x94
    TFLOAT m_fUnk98;      // 0x98
    TFLOAT m_fUnk9C;      // 0x9C
    TFLOAT m_fUnkA0;      // 0xA0
    TFLOAT m_fDelayAfterFist;      // 0xA4: the delay after Vlad's fist attack
    TFLOAT m_fVladBarSpeed;      // 0xA8: AVlad's health-bar interpolation
    TFLOAT m_fUnkAC;      // 0xAC
    TFLOAT m_fUnkB0;      // 0xB0
    TFLOAT m_fUnkB4;      // 0xB4
    TFLOAT m_fUnkB8;      // 0xB8
    TFLOAT m_fUnkBC;      // 0xBC
    TFLOAT m_fUnkC0;      // 0xC0
    TFLOAT m_fUnkC4;      // 0xC4
    TFLOAT m_fUnkC8;      // 0xC8
    TINT m_iVladStunDamage;        // 0xCC: the damage that stuns Vlad (AVlad::m_iUnk42C)
    TFLOAT m_fVladStunRecovery;      // 0xD0: how often Vlad's stun damage (AVlad::m_iUnk42C) goes down by one
    TFLOAT m_fUnkD4;      // 0xD4
    TFLOAT m_fUnkD8;      // 0xD8
    TFLOAT m_fUnkDC;      // 0xDC
    TFLOAT m_fPossessionTime;      // 0xE0: how long Danny can possess a character (APlayerEntity)
    TFLOAT m_fUnkE4;      // 0xE4
    TFLOAT m_fUnkE8;       // 0xE8
    TFLOAT m_fUnkEC;       // 0xEC
    TFLOAT m_fUnkF0;       // 0xF0
    TFLOAT m_fUnkF4;       // 0xF4
    TFLOAT m_fUnkF8;      // 0xF8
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
    TFLOAT m_fUnk124;     // 0x124
    TFLOAT m_fUnk128;     // 0x128
    TFLOAT m_fCalamitousMoveBackDelay;     // 0x12C: ACalamitous's delay before it moves back
};

struct ABossData {
    static ABossData *ms_pUnk80195B1C __asm__("lbl_80195B1C");

    TINT *m_piHealth;            // 0x00: AVlad's constructor reads its health from here
    // AFleabotBossBehaviour's slot 29 reads this object's float at +0x8;
    // AJellyFishHarvesterBehaviour's slots 67, 68 and 29 read floats from
    // the objects behind m_pUnk4 and m_pUnk8; AVladBehaviour's slot 29
    // returns m_pUnk4's float at +0x0.
    TUnk80195B1CObject *m_pUnk4; // 0x04
    // AFleabotBossBehaviour's slot 14 reads this object's float at +0xC.
    TUnk80195B1CObject *m_pUnk8; // 0x08
    AWalkerData *m_pUnkC; // 0x0C
    TUnk80195B1CObject *m_pUnk10; // 0x10: the aiming values read by the pulse grenade
};

extern ABossData *g_pUnk80195B1C __asm__("lbl_80195B1C");

#endif

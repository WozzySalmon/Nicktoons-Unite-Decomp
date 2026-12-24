#ifndef GAME_AGAMEPLAYDATA_H
#define GAME_AGAMEPLAYDATA_H

#include "toshi/Defines.h"
#include "game/TUnk8019599CObject4C.h"

// The object at AGameplayData::m_pUnk34. Only the members other units read
// so far.
class APlayerData {
public:
    TFLOAT m_fUnk00;       // 0x0: AJimmyBehaviour's slot 25 reads these three
    union {                // 0x4: APopperVacuum passes it as a particle count
        TFLOAT m_fUnk04;
        TINT m_iUnk04;
    };
    union {                // 0x8
        TFLOAT m_fUnk08;
        TINT m_iUnk08;
    };
    TFLOAT m_fEscortDistance;       // 0xC: the escort distance threshold
    TFLOAT m_fUnk10;       // 0x10
    TFLOAT m_fUnk14;       // 0x14
    TFLOAT m_fUnk18;       // 0x18
    TFLOAT m_fUnk1C;       // 0x1C: ADannyBehaviour's slot 25 reads these three
    union {                // 0x20: APlayerEntity's fn_7F0A01F4 reads the m_pUnk0C one
        TFLOAT m_fUnk20;   // as the integer step it moves from 0x2F4 to 0x2E4
        TINT m_iUnk20;
    };
    TFLOAT m_fUnk24;       // 0x24
    TFLOAT m_fUnk28;       // 0x28: ABobBehaviour's slot 25 reads these four
    TFLOAT m_fUnk2C;       // 0x2C
    TFLOAT m_fUnk30;       // 0x30
    TFLOAT m_fUnk34;       // 0x34
    TFLOAT m_fUnk38;       // 0x38: scales AProjectileAirBlast's cone direction
    TFLOAT m_fUnk3C;       // 0x3C: divides the air-blast grenade's scale step
    TFLOAT m_fUnk40;       // 0x40: its acceleration
    TFLOAT m_fGearTraction;       // 0x44: AWeaponQuarterBackGear passes it to motor slot 20
    TFLOAT m_fGearAttackTime;       // 0x48: AWeaponQuarterBackGear's attack duration
    TFLOAT m_fUnk4C;       // 0x4C: its life after a hit
    TFLOAT m_fUnk50;       // 0x50: its initial effect scale
    TFLOAT m_afVortexSpins[2];   // 0x54: the vortex models' rotation speeds
    TFLOAT m_fUnk5C;       // 0x5C: bounds the vortex's first keyframed value
    TFLOAT m_fUnk60;       // 0x60
    union {                // 0x64: subtracted from the vortex effect's y;
        TFLOAT m_fLives;   // ALivesManager reads it as an int (the lives)
        TINT m_iUnk64;
    };
    TFLOAT m_fUnk68;       // 0x68
    TFLOAT m_fStarSpeed;       // 0x6C: AWeaponStarFlinger's projectile speed
    TFLOAT m_fStarSpin;       // 0x70: its second projectile's spin
    TFLOAT m_fUnk74;       // 0x74: AProjectilePocketPoofer divides its time step by this
    TFLOAT m_fUnk78;       // 0x78: the freeze ray's wide-beam speed
    TFLOAT m_fUnk7C;       // 0x7C: the freeze ray's narrow-beam speed
    TFLOAT m_fUnk80;       // 0x80: the freeze ray's wide-beam rotation
    TFLOAT m_fUnk84;       // 0x84: the freeze ray's time-step scale
    TFLOAT m_fUnk88;       // 0x88: the snowflake model's velocity
    TFLOAT m_fUnk8C;       // 0x8C: the glow model's velocity
    TFLOAT m_fUnk90;       // 0x90
    TFLOAT m_fUnk94;       // 0x94: AJellyFishSchedule's slot 17 reads it
    TFLOAT m_fDoodleTurnAngle;       // 0x98: AProjectileDoodleBob's maximum turn angle
    TFLOAT m_fUnk9C;       // 0x9C: AGiantClamBehaviour's bearing limit
    TFLOAT m_fUnkA0;       // 0xA0: AGiantClamBehaviour's search cone
    TFLOAT m_fUnkA4;       // 0xA4
    TFLOAT m_fUnkA8;       // 0xA8: compared with a player's squared XZ distance
    TFLOAT m_fUnkAC;       // 0xAC: the freeze ray's model spin
    TFLOAT m_fUnkB0;       // 0xB0: the freeze ray's height gain
    union {                // 0xB4: the number of shards it fires; APlayerEntity's
        TINT m_iUnkB4;     // slot 11 reads a float here
        TFLOAT m_fUnkB4;
    };
    TFLOAT m_fUnkB8;       // 0xB8: the offset added to the impact height
    TFLOAT m_fUnkBC;       // 0xBC: the shards' spread
    TFLOAT m_fUnkC0;       // 0xC0: the search radius
    TFLOAT m_fUnkC4;       // 0xC4: the crystal effect's time
    TFLOAT m_fUnkC8;       // 0xC8: the lower model bound
    TFLOAT m_fUnkCC;       // 0xCC: the second lower bound
    TFLOAT m_fUnkD0;       // 0xD0: the first upper bound
    TFLOAT m_fUnkD4;       // 0xD4: the second upper bound
    TFLOAT m_fCleftHitDistance;       // 0xD8: AProjectileCleft's enemy collision distance
    TUINT8 m_aUnkDC[4];    // 0xDC
    TFLOAT m_fUnkE0;       // 0xE0: the bounds of its random projectile lifetime
    TFLOAT m_fUnkE4;       // 0xE4
    TFLOAT m_fCleftShotSpeed;       // 0xE8: AWeaponCleftBoyWonder's shot speed
    TFLOAT m_fUnkEC;       // 0xEC: ACrystalFire reads these two bounds
    TFLOAT m_fUnkF0;       // 0xF0
    TFLOAT m_fCleftShotHeight;       // 0xF4: AWeaponCleftBoyWonder's shot height
    TFLOAT m_fCleftGroundDistance;       // 0xF8: its ground search distance
    TFLOAT m_fUnkFC;       // 0xFC: the shot's height above the ground
    TFLOAT m_fUnk100;      // 0x100
    TFLOAT m_fUnk104;      // 0x104
    TFLOAT m_fUnk108;      // 0x108
    TFLOAT m_fUnk10C;      // 0x10C
    TFLOAT m_fUnk110;      // 0x110
    TFLOAT m_fUnk114;      // 0x114
    TFLOAT m_fUnk118;      // 0x118
    TFLOAT m_fUnk11C;      // 0x11C
    TFLOAT m_fUnk120;      // 0x120
    TFLOAT m_fUnk124;      // 0x124
    TFLOAT m_fUnk128;      // 0x128
    TFLOAT m_fUnk12C;      // 0x12C
    TFLOAT m_fUnk130;      // 0x130
    TFLOAT m_fUnk134;      // 0x134
    union { TUINT8 m_aUnk138[4]; TFLOAT m_fUnk138; }; // 0x138..0x13B
    TFLOAT m_fUnk13C;      // 0x13C
    TUINT8 m_aUnk140[0x154 - 0x140]; // 0x140..0x153
    TFLOAT m_fGhostFistSpeed;      // 0x154: the ghost fist's speed when flag 4 is set
    TUINT8 m_aUnk158[0x15C - 0x158]; // 0x158..0x15B
    TFLOAT m_afWailDelays[2];  // 0x15C: AWeaponGhostWail's starting values (negated)
    TFLOAT m_afWailIntervals[2];  // 0x164: AWeaponGhostWail's firing intervals
    TUINT8 m_aUnk16C[0x170 - 0x16C]; // 0x16C..0x16F
    TFLOAT m_fJimmyEffectHeight;      // 0x170: AJimmy's slot 158 (fn_7F0997C4) returns it
    TFLOAT m_fTimmyEffectHeight;      // 0x174: ATimmy's slot 158 reads it
    TFLOAT m_fDannyEffectHeight;      // 0x178: Danny's slot 158
    TFLOAT m_fBobEffectHeight;      // 0x17C: ABob's slot 158 reads it through the singleton
    TFLOAT m_fUnk180;      // 0x180: phase-soldier charge timing (read by APhaseSoldierSummon)
    TFLOAT m_fUnk184;      // 0x184
    TFLOAT m_fUnk188;      // 0x188
    TFLOAT m_fUnk18C;      // 0x18C: divides the ribbon effect's lifetime
};

// The object at AGameplayData::m_pUnk00. Only the members other units read
// so far.
class TUnk8019599CEntry {
public:
    union {                // 0x0: APickup2 scales its acceleration by this;
        TFLOAT m_fJimmyHealth;   // AJimmy's constructor copies it as an int
        TINT m_iUnk00;
    };
    union {                // 0x4: its square is the players' search radius;
        TFLOAT m_fDannyHealth;   // ADanny's constructor copies it as an int
        TINT m_iUnk04;
    };
    union {                // 0x8: APickupSolid's fn_7F147E90 copies it;
        TFLOAT m_fTimmyHealth;   // ATimmy's constructor copies it as an int
        TINT m_iUnk08;
    };
    TINT m_iUnk0C;         // 0xC: same function copies it to 0x198
    union {                // 0x10: ADoomsdayTrooperUW starts its two counters at it;
        TINT m_iUnk10;     // ATimmy's combo window reads it as a float
        TFLOAT m_fUnk10;
    };
    union {                // 0x14: AJackFenton's constructor reads it;
        void *m_pUnk14;    // AWeaponCleftBoyWonder's shot range (upgraded)
        TFLOAT m_fUnk14;
    };
    union {                // 0x18: ASandy copies it to its 0x17C/0x180;
        TINT m_iUnk18;     // AWeaponCleftBoyWonder's shot range
        TFLOAT m_fUnk18;
    };
    TFLOAT m_fUnk1C;       // 0x1C: AWeaponDoodleBob reads these three
    TFLOAT m_fUnk20;       // 0x20
    TFLOAT m_fUnk24;       // 0x24
    TFLOAT m_fDoodleBounceTime;       // 0x28: AProjectileDoodleBob's bounce timer
    TFLOAT m_fDoodleGravity;       // 0x2C: its falling acceleration
    TFLOAT m_fDoodleImpulse;       // 0x30: its forward impulse
    TFLOAT m_fDoodleSpread;       // 0x34: its random spread
    TFLOAT m_fDoodleSwitchAngle;       // 0x38: its maximum switch angle
    TFLOAT m_fDoodleSwitchRadius;       // 0x3C: its switch search radius
    TFLOAT m_fDoodleBounceImpulse;       // 0x40: its bounce impulse
    TFLOAT m_fUnk44;       // 0x44: the scale APropEndLevel uses when the flag is set
    TUINT8 m_aUnk48[0x4];  // 0x48..0x4B
    TFLOAT m_fBombPickupTime;       // 0x4C: the bomb's pickup timer
    TFLOAT m_fBubbleSpeed;       // 0x50: AWeaponBubbleWand's bubble speed
    TFLOAT m_fUnk54;       // 0x54: AWeaponBubbleWand reads it
    TFLOAT m_fBombSearchRadius;       // 0x58: the bomb's search radius
    TFLOAT m_fBombThrownRadius;       // 0x5C: its radius when thrown
    TFLOAT m_fUnk60;       // 0x60: the plankton search radius
    TFLOAT m_fRemedyDelay;       // 0x64: ATimmy's remedy-box delay
    TUINT8 m_aUnk68[0x4];  // 0x68..0x6B
    TINT m_iUnk6C;         // 0x6C: AWeaponRemedy reads these three
    TINT m_iUnk70;         // 0x70
    TINT m_iUnk74;         // 0x74
    TFLOAT m_fGloveEffectSpeed;       // 0x78: AWeaponFoamGloves' glove effect speed
    TFLOAT m_fUnk7C;       // 0x7C
    TFLOAT m_fUnk80;       // 0x80: AEnemy's slot-33 scale times (attack kind 4)
    TFLOAT m_fUnk84;       // 0x84: (attack kind 5)
    TFLOAT m_fShrinkScale;       // 0x88: the scale AEnemy shrinks to
    TFLOAT m_fShrinkGunCharge;       // 0x8C: AJimmy's shrink-gun charge time
    TFLOAT m_fUnk90;       // 0x90: AWeaponShrinkGun's aiming code reads it
    TUINT8 m_aUnk94[4];    // 0x94..0x97
    TFLOAT m_fUnk98;       // 0x98: AJimmyBehaviour's slot 25 reads it
    TFLOAT m_fUnk9C;       // 0x9C: with 0x98, the enemy search radius of APlayerEntity (kind 7)
    TFLOAT m_fUnkA0;       // 0xA0: AWeaponShrinkGun's aiming code reads it
};

// The object at AGameplayData::m_pUnk38: a count and the range of a random
// float, read by APlayerEntity's slots 179 and 180.
class TUnk8019599CObject38 {
public:
    TINT m_iUnk00;   // 0x0
    TFLOAT m_fUnk04; // 0x4: the lowest value
    TFLOAT m_fUnk08; // 0x8: the highest value
};

// Placeholder for the object whose pointer is at lbl_8019599C (the TRB
// symbol lbl_80053078 is resolved into it at start-up; its own unit is
// still the original's code). Only the members other units read so far.
class AGameplayData {
public:
    TUnk8019599CEntry *m_pUnk00; // 0x0
    // 0x4: a table of ints: GetAttackDamage reads a hit's damage from it, and
    // AEnemy scales the damage by its first word (a percentage).
    TINT *m_piAttackDamage;
    TUnk8019599CEntry *m_pWeapons; // 0x8: AJimmyBehaviour's slot 25 reads it
    APlayerData *m_pUnk0C; // 0xC: ABob copies the pointer into its 0x17C
    TUINT8 m_aUnk10[0x4];        // 0x10..0x13
    APlayerData *m_pUnk14; // 0x14: APlankton's slot 180 divides its 0x0 by m_pUnk18's
    APlayerData *m_pUnk18; // 0x18
    TINT *m_piUnk1C;           // 0x1C: a table of ints (AWeaponPhaseShift's
                               // GetEnergyCost indexes it by group)
    APlayerData *m_pUnk20; // 0x20: AJellyFishSchedule's slot 17 reads its 0x94
    union {                // 0x24..0x27: APropWater reads its tuning block here
        TUINT8 m_aUnk24[0x4];
        APlayerData *m_pUnk24;
    };
    APlayerData *m_pUnk28; // 0x28: the per-player tuning floats (APlayerEntity slots 124/125)
    TUnk8019599CEntry *m_pUnk2C; // 0x2C
    APlayerData *m_pUnk30; // 0x30: AWeaponQuarterBackGear reads its float at 4
    APlayerData *m_pUnk34; // 0x34
    TUnk8019599CObject38 *m_pUnk38; // 0x38
    APlayerData *m_pStunTimes; // 0x3C: AZombieBase's stun times (0x4..0x30)
    APlayerData *m_pUnk40; // 0x40: AGiantClamBehaviour's slot 29 reads its 0x4
    APlayerData *m_pUnk44; // 0x44: AGiantClamBehaviour's slot 14 reads its 0x4
    APlayerData *m_pUnk48; // 0x48
    TUnk8019599CObject4C *m_pUnk4C;     // 0x4C: its eight floats at 0..0x1C are set by another unit

    APlayerData *GetUnk0C() const;

    static AGameplayData *ms_pSingleton __asm__("lbl_8019599C");
};

inline APlayerData *AGameplayData::GetUnk0C() const
{
    return m_pUnk0C;
}

#endif

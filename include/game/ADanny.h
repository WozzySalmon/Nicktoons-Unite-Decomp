#ifndef GAME_ADANNY_H
#define GAME_ADANNY_H

#include "game/APlayerEntity.h"
#include "game/AEntityHash.h"
#include "game/AEnemy.h"
#include "game/AFriendEntity.h"
#include "game/AZombieBase.h"
#include "toshi/TPString8Static.h"

#include "game/AWeaponGhostFist.h"
#include "game/AWeaponPhaseShift.h"
#include "game/AShieldDanny.h"
#include "game/AWeaponGhostWail.h"
#include "game/TUnk7F1E5D34.h"
#include "game/TUnk7F1E6BEC.h"
#include "game/TUnk80195718.h"

class AAnimationBreakpoint;

// The one-slot callback used when Danny looks for nearby enemies. Its vtable
// is lbl_80056C78; the slot is fn_7F095728, so the class and its function
// are named after that address. GCC writes the inline function out of line
// after this unit's static initialiser.
class TUnk7F095728 : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
};

inline TBOOL TUnk7F095728::Unk1(ANTWorldEntity *a_pEntity)
{
    if (a_pEntity->IsA(&AEnemy::ms_oClass)) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)a_pEntity - 0x10);
        if (pEnemy->Unk7F0C0840() && pEnemy->Unk7F080484() && !pEnemy->Unk7F084688())
            return TTRUE;
    } else if (a_pEntity->IsA(&AFriendEntity::ms_oClass)) {
        if (((AFriendEntity *)a_pEntity)->Unk7F080484())
            return TTRUE;
    } else if (a_pEntity->IsA(&AZombieBase::ms_oClass)) {
        return ((AZombieBase *)a_pEntity)->Unk7F080484();
    }
    return TFALSE;
}

// Danny's player entity (0x590 bytes, alignment 16), parent APlayerEntity.
// Its primary vtable is lbl_80056C90 and its TObject vtable lbl_800572E0;
// the overrides below are the slots that differ from APlayerEntity's
// (tools/vtdiff.py). The code is in src/game/ADanny.cpp.
class ADanny : public APlayerEntity {
    TDECLARE_CLASS();

public:
    ADanny();
    virtual ~ADanny();

    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual TINT Unk7F084624(); // slot 24
    virtual void Unk7F084810(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TFLOAT Unk7F082CE0(); // slot 36
    virtual void Unk7F084690(); // slot 46
    virtual void Unk7F084708(); // slot 55
    virtual void Unk7F084798(TINT, TINT, TINT); // slot 68
    virtual TINT Unk7F07EB70(TINT a_iUnk); // slot 93
    virtual TINT Unk7F0803D4(); // slot 94
    virtual TBOOL Unk7F0803DC(TINT a_iState); // slot 95
    virtual TFLOAT Unk7F07FA60(); // slot 110
        virtual void Unk7F079990(TFLOAT a_fDeltaTime); // slot 131: fn_7F0918A8
    virtual void Unk7F07C2F0(TINT a_iUnk = 0); // slot 133: fn_7F094388
    virtual void *Unk7F079730(); // slot 134: fn_7F090E64
    virtual void Unk7F0797A4(); // slot 136: fn_7F090ED8
    virtual void Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138: fn_7F0918C8
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140: fn_7F091EFC
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141: fn_7F093218
    virtual void Unk7F09FC4C(TINT a_iUnk = 0); // slot 145: fn_7F095090
    virtual void Unk7F09B9C8(TINT a_iUnk); // slot 148: fn_7F093828
    virtual void Unk7F09C968(TINT); // slot 149: fn_7F0939C0
    virtual TINT Unk7F09D14C(TINT a_iOn, TINT a_iRetry); // slot 150: fn_7F093988
    virtual void Unk7F0A2D5C(); // slot 151: fn_7F09395C
    virtual TBOOL Unk7F0A3BDC(); // slot 155: fn_7F0944A0
    virtual void Unk7F0A3CFC(); // slot 156: fn_7F094514
    virtual void Unk7F0A3D8C(TINT a_iUnk); // slot 157: fn_7F094590
    virtual TFLOAT Unk158(); // slot 158: fn_7F094698
    virtual void Unk7F0A7654(); // slot 159: fn_7F0946A8
    virtual void Unk7F0A76E4(TINT); // slot 162: fn_7F092BA4
    virtual TBOOL Unk7F09C768(TINT); // slot 163: fn_7F092B48
    virtual void Unk7F0A76E8(); // slot 167: fn_7F0928AC
    virtual void Unk7F0A76F8(); // slot 171: fn_7F093588
    virtual TBOOL Unk7F09C7FC(); // slot 175: fn_7F095700 (inline: after the static initialiser)
    virtual void Unk7F0A3240(); // slot 176: fn_7F093724
    virtual void Unk7F0A7704(); // slot 188: fn_7F095100
    virtual TBOOL Unk7F0A7708(); // slot 192: fn_7F0947DC
    virtual void Unk7F0A7710(TINT); // slot 193: fn_7F09485C
    virtual const TCHAR *Unk195(); // slot 195: fn_7F095020
    virtual TINT Unk7F0A771C(); // slot 196: fn_7F09502C
    virtual TINT Unk7F0A7724(TINT); // slot 197: fn_7F095034
    virtual TINT Unk7F0A772C(); // slot 198: fn_7F095720 (inline: after the static initialiser)
    virtual TFLOAT Unk7F093D6C(); // slot 199
    virtual TFLOAT Unk7F093D98(); // slot 200

    TINT m_iUnk540;
    TINT m_iUnk544;   // the right-hand locator bone
    TINT m_iUnk548;   // the left-hand locator bone
    TINT m_iUnk54C;   // the right-hand locator bone (overlay)
    TINT m_iUnk550;   // the head bone
    AWeaponGhostFist *m_pUnk554;
    AWeaponPhaseShift *m_pUnk558;
    AWeaponGhostWail *m_pUnk55C;
    TINT m_iUnk560;
    TINT m_iUnk564;
    TINT m_iUnk568;
    TINT m_iUnk56C;
    TINT m_iUnk570;
    TFLOAT m_fUnk574;
    ANTWorldEntity *m_pUnk578; // 0x578: the enemy Danny goes for (Unk7F0A7710)
    TFLOAT m_fUnk57C;
    TINT m_iUnk580;
    TUnk7F1E6BEC *m_pUnk584;
    TINT m_iUnk588;
    TINT m_iUnk58C; // 0x58C: the object is 0x590 bytes (CreateTObject)

    // Helper functions of this unit (their names are their addresses).
    void Unk7F0927B8();
    TINT Unk7F093B6C();
    void Unk7F093BDC();
    TINT Unk7F09443C(TINT a_iUnk);
    TINT Unk7F0946CC();
    TINT Unk7F094FC0(void *a_pUnk);
};

inline TBOOL ADanny::Unk7F09C7FC() { return APlayerEntity::Unk7F09C7FC(); }
inline TINT ADanny::Unk7F0A772C() { return m_iUnk588; }

#endif

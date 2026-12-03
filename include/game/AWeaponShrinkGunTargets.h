#ifndef GAME_AWEAPONSHRINKGUNTARGETS_H
#define GAME_AWEAPONSHRINKGUNTARGETS_H

#include "toshi/Defines.h"
#include "toshi/TClass.h"
#include "toshi/TVector4.h"
#include "game/ANTCharEntity.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk8019599C.h"
#include "game/AEntityHash.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AEnemyBoss.h"
#include "game/AModelInstance.h"
#include "game/AJellyFishHarvesterBottom.h"
#include "game/TUnk7F1E5474.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TRef.h"


// The objects the gun aims at are ANTWorldEntity's: its first vptr is at
// +0x14 (slot 28 gives the aiming radius, slot 33 the target notification,
// slot 41 the boolean test) and TObject's vptr is at +0x18 for GetClass.

// No header for this global yet; address-named placeholder.
class TUnk80195D50 {
public:
    // The pool is 0xA20 bytes with its vtable pointer last (the enemy pool
    // of game/Unk7F0C3DA8.cpp makes and deletes it).
    TUnk80195D50() __asm__("fn_7F1E0AA8");
    virtual ~TUnk80195D50();
    // Called once per frame (fn_7F1E0D34).
    void Unk7F1E0D34() __asm__("fn_7F1E0D34");
    // fn_7F1E0B30 reads only r4-r7 and f1-f4; r8/r9 at its call sites are
    // leftovers (a constant address and a zero), not arguments.
    void Unk7F1E0B30(ANTCharEntity *a_pEntity, TINT a_iUnk, TVector4 *a_pPos, TINT a_iUnk2,
        TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F1E0B30");

    TUINT8 m_aUnk00[0xA1C]; // 0x0..0xA1B
};

// Static data of the aiming code.
extern TUnk80195D50 *lbl_80195D50 __asm__("lbl_80195D50");
extern TFLOAT lbl_801984EC __asm__("lbl_801984EC");
extern TUINT8 lbl_8019711C __asm__("lbl_8019711C");

class AJellyFishHarvesterBehaviour;
class AJellyFishHarvesterSchedule;
class APropWaterCrater;
class AAnimationBreakpoint;
class TMatrix44;

class AJellyFishHarvester : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    AJellyFishHarvester();
    virtual ~AJellyFishHarvester(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TINT Unk7F084664(); // slot 40
    virtual TINT Unk7F08466C(); // slot 41
    virtual TINT Unk7F084674(); // slot 42
    virtual void Unk7F084690(); // slot 46
    virtual TINT Unk7F08470C(); // slot 56
    virtual TFLOAT Unk7F07FAA4(); // slot 86
    virtual TFLOAT Unk7F07FAB0(); // slot 87
    virtual void Unk7F07DD00(TINT a_iUnk, const TVector4 *a_pUnk); // slot 98
    virtual void Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut); // slot 126
    virtual void Unk7F07A364(TFLOAT a_fDeltaTime); // slot 132
    virtual void Unk7F07C2F0(TINT a_iUnk = 0); // slot 133
    virtual void *Unk7F079730(); // slot 134
    virtual void Unk7F0797A4(); // slot 136
    virtual void Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 140
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT Unk145(); // slot 145
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual TBOOL Unk7F0C0800(); // slot 148
    virtual void Unk7F0BE1E4(TINT a_iUnk, void *a_pUnk2, void *a_pUnk3); // slot 150
    virtual TINT Unk7F0C0840(); // slot 158
    virtual TFLOAT Unk7F0C3D00(); // slot 179

    // Non-virtual helpers; they keep their addresses' names.
    void Unk7F0E33C0(TINT a_iUnk);
    void Unk7F0E486C(TFLOAT a_fDeltaTime);
    TBOOL Unk7F0E4A24();
    void Unk7F0E5554(TINT a_iUnk);
    void Unk7F0E5774();
    void Unk7F0E5A24(ANTWorldEntity *a_pEntity);
    TBOOL Unk7F0E5EA0(ANTWorldEntity *a_pEntity);
    void Unk7F0E4AA8();
    void Unk7F0E5F94();
    void Unk7F0E5FD8();
    void Unk7F0E652C(TINT a_iUnk);
    static void Unk7F0E5F74(void *a_pArg);
    static ANTWorldEntity *Unk7F0E748C(T2DynamicVector<ANTWorldEntity *> *a_pVec);
    static void Unk7F0E74A4(T2DynamicVector<ANTWorldEntity *> *a_pVec);

    TINT m_iUnk410;             // 0x410: the harvester's state
    TINT m_iUnk414;             // 0x414: the base's nozzle bone
    TINT m_iUnk418;             // 0x418: the base's bubble bone
    TUINT8 m_aUnk41C[4];        // 0x41C..0x41F
    TINT m_iUnk420;             // 0x420: the barrel's bone
    TINT m_iUnk424;             // 0x424: the nozzle bone
    TUINT8 m_aUnk428[4];        // 0x428..0x42B
    TINT m_iUnk42C;             // 0x42C
    TFLOAT m_fUnk430;           // 0x430
    TFLOAT m_fUnk434;           // 0x434
    TFLOAT m_fUnk438;           // 0x438
    TFLOAT m_fUnk43C;           // 0x43C
    TFLOAT m_fUnk440;           // 0x440
    TFLOAT m_fUnk444;           // 0x444
    TFLOAT m_fUnk448;           // 0x448
    TUINT8 m_aUnk44C[0x14];     // 0x44C..0x45F
    TVector4 m_vec460;          // 0x460: the direction aimed at
    TVector4 m_vec470;          // 0x470: the last water-crater position
    T2DynamicVector<ANTWorldEntity *> m_vec480; // 0x480: the sucked entities
    TFLOAT m_afUnk498[4];       // 0x498..0x4A7: their timers
    APropWaterCrater *m_pCrater; // 0x4A8
    TINT m_iUnk4AC;             // 0x4AC
    TUnk7F1E5474 m_oUnk4B0;     // 0x4B0
    TRef<AModelInstance> m_pModel550; // 0x550: the cannon base
    TRef<AModelInstance> m_pModel554; // 0x554: the cannon barrel
    TRef<AModelInstance> m_pModel558; // 0x558: the bubble
    AJellyFishHarvesterBottom *m_pBottom; // 0x55C
    TINT m_iUnk560;             // 0x560: the sound id, -1 when none
    TUINT8 m_aUnk564[0xC];      // 0x564..0x56F
};

#endif

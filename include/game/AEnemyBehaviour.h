#ifndef GAME_AENEMYBEHAVIOUR_H
#define GAME_AENEMYBEHAVIOUR_H
class ANTCharEntity;

#include "game/AAIBehaviour.h"

// Placeholder for AEnemyBehaviour (0x120 bytes), the parent of the enemy
// behaviours. Its TClass parent is AAIBehaviour, and tools/vtdiff.py shows
// only the slots below differ from lbl_800977B0 (and the 20 new slots at
// 47-66), so it derives from main's shared AAIBehaviour instead of copying
// that class's slots. AEnemyBehaviour's own unit, src/game/Unk7F0C0AE4.cpp,
// is not decompiled yet. The inline destructor is needed here: a derived
// class's implicit destructor stores this class's vtable and calls
// AAIBehaviour's destructor.
class AEnemyBehaviour : public AAIBehaviour {
public:
    static TClass ms_oClass;

    TFLOAT Unk7F0C186C() __asm__("fn_7F0C186C");
    TBOOL Unk7F0C2D58(TINT a_iUnk0, TINT a_iUnk1, TFLOAT a_fUnk) __asm__("fn_7F0C2D58");

    AEnemyBehaviour() __asm__("fn_7F0C0C04");
    virtual ~AEnemyBehaviour() {}

    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F0C0C78"); // slot 9
    virtual void Unk7F1B9C00(TINT a_iUnk) __asm__("fn_7F0C1614"); // slot 11
    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F0C16A4"); // slot 12
    virtual TBOOL Unk7F1B7758() __asm__("fn_7F0C32E0"); // slot 13
    virtual TBOOL Unk7F1B7F64(TFLOAT *a_pf1, TFLOAT *a_pf2) __asm__("fn_7F0C21E8"); // slot 25
    virtual TINT Unk7F1B833C(ANTCharEntity *a_pEntity) __asm__("fn_7F0C1200"); // slot 27
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F0C206C"); // slot 33
    // fn_7F0C1308 finds the character in the owner's list with this id.
    void *Unk7F0C1308(TINT a_iId) __asm__("fn_7F0C1308");
    virtual void Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk) __asm__("fn_7F0C1A28"); // slot 35
    virtual TBOOL Unk7F1B9CA0() __asm__("fn_7F0C13EC"); // slot 39
    virtual void Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget) __asm__("fn_7F0C3618"); // slot 40
    virtual TUnk7F0AEBDCNode *Unk7F1B9C6C() __asm__("fn_7F0C0F74"); // slot 41
    virtual TINT Unk7F1B91EC(ANTCharEntity *a_pEntity) __asm__("fn_7F0C0CBC"); // slot 42
    virtual void *Unk7F1B9C5C() __asm__("fn_7F0C3600"); // slot 46
    virtual void Unk7F0C16F8() __asm__("fn_7F0C16F8"); // slot 47
    // fn_7F0C17FC compares r4 with a task id and writes through r5.
    virtual TINT Unk7F0C17FC(TINT a_iId, TINT *a_piOut) __asm__("fn_7F0C17FC"); // slot 48: fn_7F0DA5FC tests the result
    // fn_7F0C14B8 tests the target for null, then reads its translation at
    // 0x60 and calls a search on the behaviour's entity.
    virtual TBOOL Unk7F0C14B8(class ANTWorldEntity *a_pTarget, TINT a_iUnk) __asm__("fn_7F0C14B8"); // slot 49
    // fn_7F0C15AC calls slot 49 with the result of slot 21 and its argument.
    virtual void Unk7F0C15AC(TINT a_iUnk) __asm__("fn_7F0C15AC"); // slot 50
    // fn_7F0C2374 reads r4..r9 and f1: six integer/pointer arguments and a
    // float, with no eighth argument.
    virtual TBOOL Unk7F0C2374(void *a_pUnk, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3,
                              TINT a_iUnk4, TINT a_iUnk5, TFLOAT a_fUnk) __asm__("fn_7F0C2374"); // slot 51
    virtual void Unk7F0C229C() __asm__("fn_7F0C229C"); // slot 52
    // ASyndicateGruntSchedule's slot 17 reads the float this returns in f1.
    virtual TFLOAT Unk7F0C3568() __asm__("fn_7F0C3568"); // slot 53
    virtual void Unk7F0C18F8() __asm__("fn_7F0C18F8"); // slot 54
    virtual void Unk7F0C35C8() __asm__("fn_7F0C35C8"); // slot 55
    // fn_7F0C1960 reads r4 as an entity and f1 as a float, and returns TBOOL.
    virtual TBOOL Unk7F0C1960(TFLOAT a_fUnk, ANTWorldEntity *a_pEntity) __asm__("fn_7F0C1960"); // slot 56
    virtual void Unk7F0C2F40() __asm__("fn_7F0C2F40"); // slot 57
    virtual void Unk7F0C35D4() __asm__("fn_7F0C35D4"); // slot 58
    virtual TBOOL Unk7F0C35E4() __asm__("fn_7F0C35E4"); // slot 59
    // fn_7F0C227C writes two floats through r4 and r6 and returns 0; the
    // ghost pirate's override reads all four arguments.
    virtual TBOOL Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk) __asm__("fn_7F0C227C"); // slot 60
    virtual TINT Unk7F0C35EC() __asm__("fn_7F0C35EC"); // slot 61: the original returns an int
    virtual TFLOAT Unk7F0C35F4() __asm__("fn_7F0C35F4"); // slot 62
    virtual void Unk7F0C1E2C(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F0C1E2C"); // slot 63
    virtual void Unk7F0C3608() __asm__("fn_7F0C3608"); // slot 64
    virtual TINT Unk7F0C3610(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0C3610"); // slot 65
    virtual void Unk7F0C1E6C() __asm__("fn_7F0C1E6C"); // slot 66

    TUINT8 m_aUnkE0[0x120 - 0xE0]; // 0xE0
};

#endif

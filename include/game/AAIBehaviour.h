#ifndef GAME_AAIBEHAVIOUR_H
#define GAME_AAIBEHAVIOUR_H

#include "game/ANTEntityComponent.h"
#include "toshi/T2DList.h"
#include "game/TUnk7F0AEBDCNode.h"
#include "toshi/TVector4.h"

class ANTWorldEntity;
class ANTCharEntity;

// The base of the AI behaviours (0xE0 bytes), an entity component. Its unit,
// game/Unk7F1B73E4.cpp, is not decompiled yet; its constructor is
// fn_7F1B7454. Its vtable is lbl_800977B0: the first slots below are the
// ones whose function differs from ANTEntityComponent's (tools/vtdecl.py
// wrote them), then its new slots, 11-46. The types are guesses (void, no
// arguments) unless a comment gives the code that shows them: fix a slot's
// type here when your code calls it.
class AAIBehaviour : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    AAIBehaviour() __asm__("fn_7F1B7454");
    virtual ~AAIBehaviour(); // slot 3

    virtual void Unk8() __asm__("fn_7F1B944C"); // slot 8
    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F1B762C"); // slot 9

    virtual void Unk7F1B9C00(TINT a_iUnk) __asm__("fn_7F1B9C00"); // slot 11
    // The arguments are shown by ATimmyBehaviour's slot-12 override: its
    // call to the APlayerBehaviour version passes both, and fn_7F1B7740
    // tests the second one.
    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F1B7740"); // slot 12
    virtual void Unk7F1B7758() __asm__("fn_7F1B7758"); // slot 13
    virtual void Unk7F1B7760() __asm__("fn_7F1B7760"); // slot 14
    virtual void Unk7F1B9C04(ANTWorldEntity *a_pEntity) __asm__("fn_7F1B9C04"); // slot 15: stores a_pEntity in m_pUnkC8 (stw r4, 0xc8(r3))
    virtual TVector4 Unk7F1B93D4() __asm__("fn_7F1B93D4"); // slot 16: APatrick reads a vector
    virtual ANTWorldEntity *Unk7F1B9C0C() __asm__("fn_7F1B9C0C"); // slot 17: APatrick reads an entity
    virtual void Unk7F1B9434() __asm__("fn_7F1B9434"); // slot 18
    // Its own code writes a TVector4 through r3 and reads r4 and f1; the
    // ghost-rat schedule calls it with (return vector, delta) in f1.
    virtual TVector4 Unk7F1B7858(TFLOAT a_fDeltaTime) __asm__("fn_7F1B7858"); // slot 19

    virtual void Unk7F1B79E8() __asm__("fn_7F1B79E8"); // slot 20
    // fn_7F1B9338 returns the pointer at 0xC4->0x8; APlanktonSchedule's
    // fn_7F10A914 passes it to the behaviour's slot 49.
    virtual void *Unk7F1B9338() __asm__("fn_7F1B9338"); // slot 21
    // fn_7F1B9280 returns the list node it found in r3, and its override
    // fn_7F0AEBDC returns the same node (ADannyBehaviour).
    virtual T2GenericDList::Node *Unk7F1B9280() __asm__("fn_7F1B9280"); // slot 22
    virtual void Unk7F1B7DA0() __asm__("fn_7F1B7DA0"); // slot 23
    virtual void Unk7F1B97F0(TVector4 *a_pUnk) __asm__("fn_7F1B97F0"); // slot 24
    // ATimmyBehaviour's slot-25 override gives this slot's arguments and
    // return value; fn_7F1B7F64 itself stores through r4 and r5 and returns 1.
    virtual TBOOL Unk7F1B7F64(TFLOAT *a_pf1, TFLOAT *a_pf2) __asm__("fn_7F1B7F64"); // slot 25
    // fn_7F1B7F84 returns the owner's position in the vector argument.
    virtual TBOOL Unk7F1B7F84(TVector4 *a_pOut) __asm__("fn_7F1B7F84"); // slot 26
    // Slot 27: the overrides read r4 as an entity (TObject at 0x18) and
    // return a value; the base returns 0.
    virtual TINT Unk7F1B833C(ANTCharEntity *a_pEntity) __asm__("fn_7F1B833C"); // slot 27
    // AGhostPirateSchedule calls this with an id and tests the result.
    virtual TINT Unk7F1B9350(TINT a_iUnk) __asm__("fn_7F1B9350"); // slot 28
    virtual TFLOAT Unk7F1B9C14() __asm__("fn_7F1B9C14"); // slot 29
    virtual void Unk7F1B88A4() __asm__("fn_7F1B88A4"); // slot 30
    // fn_7F1B854C reads the vector in r4 and the float in f1 and returns a
    // 0/1 result (AAIPathFinder's obstruction check calls this slot).
    virtual TBOOL Unk7F1B854C(const TVector4 &a_rDirection, TFLOAT a_fRadius) __asm__("fn_7F1B854C"); // slot 31
    virtual void Unk7F1B889C() __asm__("fn_7F1B889C"); // slot 32
    // ADoodleBobBehaviour's slot 33 calls this with two arguments and tests
    // its result as a TBOOL (fn_7F0AEF94); this implementation ignores them.
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F1B9C20"); // slot 33
    // Its own code, fn_7F1B9C28, is `li r3,0; blr`; AJimmyBehaviour's
    // override returns 0 too, so this slot has a TBOOL return value.
    virtual TBOOL Unk7F1B9C28() __asm__("fn_7F1B9C28"); // slot 34
    // Slot 35: a_pSender is an object (APlayerBehaviour tests it for
    // ANTCharEntity), a_iId an event id (the overrides test it with
    // fn_7F07768C or fn_7F077700), and AEnemyBehaviour reads a vector from
    // the third argument.
    virtual void Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk) __asm__("fn_7F1B88AC"); // slot 35
    virtual void Unk7F1B8028() __asm__("fn_7F1B8028"); // slot 36
    virtual void Unk7F1B9C30() __asm__("fn_7F1B9C30"); // slot 37
    virtual void Unk7F1B8A80() __asm__("fn_7F1B8A80"); // slot 38
    virtual TBOOL Unk7F1B9CA0() __asm__("fn_7F1B9CA0"); // slot 39
    // fn_7F0C3618 stores its second argument at 0xC4; fn_7F0C0F74
    // returns that node pointer (AGiantClamBehaviour passes it on).
    virtual void Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget) __asm__("fn_7F1B9C64"); // slot 40
    virtual TUnk7F0AEBDCNode *Unk7F1B9C6C() __asm__("fn_7F1B9C6C"); // slot 41
    // fn_7F0C0CBC tests the entity in r4 and returns a value in r3.
    virtual TINT Unk7F1B91EC(ANTCharEntity *a_pEntity) __asm__("fn_7F1B91EC"); // slot 42
    virtual void Unk7F1B9C38() __asm__("fn_7F1B9C38"); // slot 43
    virtual void Unk7F1B9C44() __asm__("fn_7F1B9C44"); // slot 44
    virtual void Unk7F1B9C50() __asm__("fn_7F1B9C50"); // slot 45
    virtual void *Unk7F1B9C5C() __asm__("fn_7F1B9C5C"); // slot 46: returns 0

    TFLOAT m_fUnk18; // 0x18: set by ATimmyBehaviour's slot-12 override
    TUINT m_uiUnk1C;                 // 0x1C
    // AFleabotBossBehaviour's slot 14 tests bit 0 of this word.
    TUINT m_uiUnk20;                  // 0x20
    TUnk7F0AEBDCNodeList m_pUnk24;    // 0x24: list of the nearby characters
    TUINT8 m_aUnk2C[0x98];            // 0x2C..0xC3
    TUnk7F0AEBDCNode *m_pUnkC4;       // 0xC4
    // The next target in ASandyBehaviourEscort's escort chain.
    ANTWorldEntity *m_pUnkC8;        // 0xC8
    TFLOAT m_fUnkCC; // 0xCC: set to 4 by AJackFentonBehaviour's constructor
    TUINT8 m_aUnkD0[0x10]; // 0xD0..0xDF
};

#endif

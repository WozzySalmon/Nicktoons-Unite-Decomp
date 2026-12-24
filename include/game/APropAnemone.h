#ifndef GAME_APROPANEMONE_H
#define GAME_APROPANEMONE_H

#include "game/APropTramp.h"
#include "game/ATimmyWeapon.h"
#include "game/AAINetwork.h"
#include "game/AAINode.h"

// An anemone prop (0x1B0 bytes), as decompiled in src/game/APropAnemone.cpp.
// It plays one of two named animations according to whether a property is
// set, and keeps the animation and model references of its AAnimatableObject
// in sync with the objects it finds nearby.
class APropAnemone : public APropTramp {
    TDECLARE_CLASS();

public:
    APropAnemone();
    virtual ~APropAnemone();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34, ATriggerUtil slot 2
    virtual void Unk7F084658(); // slot 37
    virtual void Unk7F08465C(TFLOAT a_fDeltaTime); // slot 38
    virtual void Unk7F084660(); // slot 39
    virtual void Unk7F07DB8C(); // slot 84
    // Not virtual: neither of the original's tables (lbl_80085CD0, and
    // lbl_80085CB0 for ATriggerUtil) has a slot for it, and slot 85 is IsAlive.
    void Unk03();

    // Inline in the class's source: the original emits them after the
    // static initialiser, in this declaration order.
    virtual TBOOL Unk7F08469C(); // slot 48
    virtual TBOOL Unk7F084694(); // slot 47
    virtual TINT IsAlive(); // slot 85

    void SetLinksOpen(TINT a_iState);

    // (0, -1, 0, 1), added to the position to find the node below (Unk03).
    static const TFLOAT ms_afDown[4];

    // Stand-in for the empty string the linker left in this file's .rodata
    // after "bad_alloc"; the function that used it was stripped.
    const TCHAR *UnkStripped() TSTRIPPED;
    // Stand-in for a stripped function after Unk7F07DB8C whose only trace is
    // a -1.0f constant after that function's 0.0f.
    TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    TUnk7F022F6C *m_pAnimation1; // 0x1A0
    TUnk7F022F6C *m_pAnimation2; // 0x1A4
    AAINode *m_pFound;      // 0x1A8
    TINT m_iUnk1AC;              // 0x1AC
};

inline const TCHAR *APropAnemone::UnkStripped() { return ""; }

#endif

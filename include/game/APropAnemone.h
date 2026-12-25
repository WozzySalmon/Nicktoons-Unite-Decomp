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
class TPString8;
class APropAnemone : public APropTramp {
    TDECLARE_CLASS();

public:
    APropAnemone();
    virtual ~APropAnemone();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34, ATriggerUtil slot 2
    virtual void RemoveNetworkNodes(); // slot 37
    virtual void UpdateNetworkEdit(TFLOAT a_fDeltaTime); // slot 38
    virtual void AddNetworkNodes(); // slot 39
    virtual void CreateAnimations(); // slot 84
    // Not virtual: neither of the original's tables (lbl_80085CD0, and
    // lbl_80085CB0 for ATriggerUtil) has a slot for it, and slot 85 is IsAlive.
    void FindNodeBelow();

    // Inline in the class's source: the original emits them after the
    // static initialiser, in this declaration order.
    virtual TBOOL CanInteract(); // slot 48
    virtual TBOOL IsAttackableProp(); // slot 47
    virtual TINT IsAlive(); // slot 85

    void SetLinksOpen(TINT a_iState);

    // (0, -1, 0, 1), added to the position to find the node below (FindNodeBelow).
    static const TFLOAT ms_afDown[4];

    // Stand-in for the empty string the linker left in this file's .rodata
    // after "bad_alloc"; the function that used it was stripped.
    const TCHAR *UnkStripped() TSTRIPPED;
    // Stand-in for a stripped function after CreateAnimations whose only trace is
    // a -1.0f constant after that function's 0.0f.
    TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    ANamedAnimation *m_pAnimation1; // 0x1A0
    ANamedAnimation *m_pAnimation2; // 0x1A4
    AAINode *m_pFound;      // 0x1A8
    TINT m_iAlive;              // 0x1AC
};

inline const TCHAR *APropAnemone::UnkStripped() { return ""; }

#endif

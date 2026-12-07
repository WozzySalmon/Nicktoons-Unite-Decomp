#ifndef GAME_AGIANTCLAM_H
#define GAME_AGIANTCLAM_H

#include "game/AEnemy.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"

extern T2GlobalAllocator lbl_80197624;

class APlayerEntity;
class APlayerInputComponent;
class AStaticMotor;
class ANTWorldEntity;

// The giant clam enemy (0x440 bytes), parent AEnemy. It keeps a list of the
// players near it, a position to aim at and a target. Its main vtable is
// lbl_800667E8, its TObject vtable lbl_80066D88, its TUnk7F13ED24 vtable
// lbl_800667C8 and its vector's vtable lbl_80066DB0. The code is in
// src/game/AGiantClam.cpp (was game/Unk7F0DFAB0.cpp).
class AGiantClam : public AEnemy {
    TDECLARE_CLASS();

public:
    AGiantClam();
    virtual ~AGiantClam(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32 (main)
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TINT Unk7F08470C(); // slot 56
    virtual void Unk7F084790(void *a_pUnk, TINT a_iUnk); // slot 65
    virtual void Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut); // slot 126
    virtual void Unk7F07C2F0(TINT a_iUnk = 0); // slot 133
    virtual void *Unk7F079730(); // slot 134: returns the new behaviour
    virtual void *Unk7F079814(); // slot 135: makes the AStaticMotor (fn_7F0DFD04)
    virtual void Unk7F0797A4(); // slot 136
    virtual void Unk7F080534(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT Unk145(); // slot 145
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147

    // Non-virtual helpers.
    void Unk7F0E088C(ANTCharEntity *a_pTarget);
    // Stripped in the original; only its -1.0f constant is left.
    TFLOAT UnkStripped() TSTRIPPED;

    T2DynamicVector<ANTCharEntity *> m_vecPlayers; // 0x400: nearby players
    TUINT8 m_aUnk418[0x8];             // 0x418..0x41F
    TVector4 m_vUnk420;                // 0x420
    ANTCharEntity *m_pUnk430;          // 0x430: the target being handled
    TUINT8 m_aUnk434[0xC];             // 0x434..0x43F
};

#endif

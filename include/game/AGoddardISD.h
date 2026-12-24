#ifndef GAME_AGODDARDISD_H
#define GAME_AGODDARDISD_H
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "game/TUnk80195D40.h"

// Goddard as a boss enemy (0x500 bytes, 16-aligned). The schedule reaches
// its ANTCharEntity part at 0x10 and calls Unk7F0E9BCC.
class AGoddardISD : public AEnemy {
    TDECLARE_CLASS();

public:
    AGoddardISD();
    virtual ~AGoddardISD(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut); // slot 33
    virtual void Unk7F084690(); // slot 46
    virtual TINT Unk7F08470C(); // slot 56
    virtual void Unk7F08048C(); // slot 113
    virtual void Unk7F080490(TINT a_iUnk); // slot 114
    virtual TFLOAT Unk7F080494(); // slot 115
    virtual void Unk7F0804C4(); // slot 121
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual void *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT Unk145(); // slot 145
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147

    // Direct calls into other units that the original makes with arguments.

    void Unk7F0E91A4(TBOOL a_bOn);
    void Unk7F0E9270(TFLOAT a_fDeltaTime);
    void Unk7F0E966C();
    void Unk7F0E9A24(const TVector4 &a_rFrom, const TVector4 &a_rDirection, TVector4 &a_rOut);
    void Unk7F0E9BCC();
    void Unk7F0E9C18(TINT a_iUnk);
    void Unk7F0EA0B8(TINT a_iUnk);
    // Inline: the copy reads the vector from its frame slot (Unk7F0E9270).
    void SetUnk4D0(const TVector4 &a_rVec) TSTRIPPED;

    TINT m_iUnk400; // 0x400
    TINT m_iUnk404; // 0x404
    TINT m_iBone408; // 0x408
    TINT m_iBone40C; // 0x40C
    TINT m_iBone410; // 0x410
    TINT m_iBone414; // 0x414
    TINT m_iUnk418; // 0x418
    TUINT8 m_aUnk41C[0x4]; // 0x41C
    TVector4 m_vUnk420; // 0x420
    TUnk80195D40 m_oUnk430; // 0x430..0x4CF
    TVector4 m_vUnk4D0; // 0x4D0
    TUINT8 m_aUnk4E0[0x10]; // 0x4E0..0x4EF
    ANTWorldEntityAnimated *m_pModel4F0; // 0x4F0
    TINT m_iSound4F4; // 0x4F4
    TUINT8 m_aUnk4F8[0x8]; // 0x4F8..0x4FF
};

inline void AGoddardISD::SetUnk4D0(const TVector4 &a_rVec) { m_vUnk4D0 = a_rVec; }

#endif
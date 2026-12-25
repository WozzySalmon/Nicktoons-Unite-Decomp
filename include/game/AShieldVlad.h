#ifndef GAME_ASHIELDVLAD_H
#define GAME_ASHIELDVLAD_H

#include "game/AShield.h"
#include "game/AShieldGhostEffect.h"

// AShieldVlad (0x1A0 bytes), the parent of AShieldCalamitousVlad. Its unit is
// game/ABobShieldImpact.cpp and its main vtable is _vt.11AShieldVlad; the declarations
// below are the slots that differ from AShield's _vt.7AShield
// (tools/vtdiff.py). Slot 14 reads the vector in r4 in AShieldVlad::SetPosition.
class AShieldVlad : public AShield {
    TDECLARE_CLASS();

public:
    AShieldVlad(TINT a_iUnk, TFLOAT a_fUnk);
    virtual ~AShieldVlad(); // slot 1: AShieldVlad::~AShieldVlad (renamed _._11AShieldVlad)

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcVec); // slot 14
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82
    virtual void OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection); // slot 83

    AShieldGhostEffect m_aGhostEffects[3]; // 0x180, 0x188, 0x190 (8 bytes each)
    TUINT8 m_aUnk198[8];         // 0x198..0x19F

    // Stand-in for the empty string the original's .rodata keeps just after
    // "bad_alloc": the function that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;
    // Stand-in for the unreferenced -1.0f after OnShieldBroken's constants.
    static TFLOAT UnkStripped2() TSTRIPPED;
};

// The shield's pooled name and the height offset used by its slots.
extern TPString8 g_strFxVladshield __asm__("g_strFxVladshield");
extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");

inline const TCHAR *AShieldVlad::UnkStripped() { return ""; }

#endif

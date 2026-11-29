#ifndef GAME_AACTORTOKENMINIGAME_H
#define GAME_AACTORTOKENMINIGAME_H

#include "game/AWorldPropAnimated.h"
#include "toshi/TPString8.h"

// Placeholder for AActorTokenMiniGame (game/Unk7F1A1360.cpp is still the
// original's code): 0x4C0 bytes, main vtable lbl_800914F8 at 0x14, a TObject
// at 0x18 and the TUnk7F13ED24 vtable at 0x154. Its TClass parent is
// AWorldPropAnimated (the stub's &AWorldPropAnimated::ms_oClass), so it
// derives from that shared class: its 0x170 bytes already include the two
// later bases, and tools/vtdiff.py against lbl_8007A1A8 shows only eight
// overrides and thirteen new slots (84-96). The declarations below are
// tools/vtdecl.py's output for lbl_800914F8 against lbl_8007A1A8; overrides
// keep the shared headers' names and types, new slots keep their functions'
// address names (no Toshi decomp or string here names them). Slot 96's TINT
// return type comes from AActorSam's inline override.
class AActorTokenMiniGame : public AWorldPropAnimated {
public:
    static TClass ms_oClass;

    AActorTokenMiniGame(const TPString8 &a_rName) __asm__("fn_7F1A1478");
    virtual ~AActorTokenMiniGame(); // slot 1: fn_7F1A157C (renamed by tools/rename.py; ProDG drops a destructor call with an asm label)

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1A1854"); // slot 11
    virtual TVector4 Unk7F084834(const TVector4 &a_rcVec, ANTWorldEntity *a_pEntity) __asm__("fn_7F1A1F60"); // slot 31
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F1A1AF8"); // slot 33
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F1A1604"); // slot 34
    virtual void Unk7F084654() __asm__("fn_7F1A1784"); // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) __asm__("fn_7F1A1D24"); // slot 43
    virtual TBOOL Unk7F08469C() __asm__("fn_7F1A227C"); // slot 48: fn_7F1A227C returns 1
    virtual void Unk7F1A19F8() __asm__("fn_7F1A19F8"); // slot 84
    virtual void Unk7F1A1A24() __asm__("fn_7F1A1A24"); // slot 85
    virtual void Unk7F1A1AAC() __asm__("fn_7F1A1AAC"); // slot 86
    virtual void Unk7F1A2284() __asm__("fn_7F1A2284"); // slot 87
    virtual void Unk7F1A2288() __asm__("fn_7F1A2288"); // slot 88
    virtual void Unk7F1A1E54() __asm__("fn_7F1A1E54"); // slot 89
    virtual void Unk7F1A1F24() __asm__("fn_7F1A1F24"); // slot 90
    virtual void Unk7F1A1C0C() __asm__("fn_7F1A1C0C"); // slot 91
    virtual void Unk7F1A1C48() __asm__("fn_7F1A1C48"); // slot 92
    virtual void Unk7F1A1C70() __asm__("fn_7F1A1C70"); // slot 93
    virtual void Unk7F1A1CAC() __asm__("fn_7F1A1CAC"); // slot 94
    virtual void Unk7F1A1CFC() __asm__("fn_7F1A1CFC"); // slot 95
    virtual TINT Unk7F1A228C() __asm__("fn_7F1A228C"); // slot 96: AActorSam returns 0x1c

    TUINT8 m_aUnk170[0x114]; // 0x170..0x283
    TINT m_iUnk284;          // 0x284: AActorTucker stores 3 here
    TFLOAT m_fUnk288;        // 0x288: AActorSam copies m_fUnk28C here
    TFLOAT m_fUnk28C;        // 0x28C
    TUINT8 m_aUnk290[0x214]; // 0x290..0x4A3
    TINT m_iUnk4A4;          // 0x4A4
    TUINT8 m_aUnk4A8[0x18];  // 0x4A8..0x4BF
};

#endif

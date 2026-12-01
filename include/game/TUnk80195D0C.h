#ifndef GAME_TUNK80195D0C_H
#define GAME_TUNK80195D0C_H

#include "toshi/Defines.h"

class TUnk80195D0C { // 0xC bytes, vtable at 0x8
public:
    TUnk80195D0C() __asm__("fn_7F1C5420"); // fn_7F1C5420
    virtual ~TUnk80195D0C();

    void Unk7F1C549C(TINT a_iValue) __asm__("fn_7F1C549C");
    void Unk7F1C5508() __asm__("fn_7F1C5508");
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195D0C *ms_pSingleton __asm__("lbl_80195D0C");
    // The first option of the main menu's options screen (TUnk7F009F24).
    static void Unk7F1C5578(TBOOL a_bValue) __asm__("fn_7F1C5578");
    static TBOOL ms_bUnk80195D10 __asm__("lbl_80195D10");

    TINT m_unk00[2];
};

#endif

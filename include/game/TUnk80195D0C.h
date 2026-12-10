#ifndef GAME_TUNK80195D0C_H
#define GAME_TUNK80195D0C_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"

class TUnk80195D0C : public TUnkSingletonBase<TUnk80195D0C> { // 0xC bytes, vtable at 0x8
public:
    TUnk80195D0C(); // fn_7F1C5420
    virtual ~TUnk80195D0C();

    void Unk7F1C549C(TINT a_iValue);
    void Unk7F1C5508();
    // Takes a_iValue off the value (unless ms_bUnk80195D10).
    void Unk7F1C54CC(TINT a_iValue);
    void Unk7F1C551C();
    TBOOL Unk7F1C5550();
    TINT Unk7F1C555C();
    // Copies the value (not below 0) to the application's 0x6C object.
    void Unk7F1C5580();
    static TBOOL IsSingletonCreated() TSTRIPPED;
    static TUnk80195D0C *ms_pSingleton __asm__("lbl_80195D0C");
    // The first option of the main menu's options screen (TUnk7F009F24).
    static void Unk7F1C5578(TBOOL a_bValue);
    static TBOOL ms_bUnk80195D10 __asm__("lbl_80195D10");

    TINT m_iUnk4; // 0x4: the value
};

inline TBOOL TUnk80195D0C::IsSingletonCreated()
{
    return ms_pSingleton != TNULL;
}

#endif

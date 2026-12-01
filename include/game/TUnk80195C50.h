#ifndef GAME_TUNK80195C50_H
#define GAME_TUNK80195C50_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// Placeholder for the object whose pointer is at lbl_80195C50; its own unit is
// still the original's code. AFlyThroughState::OnUpdate passes it TUnk80195670::GetUnk4().
class TUnk80195C50 {
public:
    void Unk7F1AC0D4(void *a_pUnk) __asm__("fn_7F1AC0D4");
    // TTRUE while it still has work; AGameLoader calls it until it is done.
    TBOOL Unk7F1ABFCC() __asm__("fn_7F1ABFCC");
    void Unk7F1ABD14(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const char **a_pUnk3,
                     TINT a_iUnk4, TINT a_iUnk5) __asm__("fn_7F1ABD14");

    TUINT8 m_aUnk00[0x50];
    TINT m_iUnk50; // 0x50

    static TUnk80195C50 *ms_pSingleton __asm__("lbl_80195C50");
};

#endif

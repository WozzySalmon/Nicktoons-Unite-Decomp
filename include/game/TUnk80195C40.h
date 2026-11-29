#ifndef GAME_TUNK80195C40_H
#define GAME_TUNK80195C40_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195C40 (its own unit
// is still the original's code). Its functions keep their addresses' names.
class TUnk80195C40 {
public:
    TINT Unk7F196290(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F196290");
    TINT Unk7F1965B0(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F1965B0");
    TINT Unk7F194FCC(TINT a_iPlayer) __asm__("fn_7F194FCC");
    void Unk7F19519C(TINT a_iPlayer) __asm__("fn_7F19519C");
    void Unk7F195204(TINT a_iPlayer) __asm__("fn_7F195204");

    static TUnk80195C40 *ms_pSingleton __asm__("lbl_80195C40");
};

// The global flag read by AWeapon's entity checks.
extern TINT lbl_80195A0C __asm__("lbl_80195A0C");

#endif

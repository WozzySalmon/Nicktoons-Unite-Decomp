#ifndef GAME_ASSEQCONTROLLER_H
#define GAME_ASSEQCONTROLLER_H

#include "toshi/Defines.h"

class TUnk7F23AC6C;
class ASSeq;
class ANTWorldEntity;
class ASSeqFade;

// Placeholder for the scripted-sequence controller, the object in
// lbl_80195F00 (its unit is game/Unk7F23A0D8.cpp, not decompiled yet).
// OpenBarnyard has a class of this name; the members and functions an
// ASSeq uses are declared here.
class ASSeqController {
public:
    ANTWorldEntity *GetActor(TINT a_iActor) __asm__("fn_7F23B008");
    void Unk7F23B018() __asm__("fn_7F23B018");
    void Unk7F23B078(TINT a_iActor, TINT a_iFlag) __asm__("fn_7F23B078");
    void Unk7F23B098(TINT a_iActor, TINT a_iUnk) __asm__("fn_7F23B098");
    void Unk7F23BFB0(ASSeq *a_pSeq) __asm__("fn_7F23BFB0");
    TBOOL Unk7F23AC40() __asm__("fn_7F23AC40");
    TUnk7F23AC6C *Unk7F23AC6C(const TCHAR *a_szName) __asm__("fn_7F23AC6C");

    TUINT8 m_aUnk00[0x3C];       // 0x0..0x3B
    ANTWorldEntity **m_apActors; // 0x3C
    TUINT *m_apUnk40;            // 0x40: one bit per actor
    TINT m_iUnk44;               // 0x44
    TUINT8 m_aUnk48[0x14];       // 0x48..0x5B
    ASSeqFade *m_pFade;          // 0x5C
    TINT m_iUnk60;               // 0x60
    TUINT8 m_aUnk64[0x18];       // 0x64..0x7B
    TINT m_iUnk7C;               // 0x7C
    TFLOAT m_fUnk80;             // 0x80
    TFLOAT m_fUnk84;             // 0x84
    TUINT8 m_aUnk88[0x614];      // 0x88..0x69B

    static ASSeqController *ms_pSingleton __asm__("lbl_80195F00");
};

#endif

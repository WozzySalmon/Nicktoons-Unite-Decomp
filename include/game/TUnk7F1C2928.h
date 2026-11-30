#ifndef GAME_TUNK7F1C2928_H
#define GAME_TUNK7F1C2928_H

#include "toshi/Defines.h"

class TUnk7F0AEBDCNode;
class ANTCharEntity;

// The 0x10-byte target registry built by fn_7F1C2928 and used by the
// behaviours' slot 40. Its own unit (game/Unk7F1C27E4.cpp) is still the
// original's code; only the functions this unit calls are declared here.
class TUnk7F1C2928 {
public:
    TUnk7F1C2928() __asm__("fn_7F1C2928");
    ~TUnk7F1C2928();

    void Unk7F1C296C() __asm__("fn_7F1C296C");
    void Unk7F1C29DC() __asm__("fn_7F1C29DC");
    void Unk7F1C2C54(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2C54");
    void Unk7F1C2D34(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2D34");
    TBOOL Unk7F1C2A14(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2A14");
    TINT Unk7F1C2AA4(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2AA4");
    TINT Unk7F1C2B34(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2B34");
    void Unk7F1C2BC4(ANTCharEntity *a_pEntity, TINT a_iState) __asm__("fn_7F1C2BC4");

    TUINT8 m_aUnk00[0x10]; // 0x00..0x0F
};

extern TUnk7F1C2928 g_oUnk801294E0;
extern TUnk7F1C2928 g_oUnk80128060;

#endif

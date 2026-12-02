#ifndef GAME_TUNK80195958_H
#define GAME_TUNK80195958_H

#include "game/AGameState.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/Defines.h"

class TUnk80195958;
class TUnk801959B8;

// The end-of-level callback holder at TUnk80195958's 0x58. APropTriggerText
// reaches ShowMessage through slot 12 of the vtable at 0, the slot
// AGameState puts it in (compare ASBL1SandyEscortState).
class TUnk80195958Inner {
public:
    TUINT8 m_aUnk00[0x8];
    TUINT m_uiUnk08; // 0x08: the level
    TUINT8 m_aUnk0C[0x54];
    TUnk80195958 *m_pUnk60; // 0x60: the object the callback is called on
    void (*m_pfUnk64)(void *, const TWCHAR *, TINT, TFLOAT); // 0x64
};

// The object in lbl_80195958. Only the members the decompiled units read.
class TUnk80195958 : public AGameState {
public:
    TUnk80195958Inner *m_pUnk58; // 0x58
    TUINT8 m_aUnk5C[4];          // 0x5C..0x5F
    TUnk801959B8 *m_pUnk60;      // 0x60: ATriggerCounter's counter HUD
    TUINT8 m_aUnk64[0x24];       // 0x64..0x87
    TINT m_iUnk88;               // 0x88
    TUINT8 m_aUnk8C[4];          // 0x8C..0x8F
    TINT m_iUnk90;               // 0x90
    TINT m_iUnk94;               // 0x94
    // APropGoddard's state 4 decrements it and the animation's state 3
    // increments it before playing.
    TINT m_iUnk98;               // 0x98
    TFLOAT m_fUnk9C;             // 0x9C: ACalamitousBehaviour sets this to 1.0f
    TUINT8 m_aUnkA0[0xC];        // 0xA0..0xAB
    void *m_pUnkAC;              // 0xAC
    void *m_pUnkB0;              // 0xB0
    TUINT8 m_aUnkB4[0x124 - 0xB4];
    TINT m_iUnk124;              // 0x124

    void Unk7F06EFE8(TINT a_iUnk) __asm__("fn_7F06EFE8");
    TBOOL Unk7F06E42C(class TInputDevice *a_pDevice) __asm__("fn_7F06E42C");
    void Unk7F06E690(TINT a_iValue) __asm__("fn_7F06E690");
    void Unk7F06E780() __asm__("fn_7F06E780");

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195958 *ms_pSingleton __asm__("lbl_80195958");
};

#endif

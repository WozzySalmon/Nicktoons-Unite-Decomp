#ifndef GAME_ABARHUDELEMENT_H
#define GAME_ABARHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/ALetterBoxHudElement.h"
#include "game/APlayerEntity.h"
#include "game/AFrontEndMovieState.h"
#include "game/TUnk80195670.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"
#include "toshi/TVector4.h"

// The health bar HUD element (0xB4 bytes). The parent is AHudElement; the
// listener at 0x24 watches the GUI redraw event, and the two rectangles and
// the four colours at 0x8C..0x9C are the bar and its background. Only the
// slots that differ from AHudElement's vtable are overridden. The code is in
// src/game/ABarHudElement.cpp (was game/Unk7F015BD8.cpp).
class ABarHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    ABarHudElement();
    virtual ~ABarHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void Unk7F016034(TFLOAT a_fValue);
    void Unk7F01607C(TFLOAT a_fValue);
    void Unk7F016084(TFLOAT a_fValue);
    void Unk7F01608C(TFLOAT a_fValue);
    void Unk7F016094(TFLOAT a_fValue);
    void Unk7F01609C(TFLOAT a_fValue);
    void Unk7F0160A4(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4);
    void Unk7F016118(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4);
    void Unk7F01618C();
    void Unk7F0161B8();
    void Unk7F0161E4();
    void Unk7F016218(TINT a_iValue);
    void Unk7F016258();
    void Unk7F0163E8();
    void Unk7F016610(TINT a_iValue);
    static TBOOL Unk7F0166FC(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL Unk7F01671C(void *a_pOwner, TINT *a_pData);
    TFLOAT Unk7F0169D4();
    TFLOAT Unk7F016B0C();
    void Unk7F016C44();
    void Unk7F016D54();

    TFLOAT m_fUnk18;             // 0x18
    TFLOAT m_fUnk1C;             // 0x1C
    TINT m_iUnk20;               // 0x20
    TGenericListener m_oListener; // 0x24
    TUINT8 m_aUnk38[4];          // 0x38
    TGUIRectangle m_oRect3C;     // 0x3C
    TGUIRectangle m_oRect4C;     // 0x4C
    TINT m_iUnk5C;               // 0x5C
    TINT m_iUnk60;               // 0x60
    TINT m_iUnk64;               // 0x64
    TINT m_iUnk68;               // 0x68
    TINT m_iUnk6C;               // 0x6C
    TINT m_iUnk70;               // 0x70
    TINT m_iUnk74;               // 0x74
    TINT m_iUnk78;               // 0x78
    TFLOAT m_fUnk7C;             // 0x7C
    TFLOAT m_fUnk80;             // 0x80
    TFLOAT m_fUnk84;             // 0x84
    TFLOAT m_fUnk88;             // 0x88
    TGUIColour m_oColour8C;      // 0x8C
    TGUIColour m_oColour90;      // 0x90
    TGUIColour m_oColour94;      // 0x94
    TGUIColour m_oColour98;      // 0x98
    TINT m_iUnk9C;               // 0x9C
    TFLOAT m_fUnkA0;             // 0xA0
    TFLOAT m_fUnkA4;             // 0xA4
    TINT m_iUnkA8;               // 0xA8
    APlayerEntity *m_pUnkAC;    // 0xAC
    TFLOAT m_fUnkB0;             // 0xB0
};

// The flag at lbl_80195668 (which bar is greater than the other).
class TUnk80195668 {
public:
    static TINT ms_iValue __asm__("lbl_80195668");
};

#endif

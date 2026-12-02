#ifndef GAME_TUNK7F1D08E0_H
#define GAME_TUNK7F1D08E0_H

#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/TUnkGUIElement.h"
#include "toshi/TInputInterface.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"

// The weapon upgrade menu's list widgets (code in game/Unk7F1D0750.cpp).

// A colour packed as 0xRRGGBBAA; fn_7F1D1780 replaces its alpha by a float's.
struct TUnk7F1D1780 {
    TUINT32 m_uiValue;
    void SetAlpha(TFLOAT a_fAlpha) __asm__("fn_7F1D1780");
};

// The fixed-size stack of GUI elements at 0x8 of the list (game/Unk7F1CAEC0.cpp
// holds Push, GetCount and At; Clear is here): the index of the last
// element, then room for 20 pointers.
class TUnk7F1D0668 {
public:
    TUnk7F1D0668() : m_iLast(-1) {}
    void Push(TUnkGUIElement *const *a_ppElement) __asm__("fn_7F1D0668");
    TINT GetCount() __asm__("fn_7F1D0690");
    TUnkGUIElement **At(TINT a_iIndex) __asm__("fn_7F1D069C");
    void Clear() __asm__("fn_7F1D39FC");

    TINT m_iLast;
    TUnkGUIElement *m_apElements[20];
};

class TUnk7F1D2778;

// The upgrade lists make their picture without the scale argument (the
// original leaves f1 alone), so they call it through this other prototype.
class TUnk7F21A4EC_NoScale : public TUnk7F21A4EC {
public:
    void Create(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4, void *a_pUnk) __asm__("fn_7F21A4EC");
};

// The base of the upgrade lists (0xCC bytes): it owns a row of items
// (TUnk7F1D2778) and a title, a picture, a pointer and some arrows. The
// four pure virtual functions give the player's index, the picture's name,
// the title's text and the text of the selection.
class TUnk7F1D08E0 {
public:
    TUnk7F1D08E0(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60,
                 TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F1D08E0");
    virtual ~TUnk7F1D08E0();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL IsOwner(const TInputInterface::InputEvent *a_pEvent);
    virtual TINT GetPlayerIndex() = 0;
    virtual TINT Unk5() = 0;
    virtual const TCHAR *GetPictureName() = 0;
    virtual const TWCHAR *GetTitle() = 0;

    void Unk7F1D0D3C(TUnkGUIElement *a_pParent, TBOOL a_bUnk) __asm__("fn_7F1D0D3C");
    void SetTitle(const TWCHAR *a_wszText) __asm__("fn_7F1D15C8");
    void SetHint(const TWCHAR *a_wszText) __asm__("fn_7F1D1620");
    void SetCaption(const TWCHAR *a_wszText) __asm__("fn_7F1D1678");
    TINT Unk7F1D16D0() __asm__("fn_7F1D16D0");
    void Unk7F1D1720() __asm__("fn_7F1D1720");
    void Unk7F1D1C88(TFLOAT a_fAlpha) __asm__("fn_7F1D1C88");
    void Unk7F1D1D40(TINT a_iSelected) __asm__("fn_7F1D1D40");
    void Unk7F1D20F0(TINT a_iIndex) __asm__("fn_7F1D20F0");
    void Unk7F1D243C() __asm__("fn_7F1D243C");
    void Unk7F1D24F0(TINT a_iController) __asm__("fn_7F1D24F0");
    void Unk7F1D260C(TINT a_iColourA, TINT a_iColourB) __asm__("fn_7F1D260C");
    TINT Unk7F1D2654() __asm__("fn_7F1D2654");
    const TWCHAR *Unk7F1D2688() __asm__("fn_7F1D2688");
    TBOOL Unk7F1D271C() __asm__("fn_7F1D271C");
    TFLOAT Unk7F1D2754() __asm__("fn_7F1D2754");

    TUnk7F1D2778 **m_ppItems;      // 0x00
    TINT m_iCount;                 // 0x04
    TUnk7F1D0668 m_oStack;         // 0x08..0x5B
    TINT m_iUnk5C;                 // 0x5C
    TINT m_iUnk60;                 // 0x60
    TFLOAT m_fWidth;               // 0x64
    TFLOAT m_fHeight;              // 0x68
    TINT m_iUnk6C;                 // 0x6C
    TINT m_iUnk70;                 // 0x70
    TUnk7F21A4EC *m_pUnk74;        // 0x74
    TUnkGUIElement *m_pUnk78;      // 0x78
    TUnkGUIElement *m_pUnk7C;      // 0x7C
    TUnkGUIElement *m_pUnk80;      // 0x80
    TUnk7F2AE5C0 *m_pUnk84;        // 0x84
    TUnk7F2AE940 *m_pUnk88;        // 0x88
    TUnk7F2AE940 *m_pUnk8C;        // 0x8C
    TUnk7F2AE5C0 *m_apUnk90[2];    // 0x90
    TUnk7F2AE940 *m_pUnk98;        // 0x98
    TINT m_iUnk9C;                 // 0x9C
    TUnk7F2AE940 *m_pUnkA0;        // 0xA0
    TString16 m_strUnkA4;          // 0xA4
    TINT m_iUnkB0;                 // 0xB0
    TINT m_iUnkB4;                 // 0xB4
    TINT m_iUnkB8;                 // 0xB8
    TFLOAT m_fUnkBC;               // 0xBC
    TFLOAT m_fUnkC0;               // 0xC0
    TINT m_iUnkC4;                 // 0xC4
};

// One entry of the list (0xBC bytes).
class TUnk7F1D2778 : public TUnkGUIElement {
public:
    TUnk7F1D2778(TUnk7F1D08E0 *a_pOwner) __asm__("fn_7F1D2778");
    virtual ~TUnk7F1D2778();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Unk2() __asm__("fn_7F2AC498");
    virtual void Render();

    TBOOL Unk7F1D2A54() __asm__("fn_7F1D2A54");
    void Create(TINT a_iText, const TCHAR *a_szName, TINT a_iUnk9C, TINT a_iUnkA0) __asm__("fn_7F1D2A68");
    TBOOL Unk7F1D3094(TINT a_iUnk) __asm__("fn_7F1D3094");
    void Unk7F1D3274() __asm__("fn_7F1D3274");
    void Unk7F1D3588(TBOOL a_bSelected, TUINT32 a_uiColour) __asm__("fn_7F1D3588");
    TBOOL Unk7F1D39B8() __asm__("fn_7F1D39B8");

    TUnk7F2AE940 *m_pUnk4C;        // 0x4C: the name
    TUnk7F2AE940 *m_pUnk50;        // 0x50: the level text
    TUnk7F2AE5C0 *m_pUnk54;        // 0x54: the picture
    TUnk7F2AE5C0 *m_pUnk58;        // 0x58
    TUnk7F2AE5C0 *m_apUnk5C[3];    // 0x5C
    TUnk7F2AE5C0 *m_apUnk68[3];    // 0x68
    TVector2 m_aUnk74[3];          // 0x74
    TFLOAT m_fUnk8C;               // 0x8C
    TString16 m_strUnk90;          // 0x90
    TINT m_iUnk9C;                 // 0x9C: the weapon
    TINT m_iUnkA0;                 // 0xA0
    TUnk7F1D08E0 *m_pUnkA4;        // 0xA4: the list
    TString8 m_strUnkA8;           // 0xA8
    TINT m_iUnkB4;                 // 0xB4
    TINT m_iUnkB8;                 // 0xB8
};

#endif

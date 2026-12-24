#ifndef GAME_TUNK7F1D08E0_H
#define GAME_TUNK7F1D08E0_H

#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/T2GUIElement.h"
#include "game/TUnk7F1D0668.h"
#include "toshi/TInputInterface.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"

// The weapon upgrade menu's list widgets (code in game/Unk7F1D08E0.cpp).

// A colour packed as 0xRRGGBBAA; fn_7F1D1780 replaces its alpha by a float's.
struct TUnk7F1D1780 {
    TUINT32 m_uiValue;
    void SetAlpha(TFLOAT a_fAlpha);
};

class TUnk7F1D08E0;

// TUnk7F1D2778 comes first: the unit writes the vtables in the reverse
// order of the class definitions, and the original has the list's first.
// One entry of the list (0xBC bytes).
class TUnk7F1D2778 : public T2GUIElement {
public:
    TUnk7F1D2778(TUnk7F1D08E0 *a_pOwner) __asm__("fn_7F1D2778");
    virtual ~TUnk7F1D2778();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    TBOOL IsFullyUpgraded();
    void Create(TINT a_iText, const TCHAR *a_szName, TINT a_iUnk9C, TINT a_iUnkA0);
    TBOOL AddUpgradeTokens(TINT a_iUnk);
    void UpdateUpgradeBars() __asm__("fn_7F1D3274");
    void SetSelected(TBOOL a_bSelected, TUINT32 a_uiColour);
    TBOOL IsWeaponUnlocked();

    T2GUITextBox *m_pUnk4C;        // 0x4C: the name
    T2GUITextBox *m_pUnk50;        // 0x50: the level text
    T2GUIRectangle *m_pUnk54;        // 0x54: the picture
    T2GUIRectangle *m_pUnk58;        // 0x58
    T2GUIRectangle *m_apUnk5C[3];    // 0x5C
    T2GUIRectangle *m_apUnk68[3];    // 0x68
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

// The base of the upgrade lists (0xCC bytes): it owns a row of items
// (TUnk7F1D2778) and a title, a picture, a pointer and some arrows. The
// four pure virtual functions give the player's index, the picture's name,
// the title's text and the text of the selection.
class TUnk7F1D08E0 {
public:
    TUnk7F1D08E0(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60,
                 TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~TUnk7F1D08E0();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL IsOwner(const TInputInterface::InputEvent *a_pEvent);
    virtual TINT GetPlayerIndex() = 0;
    virtual TINT CreateItems() = 0;
    virtual const TCHAR *GetPictureName() = 0;
    virtual const TWCHAR *GetTitle() = 0;

    void CreatePanel(T2GUIElement *a_pParent, TBOOL a_bUnk) __asm__("fn_7F1D0D3C");
    void SetTitle(const TWCHAR *a_wszText);
    void SetHint(const TWCHAR *a_wszText);
    void SetCaption(const TWCHAR *a_wszText);
    TINT GetTokenCount() __asm__("fn_7F1D16D0");
    void StartPanelFadeOut();
    void SetPanelAlpha(TFLOAT a_fAlpha) __asm__("fn_7F1D1C88");
    void ScrollTo(TINT a_iSelected) __asm__("fn_7F1D1D40");
    void SelectItem(TINT a_iIndex);
    void ClearPlayer();
    void SetPlayer(TINT a_iController) __asm__("fn_7F1D24F0");
    void SetPanelColours(TINT a_iColourA, TINT a_iColourB);
    TINT GetCharacter() __asm__("fn_7F1D2654");
    const TWCHAR *GetCharacterTitle();
    TBOOL CanUpgradeSelected();
    TFLOAT GetWantedAlpha();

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
    T2GUIElement *m_pUnk78;      // 0x78
    T2GUIElement *m_pUnk7C;      // 0x7C
    T2GUIElement *m_pUnk80;      // 0x80
    T2GUIRectangle *m_pUnk84;        // 0x84
    T2GUITextBox *m_pUnk88;        // 0x88
    T2GUITextBox *m_pUnk8C;        // 0x8C
    T2GUIRectangle *m_apUnk90[2];    // 0x90
    T2GUITextBox *m_pUnk98;        // 0x98
    TINT m_iUnk9C;                 // 0x9C
    T2GUITextBox *m_pUnkA0;        // 0xA0
    TString16 m_strUnkA4;          // 0xA4
    TINT m_iUnkB0;                 // 0xB0
    TINT m_iUnkB4;                 // 0xB4
    TINT m_iUnkB8;                 // 0xB8
    TFLOAT m_fUnkBC;               // 0xBC
    TFLOAT m_fUnkC0;               // 0xC0
    TINT m_iUnkC4;                 // 0xC4
};

#endif

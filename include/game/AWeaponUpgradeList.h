#ifndef GAME_AWEAPONUPGRADELIST_H
#define GAME_AWEAPONUPGRADELIST_H

#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/T2GUIElement.h"
#include "game/AGUIElementStack.h"
#include "toshi/TInputInterface.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"

// The weapon upgrade menu's list widgets (code in game/AWeaponUpgradeList.cpp).

// A colour packed as 0xRRGGBBAA; APackedColour::SetAlpha replaces its alpha by a float's.
struct APackedColour {
    TUINT32 m_uiValue;
    void SetAlpha(TFLOAT a_fAlpha);
};

class AWeaponUpgradeList;

// AWeaponUpgradeItem comes first: the unit writes the vtables in the reverse
// order of the class definitions, and the original has the list's first.
// One entry of the list (0xBC bytes).
class AWeaponUpgradeItem : public T2GUIElement {
public:
    AWeaponUpgradeItem(AWeaponUpgradeList *a_pOwner);
    virtual ~AWeaponUpgradeItem();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    TBOOL IsFullyUpgraded();
    void Create(TINT a_iText, const TCHAR *a_szName, TINT a_iWeapon, TINT a_iDisabled);
    TBOOL AddUpgradeTokens(TINT a_iUnk);
    void UpdateUpgradeBars();
    void SetSelected(TBOOL a_bSelected, TUINT32 a_uiColour);
    TBOOL IsWeaponUnlocked();

    T2GUITextBox *m_pName;        // 0x4C: the name
    T2GUITextBox *m_pLevel;        // 0x50: the level text
    T2GUIRectangle *m_pPicture;        // 0x54: the picture
    T2GUIRectangle *m_pHighlightBar;        // 0x58
    T2GUIRectangle *m_apProgressBars[3];    // 0x5C
    T2GUIRectangle *m_apBarFrames[3];    // 0x68
    TVector2 m_aBarSizes[3];          // 0x74
    TFLOAT m_fPulseAngle;               // 0x8C
    TString16 m_strLevelString;          // 0x90
    TINT m_iWeapon;                 // 0x9C: the weapon
    TINT m_iDisabled;                 // 0xA0
    AWeaponUpgradeList *m_pList;        // 0xA4: the list
    TString8 m_strPictureName;           // 0xA8
    TINT m_iStartLevel;                 // 0xB4
    TINT m_iLevel;                 // 0xB8
};

// The base of the upgrade lists (0xCC bytes): it owns a row of items
// (AWeaponUpgradeItem) and a title, a picture, a pointer and some arrows. The
// four pure virtual functions give the player's index, the picture's name,
// the title's text and the text of the selection.
class AWeaponUpgradeList {
public:
    AWeaponUpgradeList(TINT a_iAnchor, TINT a_iPivot, TINT a_iColourA, TINT a_iColourB,
                 TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~AWeaponUpgradeList();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL IsOwner(const TInputInterface::InputEvent *a_pEvent);
    virtual TINT GetPlayerIndex() = 0;
    virtual TINT CreateItems() = 0;
    virtual const TCHAR *GetPictureName() = 0;
    virtual const TWCHAR *GetTitle() = 0;

    void CreatePanel(T2GUIElement *a_pParent, TBOOL a_bUnk);
    void SetTitle(const TWCHAR *a_wszText);
    void SetHint(const TWCHAR *a_wszText);
    void SetCaption(const TWCHAR *a_wszText);
    TINT GetTokenCount();
    void StartPanelFadeOut();
    void SetPanelAlpha(TFLOAT a_fAlpha);
    void ScrollTo(TINT a_iSelected);
    void SelectItem(TINT a_iIndex);
    void ClearPlayer();
    void SetPlayer(TInputDevice *a_pController);
    void SetPanelColours(TINT a_iColourA, TINT a_iColourB);
    TINT GetCharacter();
    const TWCHAR *GetCharacterTitle();
    TBOOL CanUpgradeSelected();
    TFLOAT GetWantedAlpha();

    AWeaponUpgradeItem **m_ppItems;      // 0x00
    TINT m_iCount;                 // 0x04
    AGUIElementStack m_oStack;         // 0x08..0x5B
    TINT m_iColourA;                 // 0x5C
    TINT m_iColourB;                 // 0x60
    TFLOAT m_fWidth;               // 0x64
    TFLOAT m_fHeight;              // 0x68
    TINT m_iAnchor;                 // 0x6C
    TINT m_iPivot;                 // 0x70
    AGUIFrame *m_pFrame;        // 0x74
    T2GUIElement *m_pHolder;      // 0x78
    T2GUIElement *m_pHeader;      // 0x7C
    T2GUIElement *m_pItemHolder;      // 0x80
    T2GUIRectangle *m_pCharacterPicture;        // 0x84
    T2GUITextBox *m_pTitleText;        // 0x88
    T2GUITextBox *m_pHintText;        // 0x8C
    T2GUIRectangle *m_apArrows[2];    // 0x90
    T2GUITextBox *m_pCursorText;        // 0x98
    TINT m_iHasPlayer;                 // 0x9C
    T2GUITextBox *m_pTokensText;        // 0xA0
    TString16 m_strTokensString;          // 0xA4
    TInputDevice *m_pController;                // 0xB0
    TINT m_iActive;                 // 0xB4
    TINT m_iFadeState;                 // 0xB8
    TFLOAT m_fFadeTime;               // 0xBC
    TFLOAT m_fAlpha;               // 0xC0
    TINT m_iSelected;                 // 0xC4
};

#endif

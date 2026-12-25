#ifndef GAME_APICTUREHUDELEMENT_H
#define GAME_APICTUREHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/AHudRecord.h"
#include "game/T2GUIElement.h"

class ANTCharEntity;

#include "toshi/TArray.h"

class T2GUIFont;
class AGUIFadingPicture;
class AGUIText;

// The HUD element showing floating scores and health bars over the four
// playable characters (APictureHudElement::APictureHudElement, vtable lbl_80046700). The base is
// AWalkBarHudElement; the derived class's data begins at 0x18.
class APictureHudElement : public AHudElement {
public:
    APictureHudElement(TUINT32 a_uiCharacter);
    virtual ~APictureHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    virtual void ShowElement(TINT a_iShow);
    // Shared with AWalkBarHudElement and ABossBarHudElement, which call it by label.
    virtual TBOOL IsElementShown();

    void SetHudRecord(AHudRecord a_oRecord);
    void SetPicture(TINT a_iIndex);
    void AddText(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TINT a_iX, TINT a_iY,
                     TINT a_iShadowX, TINT a_iShadowY);
    void SetText(TINT a_iIndex);
    void AddPicture(const TCHAR *a_szName, TINT a_iX, TINT a_iY);

    TINT m_iShown;                    // 0x18
    ANTCharEntity *m_pCharacter;          // 0x1C
    AGUIFadingPicture *m_pShown;           // 0x20: the picture shown (m_oPictures[m_iPicture])
    TArray<AGUIFadingPicture *> m_oPictures; // 0x24: the pictures (AddPicture), grows by 10
    // A text and its shadow (AddText), both hidden until shown.
    struct TextPair {
        AGUIText *m_pText;   // 0x0
        AGUIText *m_pShadow; // 0x4: colour 0xFF, offset by the record's m_iShadowX/m_iShadowY
    };

    TextPair *m_pShownText;              // 0x34: the text shown (&m_oTexts[m_iText])
    TArray<TextPair> m_oTexts;     // 0x38: the texts (AddText), grows by 10
    TINT m_iUnk48;                    // 0x48
    AHudRecord m_oRecord;             // 0x4C: set by SetHudRecord
    TINT m_iNormalColour;                    // 0x70
    TINT m_iPicture;                    // 0x74: the picture's index (-1: none)
    TINT m_iText;                    // 0x78: the text pair's index (-1: none)
};

#endif

#ifndef GAME_APLAYERMARKERHUDELEMENT_H
#define GAME_APLAYERMARKERHUDELEMENT_H

#include "game/AHudElement.h"
#include "toshi/TVector2.h"

class T2GUIFont;

class AGUIFadingText;
class AGUIPicture;

// The rectangles the overlay-shadow element keeps its two parts inside
// (ints at 0x8..0x14; PlaceArrow passes their widths and heights).
class AMarkerBounds {
public:
    TFLOAT GetWidth() const { return m_iRight - m_iLeft; }
    TFLOAT GetHeight() const { return m_iBottom - m_iTop; }

    TUINT8 m_aUnk00[8]; // 0x0
    TINT m_iLeft;      // 0x8
    TINT m_iTop;      // 0xC
    TINT m_iRight;      // 0x10
    TINT m_iBottom;      // 0x14
};

// The overlay-shadow HUD element built by APlayerMarkerHudElement::APlayerMarkerHudElement.
class APlayerMarkerHudElement : public AHudElement {
public:
    APlayerMarkerHudElement(TINT a_iCharacter);
    virtual ~APlayerMarkerHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void ShowMarker(TINT a_iMarkerShown);
    void StartFadeOut(TINT a_iFadingOut, TFLOAT a_fFadeOutDelay);
    void UpdateFadeOut(TFLOAT a_fDeltaTime);
    void SetTextX(TINT a_iTextX);
    void SetTextY(TINT a_iTextY);
    TINT IsMarkerShown();
    // Shows a_wszText, sized to the font at 0x58.
    void SetMarkerText(const TWCHAR *a_wszText);
    // The character's head position on screen, scaled to the GUI's size
    // (returned by value: r3 is the result, r4 this).
    TVector2 GetHeadScreenPosition();
    void FlashText();
    // Stand-in for a stripped member whose two element names and int-to-float
    // conversion constant stay in .rodata after FlashText's constants.
    static TFLOAT UnkStripped(const TCHAR **a_ppTop, const TCHAR **a_ppBottom, TINT a_iValue) TSTRIPPED;
    void ShowText(TINT a_iTextShown);
    void ShowArrow(TINT a_iArrowShown);
    void PlaceArrow(TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2);
    void SetArrowOpacity(TFLOAT a_fArrowOpacity);
    void UpdateBob(TINT &a_rValue, TFLOAT a_fUnk);
    TBOOL ClampToScreenX(TINT *a_pValue, TINT a_iUnk);
    TBOOL ClampToScreenY(TINT *a_pValue, TINT a_iUnk);

    TINT m_iFadingOut;                // 0x18
    TFLOAT m_fFadeOutDelay;              // 0x1C
    TFLOAT m_fHeightScale;              // 0x20
    TINT m_iCharacter;                // 0x24
    AGUIFadingText *m_pText;   // 0x28
    TINT m_iMarkerShown;                // 0x2C
    TINT m_iTextShown;                // 0x30
    TINT m_iArrowShown;                // 0x34
    TINT m_iUnk38;                // 0x38
    AMarkerBounds *m_pArrowRect;   // 0x3C: set by the owner
    AMarkerBounds *m_pSecondArrowRect;   // 0x40
    AGUIPicture *m_pPicture1;  // 0x44
    AGUIPicture *m_pPicture2;  // 0x48
    const TINT *m_piArrowLayout;        // 0x4C: [0] an offset, [2] the scroll limit
    TINT m_iBobDirection;                // 0x50
    TINT m_iBobOffset;                // 0x54
    class T2GUIFont *m_pFont; // 0x58
};

#endif

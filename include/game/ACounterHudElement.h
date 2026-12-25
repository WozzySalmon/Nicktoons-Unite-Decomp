#ifndef GAME_ACOUNTERHUDELEMENT_H
#define GAME_ACOUNTERHUDELEMENT_H

#include "toshi/TColor.h"
#include "game/AHudElement.h"
#include "game/T2GUIElement.h"
#include "toshi/TVector2.h"
#include "toshi/PPropertyReader.h"

class T2GUITextureSection;
class T2GUIRectangle;
class AGUIFadingPicture;
class T2GUITextBox;
class T2GUIFont;

// The counter-HUD object that the pointer at 0x801959B8 (0x60 of the state
// in lbl_80195958) points to. Its functions
// are named after their addresses; ATriggerCounter's slot 43 calls them.
class ACounterHudElement : public AHudElement {
public:
    ACounterHudElement();
    virtual ~ACounterHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void ShowComplete(TINT a_iValue);
    void UpdateCounter();
    void ShowCounter(TINT a_iValue);
    void StartFadeOut(TINT a_iValue);
    void UpdateFadeOut(TFLOAT a_fDeltaTime);
    void SetCounterText(const TWCHAR *a_wszText);
    void UpdateSize();
    void GetSize(TFLOAT &a_rfX, TFLOAT &a_rfY);

    TINT m_iCounterShown;                     // 0x18
    T2GUIRectangle *m_pFrame;           // 0x1C: the frame, parent of the others
    T2GUIRectangle *m_pBackground;           // 0x20: the background
    AGUIFadingPicture *m_pIcon;           // 0x24: the icon
    T2GUITextBox *m_pCount;            // 0x28: the count
    T2GUITextBox *m_pCountShadow;            // 0x2C: its shadow (colour 0xFF)
    // 0x30: the count's look (0x28 bytes). Its inline constructor sets the
    // members through its own pointer.
    struct TextStyle {
        // Green: the colour function's 0.0f argument is loaded here and the
        // element's constructor uses it again for its own zeros.
        TextStyle()
        {
            m_iUnk00 = 0;
            m_pFont = TNULL;
            m_pIcon = TNULL;
            m_iX = 2;
            m_iY = 2;
            m_uiColour = Unk7F211480Colour(0.0f, 1.0f, 0.0f, 1.0f);
        }

        TINT m_iUnk00;            // 0x0 (0x30)
        T2GUIFont *m_pFont;       // 0x4 (0x34)
        T2GUITextureSection *m_pIcon;   // 0x8 (0x38): set by UpdateCounter
        TUINT8 m_aUnk0C[0x8];     // 0xC (0x3C)
        TINT m_iX;                // 0x14 (0x44): the count's position in the frame
        TINT m_iY;                // 0x18 (0x48)
        TUINT8 m_aUnk1C[0x8];     // 0x1C (0x4C)
        TUINT32 m_uiColour;       // 0x24 (0x54)
    } m_oStyle;
    TUINT8 m_aUnk58[0x4];              // 0x58
    TINT m_iFadingOut;                     // 0x5C
    TFLOAT m_fFadeTime;                   // 0x60: a timer
    TWCHAR m_wszText[0x40];            // 0x64: the count's text
    TINT m_iTokens;                     // 0xE4
    TVector2 m_vFramePosition;                 // 0xE8: the frame's position (OnAttach)
    TINT m_iComplete;                     // 0xF0
};

#endif

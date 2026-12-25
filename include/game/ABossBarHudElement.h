#ifndef GAME_ABOSSBARHUDELEMENT_H
#define GAME_ABOSSBARHUDELEMENT_H

#include "game/ALetterBoxHudElement.h"
#include "game/APictureHudElement.h"
#include "toshi/Defines.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TVector2.h"

class ANTCharEntity;
class AGUIPicture;

// The rectangle the bar sits in (16 bytes): TGUIRectangle's fields, but the
// original copies it as a plain structure.
struct ABossBarRect {
    ABossBarRect() {}
    ABossBarRect(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight)
        : m_iX(a_iX), m_iY(a_iY), m_iWidth(a_iWidth), m_iHeight(a_iHeight)
    {
    }
    void Set(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight)
    {
        m_iX = a_iX;
        m_iY = a_iY;
        m_iWidth = a_iWidth;
        m_iHeight = a_iHeight;
    }
    TINT m_iX;
    TINT m_iY;
    TINT m_iWidth;
    TINT m_iHeight;
};

// The two-bar boss walk-bar (0xB8 bytes, constructor ABossBarHudElement::ABossBarHudElement, vtable
// _vt.18ABossBarHudElement; code in game/ABossBarHudElement.cpp). It derives from
// APictureHudElement (0x7C bytes, the score-label element) and shows a
// background picture ("WalkerBackground") and a bar ("WalkerBar") that it
// scales by the boss's health. Its child classes only change the destructor.
class ABossBarHudElement : public APictureHudElement {
public:
    ABossBarHudElement(void *a_pTrackedCharacter);
    virtual ~ABossBarHudElement();

    virtual TBOOL OnAttach();                   // slot 6
    virtual void OnDetach();                    // slot 7
    virtual TBOOL Show();                       // slot 8
    virtual void Hide();                        // slot 9
    virtual void Update(TFLOAT a_fDeltaTime);   // slot 10
    // Slot 12 (the parent's ShowElement): shows or hides both pictures.
    virtual void ShowElement(TINT a_iShow);
    // Slot 13 is the parent's IsElementShown.
    // Slot 14: the parent's record setter, by value.
    virtual void SetRecord(AHudRecord a_oRecord);
    // Slots 15 and 16 set the colour index of the bar and the background.
    virtual void SetBarColour(TINT a_iColour);
    virtual void SetBackgroundColour(TINT a_iColour);
    // Slot 17 sets the rectangle the bar sits in.
    virtual void SetBarRect(const ABossBarRect &a_rRect);

    // The old name of slot 12 (AFriendEntity calls it).
    void ShowBossBar(TINT a_iShow) TSTRIPPED;

    // Scales the bar to a_fFraction of its length.
    void SetBarFraction(TFLOAT a_fFraction);

    ANTCharEntity *m_pTrackedCharacter;     // 0x7C
    AGUIPicture *m_pBar;      // 0x80: the bar
    AGUIPicture *m_pBackground;      // 0x84: the background
    TUINT32 m_uiBarColour;           // 0x88: the bar's colour index
    TINT m_iBackgroundColour;              // 0x8C: the background's colour index
    TVector2 m_vBarUVSize;           // 0x90
    TFLOAT m_fBarWidth;             // 0x98
    TFLOAT m_fBarX;             // 0x9C
    TFLOAT m_fBarY;             // 0xA0
    TINT m_iUnkA4;               // 0xA4: not used here
    ABossBarRect m_oMargins;     // 0xA8
};

inline void ABossBarHudElement::ShowBossBar(TINT a_iShow) { ShowElement(a_iShow); }

// The child walk-bars' constructors pass the record and the rectangle through
// by-value copies, as if through inline setters (game/AFloatHudElement.cpp,
// game/ACamera.cpp).
inline void SetRecord(ABossBarHudElement *a_pBar, AHudRecord a_oRecord)
{
    a_pBar->SetHudRecord(a_oRecord);
}

inline void SetRect(ABossBarHudElement *a_pBar, ABossBarRect a_oRect)
{
    a_pBar->m_oMargins = a_oRect;
}

#endif

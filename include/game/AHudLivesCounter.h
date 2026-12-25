#ifndef GAME_AHUDLIVESCOUNTER_H
#define GAME_AHUDLIVESCOUNTER_H

#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"

class T2GUIFont;

// A HUD counter (0x118 bytes, constructor AHudLivesCounter::AHudLivesCounter, code in
// game/AHudLivesCounter.cpp; vtable _vt.16AHudLivesCounter): a number in a text element
// (0xB8) over a picture (0xBC) with a holder (0xC0). ACamera.h has an
// older partial declaration of this class.
class AHudLivesCounter : public AGUIFader {
public:
    AHudLivesCounter();
    virtual ~AHudLivesCounter();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();
    virtual void OnColourAnimationEnd();

    void SetFadesRunning(TINT a_iRunning);
    void StartFades();
    void SetTargetAlpha(TFLOAT a_fAlpha);
    void SetTextColour(TUINT32 a_uiColour);
    // Shows the lives count; it flashes when the count changed.
    void UpdateLives();

    T2GUIFont *m_pFont;               // 0xB4: the font
    AGUIFadingText *m_pNumber;      // 0xB8
    AGUIFadingPicture *m_pPicture;      // 0xBC
    T2GUIRectangle *m_pNumberHolder;      // 0xC0
    TWCHAR m_awszNumber[0x40 / sizeof(TWCHAR)]; // 0xC4: the number
    TFLOAT m_fFlashToggleTime;            // 0x104
    TINT m_iShownLives;              // 0x108
    TUINT32 m_uiNumberColour;          // 0x10C
    TINT m_iFlashing;              // 0x110
    TFLOAT m_fFlashTime;            // 0x114
};

#endif

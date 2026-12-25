#ifndef GAME_AGUIFADER_H
#define GAME_AGUIFADER_H

#include "game/T2GUIElement.h"

class T2GUIFont;

class APlayerEntity;
class AGUIFadingText;
class AGUIFadingPicture;
class T2GUIRectangle;

// The front-end element class that the vtable lbl_800A4F00 belongs to (its
// code is at the start of game/AGUIMessagePrompt.cpp). Its base AGUIFader
// (code in game/AGUIFader.cpp) is a colour and alpha animation: it fades
// the colour from m_uiColourCurrent towards what GetBaseColour returns, and the
// alpha up or down by a speed. It adds slots 11 to 17.
class AGUIFader : public T2GUIElement {
public:
    AGUIFader();
    virtual ~AGUIFader();
    // Slot 1: steps the colour and alpha animations.
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Sets the colour (0xRRGGBBAA).
    virtual void SetBaseColour(TUINT32 a_uiColour);
    // The colour to fade to; this one calls itself.
    virtual TUINT32 GetBaseColour();
    // Tells the owner (m_pOwner) that the colour animation ended.
    virtual void OnColourAnimationEnd();
    // Sets the alpha animation: running, instant start, direction.
    virtual void SetAlphaAnimation(TINT a_iRunning, TINT a_iInstant, TINT a_iDown);
    virtual void SetAnimatedAlpha(TFLOAT a_fAlpha);
    virtual TFLOAT GetAnimatedAlpha();
    // Steps the alpha animation.
    virtual void UpdateAlphaAnimation(TFLOAT a_fDeltaTime);

    // Starts (a_iActive) or stops the colour animation from the base colour.
    void StartColourAnimation(TINT a_iActive, TINT a_iLoop);
    // The same from a given colour.
    void StartColourAnimationFrom(TINT a_iActive, TUINT32 a_uiColour, TINT a_iLoop);
    void UpdateColourAnimation(TFLOAT a_fDeltaTime);
    void StartFade();
    void UpdatePulse(TFLOAT a_fDeltaTime);
    void StopPulse();
    void SetPulseScale(TFLOAT a_fScale);
    void SetPulseLimits(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC);
    void SetPulsing(TINT a_iPulsing);

    TINT m_iColourRunning;             // 0x4C: the colour animation is running
    TINT m_iColourLoops;             // 0x50: it loops
    TFLOAT m_fColourSpeed;           // 0x54: its speed
    TUINT32 m_uiColourNow;         // 0x58: the colour now
    TUINT32 m_uiBaseColour;         // 0x5C: the base colour
    TUINT32 m_uiTargetColour;         // 0x60
    TFLOAT m_fColourDelayTime;           // 0x64
    TFLOAT m_fColourDelay;           // 0x68
    TINT m_iColourAnimating;             // 0x6C
    TINT m_iFadesAlpha;             // 0x70: 1 when the alpha is faded as well
    TFLOAT m_fTargetAlpha;           // 0x74
    TINT m_iAlphaRunning;             // 0x78: the alpha animation is running
    TFLOAT m_fAlphaDelayTime;           // 0x7C
    TFLOAT m_fAlphaSpeed;           // 0x80: its speed
    TFLOAT m_fAlphaDelay;           // 0x84
    TINT m_iFadesDown;             // 0x88: 1 fades down
    TFLOAT m_fPulseScale;           // 0x8C
    TINT m_iPulseGrowing;             // 0x90
    TINT m_iPulsing;             // 0x94: the second animation is running
    TINT m_iPulseStops;             // 0x98
    TFLOAT m_fPulseStopScale;           // 0x9C
    TFLOAT m_fPulseSpeed;           // 0xA0
    TFLOAT m_fPulseMax;           // 0xA4
    TFLOAT m_fPulseMin;           // 0xA8
    TFLOAT m_fRestScale;           // 0xAC
    AGUIFader *m_pOwner;    // 0xB0: the owner
};

// The counter at the end of two HUD elements (AHudCountIcon at 0xCC,
// AEndLevelScoreRow at 0xDC; 0x54 bytes): a number that runs up to its target with
// a sound. The class and its names are ours: both elements have the same six
// fields, and both constructors match only with the target set through a call
// that takes a TINT. It isn't a member of the elements, which would write out
// a copy of it with its constants.
struct AHudRollingCounter {
    void SetTarget(TINT a_iTarget) { m_fTarget = (TFLOAT)a_iTarget; }

    TFLOAT m_fTarget;         // 0x0
    TFLOAT m_fShown;          // 0x4
    TWCHAR m_awszText[0x20];  // 0x8
    class T2GUIFont *m_pFont; // 0x48
    TINT m_iSound;            // 0x4C: the sound's handle, -1 when none
    TINT m_iRunning;            // 0x50
};

// A player's row in the end-of-level column (0x130 bytes, vtable
// lbl_800A4F00): the player's name and character picture, and a counter
// with token and star pictures. The code is in game/AEndLevelScoreRow.cpp.
class AEndLevelScoreRow : public AGUIFader {
public:
    AEndLevelScoreRow(APlayerEntity *a_pPlayer, TFLOAT a_fScale, TINT a_iCount);
    virtual ~AEndLevelScoreRow();
    // Slot 1 (AEndLevelScoreRow::Tick).
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Slot 3: draws the children.
    virtual void Render();

    // Starts (1) or stops the front-end sound this element plays.
    void SetSound(TINT a_iOn);

    AGUIFadingText *m_pName; // 0xB4: the name
    T2GUIRectangle *m_pFrame; // 0xB8: a frame around the name and the rest
    AGUIFadingPicture *m_pCharacter; // 0xBC: the character picture
    T2GUIRectangle *m_pFrameAfterCharacter; // 0xC0: a frame after the picture
    T2GUIRectangle *m_pFrameAfterCounter; // 0xC4: a frame after the counter
    AGUIFadingText *m_pCounter; // 0xC8: the counter
    AGUIFadingPicture *m_pToken; // 0xCC: the token picture
    AGUIFadingPicture *m_pStar; // 0xD0: the star picture
    T2GUIRectangle *m_pFrameAfterStar; // 0xD4: a frame after the star
    APlayerEntity *m_pPlayer;  // 0xD8
    AHudRollingCounter m_oCounter; // 0xDC
};

#endif

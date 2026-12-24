#ifndef GAME_TUNK7F219FDC_H
#define GAME_TUNK7F219FDC_H

#include "game/T2GUIElement.h"

class APlayerEntity;
class TUnk7F20E4B0;
class TUnk7F20E260;
class T2GUIRectangle;

// The front-end element class that the vtable lbl_800A4F00 belongs to (its
// code is at the start of game/Unk7F21863C.cpp). Its base TUnk7F20DA24
// (code in game/TUnk7F20DA24.cpp) is a colour and alpha animation: it fades
// the colour from m_uiColourCurrent towards what Unk12 returns, and the
// alpha up or down by a speed. It adds slots 11 to 17.
class TUnk7F20DA24 : public T2GUIElement {
public:
    TUnk7F20DA24();
    virtual ~TUnk7F20DA24();
    // Slot 1 (fn_7F20DB18): steps the colour and alpha animations.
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
    void UpdateColourAnimation(TFLOAT a_fDeltaTime) __asm__("fn_7F20DCDC");
    void StartFade();
    void UpdatePulse(TFLOAT a_fDeltaTime);
    void StopPulse();
    void SetPulseScale(TFLOAT a_fScale);
    void SetPulseLimits(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC);
    void SetPulsing(TINT a_iUnk);

    TINT m_iUnk4C;             // 0x4C: the colour animation is running
    TINT m_iUnk50;             // 0x50: it loops
    TFLOAT m_fUnk54;           // 0x54: its speed
    TUINT32 m_uiUnk58;         // 0x58: the colour now
    TUINT32 m_uiUnk5C;         // 0x5C: the base colour
    TUINT32 m_uiUnk60;         // 0x60
    TFLOAT m_fUnk64;           // 0x64
    TFLOAT m_fUnk68;           // 0x68
    TINT m_iUnk6C;             // 0x6C
    TINT m_iUnk70;             // 0x70: 1 when the alpha is faded as well
    TFLOAT m_fUnk74;           // 0x74
    TINT m_iUnk78;             // 0x78: the alpha animation is running
    TFLOAT m_fUnk7C;           // 0x7C
    TFLOAT m_fUnk80;           // 0x80: its speed
    TFLOAT m_fUnk84;           // 0x84
    TINT m_iUnk88;             // 0x88: 1 fades down
    TFLOAT m_fUnk8C;           // 0x8C
    TINT m_iUnk90;             // 0x90
    TINT m_iUnk94;             // 0x94: the second animation is running
    TINT m_iUnk98;             // 0x98
    TFLOAT m_fUnk9C;           // 0x9C
    TFLOAT m_fUnkA0;           // 0xA0
    TFLOAT m_fUnkA4;           // 0xA4
    TFLOAT m_fUnkA8;           // 0xA8
    TFLOAT m_fUnkAC;           // 0xAC
    TUnk7F20DA24 *m_pUnkB0;    // 0xB0: the owner
};

// The counter at the end of two HUD elements (TUnk7F20E668 at 0xCC,
// TUnk7F219740 at 0xDC; 0x54 bytes): a number that runs up to its target with
// a sound. The class and its names are ours: both elements have the same six
// fields, and both constructors match only with the target set through a call
// that takes a TINT. It isn't a member of the elements, which would write out
// a copy of it with its constants.
struct TUnk7F20E668Counter {
    void SetTarget(TINT a_iTarget) { m_fTarget = (TFLOAT)a_iTarget; }

    TFLOAT m_fTarget;         // 0x0
    TFLOAT m_fShown;          // 0x4
    TWCHAR m_awszText[0x20];  // 0x8
    class T2GUIFont *m_pFont; // 0x48
    TINT m_iSound;            // 0x4C: the sound's handle, -1 when none
    TINT m_iUnk50;            // 0x50
};

// A player's row in the end-of-level column (0x130 bytes, vtable
// lbl_800A4F00): the player's name and character picture, and a counter
// with token and star pictures. The code is in game/Unk7F219740.cpp.
class TUnk7F219740 : public TUnk7F20DA24 {
public:
    TUnk7F219740(APlayerEntity *a_pPlayer, TFLOAT a_fScale, TINT a_iCount) __asm__("fn_7F219740");
    virtual ~TUnk7F219740();
    // Slot 1 (TUnk7F219740::Tick).
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Slot 3 (fn_7F21A4CC): draws the children.
    virtual void Render();

    // Starts (1) or stops the front-end sound this element plays.
    void SetSound(TINT a_iOn);

    TUnk7F20E4B0 *m_pUnkB4; // 0xB4: the name
    T2GUIRectangle *m_pUnkB8; // 0xB8: a frame around the name and the rest
    TUnk7F20E260 *m_pUnkBC; // 0xBC: the character picture
    T2GUIRectangle *m_pUnkC0; // 0xC0: a frame after the picture
    T2GUIRectangle *m_pUnkC4; // 0xC4: a frame after the counter
    TUnk7F20E4B0 *m_pUnkC8; // 0xC8: the counter
    TUnk7F20E260 *m_pUnkCC; // 0xCC: the token picture
    TUnk7F20E260 *m_pUnkD0; // 0xD0: the star picture
    T2GUIRectangle *m_pUnkD4; // 0xD4: a frame after the star
    APlayerEntity *m_pPlayer;  // 0xD8
    TUnk7F20E668Counter m_oCounter; // 0xDC
};

#endif

#ifndef GAME_AGUIANIMATEDPICTURE_H
#define GAME_AGUIANIMATEDPICTURE_H

#include "game/T2GUIElement.h"
#include "game/T2GUIRectangle.h"

class T2GUITextureSection;

// An animated picture (0xDC bytes, vtable _vt.19AGUIAnimatedPicture, code in
// game/AGUIAnimatedPicture.cpp): a menu element showing one of a_iNumFrames
// pictures at a time, the next one every a_fFrameTime seconds (the HUD's
// "zap1" to "zap3").
class AGUIAnimatedPicture : public AGUIMenuEntry {
public:
    AGUIAnimatedPicture(TINT a_iNumFrames, TFLOAT a_fFrameTime);
    virtual ~AGUIAnimatedPicture();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Highlights the picture (colour 0xFFFF8080) / puts it back (white).
    virtual void Highlight();
    virtual void Unhighlight();
    // Moves the animation on by a_fDeltaTime.
    virtual void UpdateEntry(TFLOAT a_fDeltaTime);

    // Sets the picture's size.
    void SetPictureSize(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Sets frame a_iIndex (frame 0 is shown at once).
    void SetFramePicture(TINT a_iIndex, T2GUITextureSection *a_pEntry);

    T2GUIRectangle m_oPicture;     // 0x58
    T2GUITextureSection **m_ppFrames;   // 0xC8
    TINT m_iNumFrames;           // 0xCC
    TINT m_iFrame;               // 0xD0: the next frame
    TFLOAT m_fFrameTime;         // 0xD4
    TFLOAT m_fTimeLeft;          // 0xD8
};

#endif

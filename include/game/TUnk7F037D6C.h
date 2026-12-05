#ifndef GAME_TUNK7F037D6C_H
#define GAME_TUNK7F037D6C_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F2AE5C0.h"

class TUnk7F2AECAC;

// An animated picture (0xDC bytes, vtable lbl_80049118, code in
// game/Unk7F037D6C.cpp): a menu element showing one of a_iNumFrames
// pictures at a time, the next one every a_fFrameTime seconds (the HUD's
// "zap1" to "zap3").
class TUnk7F037D6C : public TUnk7F038B90 {
public:
    TUnk7F037D6C(TINT a_iNumFrames, TFLOAT a_fFrameTime);
    virtual ~TUnk7F037D6C();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Highlights the picture (colour 0xFFFF8080) / puts it back (white).
    virtual void Unk11();
    virtual void Unk12();
    // Moves the animation on by a_fDeltaTime.
    virtual void Unk13(TFLOAT a_fDeltaTime);

    // Sets the picture's size.
    void Unk7F037E50(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Sets frame a_iIndex (frame 0 is shown at once).
    void Unk7F037E74(TINT a_iIndex, TUnk7F2AECAC *a_pEntry);

    TUnk7F2AE5C0 m_oPicture;     // 0x58
    TUnk7F2AECAC **m_ppFrames;   // 0xC8
    TINT m_iNumFrames;           // 0xCC
    TINT m_iFrame;               // 0xD0: the next frame
    TFLOAT m_fFrameTime;         // 0xD4
    TFLOAT m_fTimeLeft;          // 0xD8
};

#endif

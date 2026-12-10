#ifndef GAME_TUNK7F038C88_H
#define GAME_TUNK7F038C88_H

#include "game/TUnkGUIElement.h"
#include "game/TUnk7F2AE5C0.h"

class TUnk7F2AECAC;

// A menu picture (0xC8 bytes, vtable lbl_800494E0, code in
// game/Unk7F037D6C.cpp): the menu element base with a picture at 0x58,
// tinted 0xFFFF8080 while highlighted. Some headers (game/ACamera.h,
// src/game/AGameState.cpp) still declare stand-ins of it.
class TUnk7F038C88 : public TUnk7F038B90 {
public:
    TUnk7F038C88();
    virtual ~TUnk7F038C88();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Unk11();
    virtual void Unk12();

    void SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight);
    void SetSection(TUnk7F2AECAC *a_pSection);
    // Calls through it are virtual (the message box in game/TUnk7F215A70.cpp).
    TUnk7F2AE5C0 *GetPicture() TSTRIPPED;

    TUnk7F2AE5C0 m_oPicture; // 0x58
};

inline TUnk7F2AE5C0 *TUnk7F038C88::GetPicture()
{
    return &m_oPicture;
}

#endif

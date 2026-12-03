#ifndef GAME_TUNK7F2AE338_H
#define GAME_TUNK7F2AE338_H

#include "game/TUnkGUIElement.h"

// The GUI element made by fn_7F2AE338 (0x60 bytes). fn_7F2AE338 calls
// TUnkGUIElement's constructor (fn_7F2AC23C) and overwrites the vptr at 0x48,
// so this derives from TUnkGUIElement.
class TUnk7F2AE338 : public TUnkGUIElement {
public:
    TUnk7F2AE338();
    virtual ~TUnk7F2AE338();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual TBOOL Unk10(const TFLOAT *a_pfPoint);
    // Allocates a_iCount positions and a_iCount texture coordinates.
    void Unk7F2AE3F0(TINT a_iCount);
    void Unk7F1D6DC8();
    void Unk7F1D6ED8(TFLOAT *a_pfValue);

    void *m_pUnk4C;      // 0x4C: the picture's material
    TINT m_iUnk50;       // 0x50: how many points the arrays hold
    TFLOAT *m_pFloats54; // 0x54: positions (two floats each)
    TFLOAT *m_pFloats58; // 0x58: texture coordinates (two floats each)
    TINT m_iUnk5C;       // 0x5C: 1 once the size has been worked out
};

#endif

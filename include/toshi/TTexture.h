#ifndef TOSHI_TTEXTURE_H
#define TOSHI_TTEXTURE_H

// Placeholder for the texture TMaterial points to. The sys material's
// PreRender uploads it and reads two of its fields to pick a blend mode.
class TTexture {
public:
    void Unk7F2B4AC8(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_7F2B4AC8");

    TUINT8 m_aUnk00[0x70]; // 0x0
    TINT m_iUnk70;         // 0x70
    TINT m_iUnk74;         // 0x74
};

#endif

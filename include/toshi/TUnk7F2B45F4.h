#ifndef TOSHI_TUNK7F2B45F4_H
#define TOSHI_TUNK7F2B45F4_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "dolphin/gx.h"

// A texture-like 0xA4-byte object the GameCube renderer's dither tables use.
// The constructor fills in its format, size, mip levels and data pointer;
// the other methods configure, fill and release the data.
class TUnk7F2B45F4 {
public:
    GXTexObj m_aObj00[8]; // 0x0
    GXTexObj m_aObj20[8]; // 0x20

    TUnk7F2B45F4(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4, TUINT a_ui5,
                 void *a_pData, void *a_pUnk0, void *a_pUnk1);

    void Unk7F2B44F8(TINT a_iFlag);
    void Unk7F2B4AC8(TINT a_iUnk0, TINT a_iUnk1) __asm__("fn_7F2B4AC8"); // also TTexture.h
    void Unk7F2B4570();
    void Unk7F2B459C(TUINT a_ui0, TUINT a_ui1) __asm__("fn_7F2B459C"); // also TTexture.h
    void Unk7F2B45C8(TUINT a_ui0, TUINT a_ui1);
    void Unk7F2B484C();
    TUINT Unk7F2B499C(TINT a_uiFormat) const;
    void Unk7F2B4A44(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType);
    void Unk7F2B4B9C(TUINT a_ui0);
    void Unk7F2B4DB8();
    void Unk7F2B4F88();
    void Unk7F2B5044();
    void Unk7F2B5154();
    void Unk7F2B5278();
    void Unk7F2B5388();
    void *Unk7F2B54BC();
    void Unk7F2B5504(void *a_pOut);
    void Unk7F2B55F4();

    TUINT8 *m_pData;       // 0x40
    TUINT32 m_uiFlags;     // 0x44
    GXTexObj m_aObj48[3];  // 0x48
    GXTexObj m_aObj54[3];  // 0x54
    TUINT32 m_uiUnk60;     // 0x60
    void *m_pUnk64;        // 0x64
    void *m_pUnk68;        // 0x68
    TUINT16 m_uiUnk6C;     // 0x6C
    TUINT32 m_iUnk70;      // 0x70
    TUINT32 m_iUnk74;      // 0x74
    TUINT32 m_uiUnk78;     // 0x78
    TUINT32 m_uiUnk7C;     // 0x7C
    TUINT32 m_uiUnk80;     // 0x80
    TUINT32 m_uiUnk84;     // 0x84
    TUINT32 m_uiUnk88;     // 0x88
    TFLOAT m_fUnk8C;       // 0x8C
    TFLOAT m_fUnk90;       // 0x90
    TFLOAT m_fUnk94;       // 0x94
    union {
        TUINT32 m_uiUnk98;       // 0x98: the width and height packed
        TUINT16 m_auiSize98[2];  // 0x98: the width, 0x9A: the height
    };
    TUINT32 m_uiUnk9C;     // 0x9C
    TUINT32 m_uiSize;      // 0xA0
};

#endif

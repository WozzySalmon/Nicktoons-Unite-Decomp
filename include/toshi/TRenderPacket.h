#ifndef TOSHI_TRENDERPACKET_H
#define TOSHI_TRENDERPACKET_H

#include "toshi/TMatrix44.h"

// OpenBarnyard's TRenderPacket, with only what the sys shader's Render and
// the sys mesh's Render use: its mesh is at 0x8. The rest belongs to the
// renderer.
class ASysMesh;

class TRenderPacket {
public:
    void SetModelViewMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F2B36E4");

    TUINT8 m_aUnk00[0x8]; // 0x0
    ASysMesh *m_pMesh;    // 0x8
};

#endif

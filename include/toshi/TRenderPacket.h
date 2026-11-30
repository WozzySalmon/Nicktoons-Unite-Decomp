#ifndef TOSHI_TRENDERPACKET_H
#define TOSHI_TRENDERPACKET_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"

// OpenBarnyard's TRenderPacket, with only what the sys shader's Render and
// the sys mesh's Render use: its mesh is at 0x8. The rest belongs to the
// renderer.
class TMesh;
class AWorldMeshHAL;
class TMaterial;

class TRenderPacket {
public:
    void SetModelViewMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F2B36E4");

    TUINT8 m_aUnk00[0x8]; // 0x0
    TMesh *m_pMesh;       // 0x8
    TUINT8 m_aUnk0C[0x4]; // 0xC..0xF
    TMatrix44 m_oModelViewMatrix; // 0x10
    TUINT32 m_uiUnk50;    // 0x50
    TMaterial *m_pUnk54;  // 0x54
    TVector3 m_oUnk58;     // 0x58
    TUINT32 m_auiUnk64[3]; // 0x64
    TFLOAT m_fUnk70;      // 0x70
    TFLOAT m_fUnk74;      // 0x74
    TFLOAT m_fUnk78;      // 0x78
    TUINT8 m_auiUnk7C;    // 0x7C
};

#endif

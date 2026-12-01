#ifndef TOSHI_TRENDERPACKET_H
#define TOSHI_TRENDERPACKET_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "dolphin/gx.h"
#include "game/TUnk7F049C5C.h"

// OpenBarnyard's TRenderPacket: the mesh is at 0x8 and the model-view matrix
// at 0x10, with a four-byte pad at 0xC (as AWorldShaderHAL's layout shows).
class TMesh;
class AWorldMeshHAL;
class TMaterial;
class TRegMaterial;
class ASkinMeshHAL;

class TRenderPacket {
public:
    void SetModelViewMatrix(const TMatrix44 &a_rMatrix) __asm__("fn_7F2B36E4");

    TUINT8 m_aUnk00[0x8]; // 0x0
    TMesh *m_pMesh;       // 0x8
    TUINT8 m_aUnk0C[0x4]; // 0xC..0xF
    TMatrix44 m_oModelViewMatrix; // 0x10
    TUINT32 m_uiUnk50;    // 0x50: flags (world) / skeleton pointer (skin)
    TMaterial *m_pUnk54;  // 0x54
    TVector3 m_oUnk58;     // 0x58: ambient/skin colour
    TFLOAT m_afUnk64[3];  // 0x64: the renderer's light colour, first row
    TFLOAT m_fUnk70;      // 0x70
    TFLOAT m_fUnk74;      // 0x74
    TFLOAT m_fUnk78;      // 0x78
    TUINT8 m_auiUnk7C;    // 0x7C: a single alpha byte (stb/lbz in both users)
    TRegMaterial *m_pRegMaterial; // 0x80
    TINT32 m_aiUnk84[0xA]; // 0x84..0xAB
    TUINT8 m_aUnkAC[0x2]; // 0xAC..0xAD
    TUINT8 m_aUnkAE[0x2]; // 0xAE..0xAF
    ASkinMeshHAL *m_pSkinMesh; // 0xB0
    TUnk7F049C5CBone *m_pBones; // 0xB4
    TUnk7F049C5CTex *m_pSkin;   // 0xB8
};

#endif

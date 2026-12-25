#ifndef TOSHI_TRENDERPACKET_H
#define TOSHI_TRENDERPACKET_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "dolphin/gx.h"

// OpenBarnyard's TRenderPacket (0x80 bytes: TOrderTable allocates them in an
// array). The mesh is at 0x8 and the model-view matrix at 0x10, with a
// four-byte pad at 0xC (as AWorldShaderHAL's layout shows).
class TMesh;
class AWorldMeshHAL;
class TMaterial;

class TRenderPacket {
public:
    // Out of line, in src/toshi/TOrderTable.cpp, with these setters.
    ~TRenderPacket();
    // Returns the previous next packet.
    TRenderPacket *SetNextPacket(TRenderPacket *a_pNextPacket);
    void SetMesh(TMesh *a_pMesh);
    void SetModelViewMatrix(const TMatrix44 &a_rMatrix);

    TRenderPacket *GetNextPacket() const { return m_pNextPacket; }
    TMesh *GetMesh() const { return m_pMesh; }

    void SetAmbientColour(const TVector3 &a_rcColour) { m_oAmbientColour = a_rcColour; }
    void SetLightColour(const TVector3 &a_rcColour) { m_oLightColour = a_rcColour; }
    void SetLightDirection(const TVector3 &a_rcDirection) { m_oLightDirection = a_rcDirection; }
    void SetAlpha(TFLOAT a_fAlpha) { m_ucAlpha = (TUINT8)(a_fAlpha * 255.0f); }

    TRenderPacket *m_pNextPacket; // 0x0
    TUINT8 m_aUnk04[0x4]; // 0x4
    TMesh *m_pMesh;       // 0x8
    TUINT8 m_aUnk0C[0x4]; // 0xC..0xF
    TMatrix44 m_oModelViewMatrix; // 0x10
    TUINT32 m_uiSkeletonInstance;    // 0x50: the context's skeleton instance (world and skin meshes)
    TMaterial *m_pMaterial;  // 0x54
    TVector3 m_oAmbientColour;     // 0x58: ambient/skin colour
    TVector3 m_oLightColour;    // 0x64: the renderer's light colour, first row
    TVector3 m_oLightDirection;    // 0x70: the light direction's first row (effects meshes)
    TUINT8 m_ucAlpha;    // 0x7C: a single alpha byte (stb/lbz in both users)
};

#endif

#ifndef GAME_ALINESHADERHAL_H
#define GAME_ALINESHADERHAL_H

#include "game/ALineShader.h"

// The GameCube/HAL line shader, its material and its mesh (the same three
// classes as in OpenBarnyard's DX8 port). The code is in
// src/game/ALineShaderHAL.cpp. The own functions that do nothing keep their
// addresses' names; OnDestroy, Create, StartFlush, EndFlush, Render,
// CreateMaterial, CreateMesh, AddLines, AddLineDirect and AddTriangle are
// the parents' slots.
class ALineShaderHAL : public ALineShader {
    TDECLARE_CLASS();

public:
    ALineShaderHAL();
    virtual ~ALineShaderHAL() {}

    // The empty overrides are inline in the original, written out after the
    // static initialiser and this class's destructor (see below).
    virtual void StartFlush() __asm__("fn_7F04D0E0");
    virtual void EndFlush() __asm__("fn_7F04D0E4");
    virtual void AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour) __asm__("fn_7F04D0E8");
    virtual void AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                          const TUINT32 *a_pEndColours, TINT a_iNumLines) __asm__("fn_7F04D0EC");

    virtual void OnDestroy() __asm__("fn_7F04CDC4");
    virtual TBOOL Create() __asm__("fn_7F04CD94");
    virtual void Render(void *a_pRenderPacket) __asm__("fn_7F04CDEC");
    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) __asm__("fn_7F04CDE4");
    virtual TMesh *CreateMesh(const TCHAR *a_szName) __asm__("fn_7F04CDF0");
    virtual void AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                               TUINT32 a_uiEndColour) __asm__("fn_7F04CDF8");
};

// Written in this order to match the original's function order after its
// static initialiser (the shader's destructor, then these four, then the
// material's and the mesh's destructors).
inline void ALineShaderHAL::StartFlush() {}
inline void ALineShaderHAL::EndFlush() {}
inline void ALineShaderHAL::AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour) {}
inline void ALineShaderHAL::AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                                     const TUINT32 *a_pEndColours, TINT a_iNumLines) {}

class ALineMaterialHAL : public ALineMaterial {
    TDECLARE_CLASS();
};

class ALineMeshHAL : public ALineMesh {
    TDECLARE_CLASS();
};

#endif

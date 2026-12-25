#ifndef GAME_AWORLDMESHDATA_H
#define GAME_AWORLDMESHDATA_H

#include "toshi/Defines.h"
#include "toshi/TRenderContext.h"

// The model data a world mesh gets in AWorldMeshHAL::Create, with only the
// fields the mesh and the shader read. Its implementation is in another unit.
class AWorldMeshData {
public:
    TSphere m_oSphere;         // 0x0: the cull sphere
    const void *m_apVertexArrays[4]; // 0x10
    void *m_pCacheStart;        // 0x20: flushed with the cache
    TUINT32 m_uiCacheSize;     // 0x24: its size
    const TCHAR *m_szMaterial; // 0x28: its material's name
    TUINT8 m_aUnk2C[4];    // 0x2C
    TUINT8 m_auiArrayStrides[4];  // 0x30
};

#endif

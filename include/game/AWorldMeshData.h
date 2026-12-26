#ifndef GAME_AWORLDMESHDATA_H
#define GAME_AWORLDMESHDATA_H

#include "toshi/Defines.h"
#include "toshi/TRenderContext.h"

// The model data a world mesh gets in AWorldMeshHAL::Create, with only the
// fields the mesh and the shader read. Its implementation is in another unit.
class AWorldMeshData {
public:
    TSphere m_oSphere;         // 0x0: the cull sphere
    const void *m_pPositions;  // 0x10
    const void *m_pTexCoords;  // 0x14
    const void *m_pColours;    // 0x18
    void *m_pUnused1C;         // 0x1C: not read; null in every model
    void *m_pDisplayList;      // 0x20
    TUINT32 m_uiDisplayListSize; // 0x24
    const TCHAR *m_szMaterial; // 0x28: its material's name
    TUINT32 m_uiNumVertices;   // 0x2C: how many the display list draws; not read
    TUINT8 m_uiPositionFraction; // 0x30
    TUINT8 m_uiPositionType;   // 0x31: GXSetVtxDesc's
    TUINT8 m_uiColourType;     // 0x32
    TUINT8 m_uiTexCoordType;   // 0x33
};

#endif

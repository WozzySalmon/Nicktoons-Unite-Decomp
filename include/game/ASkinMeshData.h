#ifndef GAME_ASKINMESHDATA_H
#define GAME_ASKINMESHDATA_H

#include "toshi/TMatrix44.h"
#include "toshi/Defines.h"

// A part of a skinned mesh that uses at most ten bones (0x18 bytes): a
// display list and the matrices it needs.
class ASkinSubMesh {
public:
    // Loads the position and normal matrix of each bone in m_auiBones, then
    // draws the display list.
    void Render();
    void *m_pDisplayList;       // 0x0
    TUINT m_uiDisplayListSize;  // 0x4
    TUINT32 m_uiNumVertices;    // 0x8: how many the display list draws; not read
    TUINT8 m_auiBones[0xA];     // 0xC..0x15: 0xFF ends the list
};

// Objects read by ASkinShaderHAL::Render (ASkinShaderHAL::Render). Their code is in
// other units; these hold only the fields that function uses.

class ABoneWeights {
public:
    TUINT8 m_uiNumBones;   // 0x0
    TUINT8 m_auiBones[3];  // 0x1..0x3
    TFLOAT m_afWeights[3]; // 0x4..0xF
};

class ABoneWeightTable {
public:
    TUINT16 m_uiUnk00;     // 0x0
    TINT16 m_iCount;       // 0x2
    ABoneWeights *m_pEntries; // 0x4
};

class ASkinMeshData {
public:
    const void *m_iPositions;  // 0x0: stream 0
    const void *m_iNormals;  // 0x4: stream 1
    const void *m_iUVs;  // 0x8: stream 2
    ASkinSubMesh *m_pSubMeshes; // 0xC
    TINT m_iNumSubMeshes;         // 0x10
    const TCHAR *m_szMaterial;  // 0x14: its material's name
    ABoneWeightTable *m_pTable; // 0x18
    TUINT8 m_bPositionFraction;       // 0x1C
    TUINT8 m_bPositionStride;       // 0x1D
    TUINT8 m_bNormalStride;       // 0x1E
    TUINT8 m_bUVStride;       // 0x1F
    ASkinMeshData *m_pUnk20; // 0x20
};

#endif

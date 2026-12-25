#ifndef GAME_AFXMESHDATA_H
#define GAME_AFXMESHDATA_H

#include "game/ADisplayListNode.h"

struct AFXMeshData {
    TINT m_iPositions;
    TINT m_iColours;
    TINT m_iUVs;
    TINT m_iNormals;
    ADisplayListNode *m_pNodes; // 0x10
    TINT m_iCount;          // 0x14
    const TCHAR *m_szMaterial; // 0x18: its material's name
    TUINT8 m_iPositionFraction;        // 0x1C
    TUINT8 m_iPositionStride;        // 0x1D
    TUINT8 m_iColourStride;        // 0x1E
    TUINT8 m_iUVStride;        // 0x1F
    TUINT8 m_iNormalStride;        // 0x20
};

#endif

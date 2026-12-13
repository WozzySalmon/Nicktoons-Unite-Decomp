#ifndef GAME_ASPRITEMESH_H
#define GAME_ASPRITEMESH_H

#include "toshi/TMesh.h"
#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TIndexPoolResourceInterface.h"

// What Lock fills in (OpenToshi's ASpriteMeshLockBuffer): the vertex streams
// and the index buffer of the shader's current mesh.
struct ASpriteMeshLockBuffer {
    // Inline (as in OpenToshi): the shader's constructor builds it in place.
    ASpriteMeshLockBuffer()
    {
        oVertices.uiNumStreams = 0;
        oVertices.uiOffset = 0;
        TUINT8 **pStream = oVertices.apStreams;
        for (TINT i = 0; i < 8; i++)
            *pStream++ = TNULL;
        oIndices.pBuffer = TNULL;
        oIndices.uiOffset = 0;
    }

    TVertexPoolResourceInterface::LockBuffer oVertices; // 0x0
    TIndexPoolResourceInterface::LockBuffer oIndices;   // 0x28
};

// The sprite mesh (0x20 bytes) from game/Unk7F04A5A8.cpp. It is one mesh of
// the shader's pool; its pools stay in the shader's lock buffer. TMesh's
// slots are in toshi/TMesh.h; Create, Lock and Unlock are OpenToshi's.
class ASpriteMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ASpriteMesh();
    virtual ~ASpriteMesh();

    virtual TBOOL Validate();
    virtual void Invalidate();

    virtual TBOOL Create(TUINT32 a_uiFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices) = 0;
    virtual TBOOL Lock(void *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);

    TUINT32 m_iUnk10;                              // 0x10
    TUINT16 m_uiNumVertices;                       // 0x14
    TUINT16 m_uiNumIndices;                        // 0x16
    TVertexPoolResourceInterface *m_pVertexPool;   // 0x18
    TIndexPoolResourceInterface *m_pIndexPool;     // 0x1C
};

#endif

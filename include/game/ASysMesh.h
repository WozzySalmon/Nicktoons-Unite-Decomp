#ifndef GAME_ASYSMESH_H
#define GAME_ASYSMESH_H

#include "toshi/TMesh.h"
#include "toshi/TString8.h"
#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TIndexPoolResourceInterface.h"

// The mesh of ASysShader (0x34 bytes), as in OpenBarnyard: a vertex pool and
// an index pool from the renderer's system factories. The new functions
// keep their addresses' names (the names are OpenBarnyard's). The code is
// in src/game/ASysShader.cpp.
class ASysMesh : public TMesh {
    TDECLARE_CLASS();

public:
    // CreatePools' flags: they pick the pools' flags. FLAGS_LOCKED is set
    // between Lock and Unlock.
    typedef TUINT32 FLAGS;
    enum {
        FLAGS_VERTICES_STATIC = 0x1,
        FLAGS_VERTICES_DYNAMIC = 0x2,
        FLAGS_VERTICES_DYNAMIC_APPEND = 0x4,
        FLAGS_INDICES_STATIC = 0x8,
        FLAGS_INDICES_DYNAMIC = 0x10,
        FLAGS_INDICES_DYNAMIC_APPEND = 0x20,
        FLAGS_INDICES_TRISTRIP = 0x40,
        FLAGS_LOCKED = 0x8000,
    };

    struct LockBuffer {
        // Inline: clears both locks (the particle manager's batches and
        // the sky dome's fill build one).
        LockBuffer()
        {
            VertexLock.uiNumStreams = 0;
            VertexLock.uiOffset = 0;
            TUINT8 **pStream = VertexLock.apStreams;
            for (TINT i = 0; i < 8; i++)
                *pStream++ = TNULL;
            IndexLock.pBuffer = TNULL;
            IndexLock.uiOffset = 0;
        }

        TVertexPoolResourceInterface::LockBuffer VertexLock; // 0x0
        TIndexPoolResourceInterface::LockBuffer IndexLock;   // 0x28
    };

    ASysMesh();
    virtual ~ASysMesh();

    virtual TBOOL Validate();
    virtual void Invalidate();

    virtual TBOOL CreatePools(FLAGS a_eFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices);
    virtual TBOOL Create(void *a_pUnk, const TCHAR *a_szSomeString);
    virtual TBOOL Lock(LockBuffer &a_rLockBuffer);
    // 0xFFFF keeps a pool's current count.
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);
    virtual TVertexPoolResourceInterface *GetVertexPool();
    virtual TIndexPoolResourceInterface *GetIndexPool();
    virtual void SetZBias(TINT a_iZBias) = 0;

    TBOOL CreateResource();
    void DestroyResources();
    // Validate calls it when the mesh has a string (Create); it only
    // returns TTRUE. Not in OpenBarnyard.
    TBOOL Unk7F0471F4();

    FLAGS m_uiFlags;                             // 0x10
    TUINT16 m_uiMaxVertices;                     // 0x14
    TUINT16 m_uiMaxIndices;                      // 0x16
    TString8 m_SomeString;                       // 0x18
    TVertexPoolResourceInterface *m_pVertexPool; // 0x24
    TIndexPoolResourceInterface *m_pIndexPool;   // 0x28
    TBOOL m_bFlag1;                              // 0x2C
    TBOOL m_bFlag2;                              // 0x30
};

#endif

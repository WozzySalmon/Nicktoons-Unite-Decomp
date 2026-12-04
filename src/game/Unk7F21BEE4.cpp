// Unit 0x7F21BEE4-0x7F21C30C: the particle batch (TUnk7F221854Batch), a
// locked ASysMesh that the particle code fills with quads.
#include <new>
#include "game/TUnk7F221854Batch.h"

void TUnk7F221854Batch::Unk7F21BEE4(ASysMesh *a_pMesh, TMaterial *a_pMaterial)
{
    m_pMesh = a_pMesh;
    a_pMesh->Lock(m_oLockBuffer);
    TUINT8 **apStreams = m_oLockBuffer.VertexLock.apStreams;
    m_uiNumVertices = 0;
    m_uiNumIndices = 0;
    m_pIndices = (TUnk7F221854Index *)m_oLockBuffer.IndexLock.pBuffer;
    m_pPositions = (TVector3 *)apStreams[0];
    m_pColours = (TUINT *)apStreams[1];
    m_pUVs = (TVector2 *)apStreams[2];
    m_pMesh->m_pMaterial = a_pMaterial;
}

void TUnk7F221854Batch::Unk7F21BF6C(TUINT a_uiNumVertices, TUINT a_uiNumIndices)
{
    m_pIndices += a_uiNumIndices;
    m_pPositions += a_uiNumVertices;
    m_pColours += a_uiNumVertices;
    m_pUVs += a_uiNumVertices;
    TUINT uiNumVertices = m_uiNumVertices + a_uiNumVertices;
    TUINT uiNumIndices = m_uiNumIndices + a_uiNumIndices;
    m_uiNumVertices = uiNumVertices;
    m_uiNumIndices = uiNumIndices;

    if (uiNumVertices >= m_pMesh->m_uiMaxVertices || uiNumIndices >= m_pMesh->m_uiMaxIndices) {
        m_pMesh->Unlock(uiNumVertices, uiNumIndices);
        m_pMesh->Validate();
        m_pMesh->Render();
        m_pMesh = TNULL;
        m_uiNumVertices = 0;
        m_uiNumIndices = 0;
        m_pIndices = TNULL;
        m_pPositions = TNULL;
        m_pColours = TNULL;
        m_pUVs = TNULL;
    }
}

void TUnk7F221854Batch::Unk7F21C080()
{
    if (m_pMesh) {
        m_pMesh->Unlock(m_uiNumVertices, m_uiNumIndices);
        m_pMesh->Validate();
        m_pMesh->Render();
        m_pMesh = TNULL;
        m_uiNumVertices = 0;
        m_uiNumIndices = 0;
        m_pIndices = TNULL;
        m_pPositions = TNULL;
        m_pColours = TNULL;
        m_pUVs = TNULL;
    }
}

TUINT16 TUnk7F221854Batch::Unk7F21C12C(TUINT a_uiQuads)
{
    TINT iIndex = 0;
    TUINT uiVertex = 0;
    for (TUINT i = 0; i < a_uiQuads; i++) {
        SetIndex(iIndex++, uiVertex);
        SetIndex(iIndex++, uiVertex++);
        SetIndex(iIndex++, uiVertex++);
        SetIndex(iIndex++, uiVertex++);
        SetIndex(iIndex++, uiVertex);
        SetIndex(iIndex++, uiVertex++);
    }
    return a_uiQuads * 6;
}

// Unit 0x7F21BEE4-0x7F21C30C: the particle batch (AParticleQuadBatch), a
// locked ASysMesh that the particle code fills with quads.
#include <new>
#include "game/AParticleQuadBatch.h"

void AParticleQuadBatch::Begin(ASysMesh *a_pMesh, TMaterial *a_pMaterial)
{
    m_pMesh = a_pMesh;
    a_pMesh->Lock(m_oLockBuffer);
    TUINT8 **apStreams = m_oLockBuffer.VertexLock.apStreams;
    m_uiNumVertices = 0;
    m_uiNumIndices = 0;
    m_pIndices = (AParticleQuadIndex *)m_oLockBuffer.IndexLock.pBuffer;
    m_pPositions = (TVector3 *)apStreams[0];
    m_pColours = (TUINT *)apStreams[1];
    m_pUVs = (TVector2 *)apStreams[2];
    m_pMesh->m_pMaterial = a_pMaterial;
}

void AParticleQuadBatch::Advance(TUINT a_uiNumVertices, TUINT a_uiNumIndices)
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

void AParticleQuadBatch::End()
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

TUINT16 AParticleQuadBatch::WriteQuadIndices(TUINT a_uiQuads)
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

// The rest of the file's .rodata (int-to-float doubles, 1.0f, 28.0f, 1.0f,
// an unsigned int-to-float double with 16384.0f and 2^-14, and one more
// int-to-float double) belongs to functions the linker removed (no code
// references it). These stand-ins give the same constants in that order.
TFLOAT AParticleQuadBatch_Stripped1(TINT a_iValue) TSTRIPPED;
TFLOAT AParticleQuadBatch_Stripped1(TINT a_iValue)
{
    return a_iValue;
}

TFLOAT AParticleQuadBatch_Stripped2(TINT a_iValue) TSTRIPPED;
TFLOAT AParticleQuadBatch_Stripped2(TINT a_iValue)
{
    return a_iValue + 1.0f;
}

TFLOAT AParticleQuadBatch_Stripped3(TINT a_iValue) TSTRIPPED;
TFLOAT AParticleQuadBatch_Stripped3(TINT a_iValue)
{
    return a_iValue + 28.0f;
}

TFLOAT AParticleQuadBatch_Stripped4(TINT a_iValue, TUINT a_uiValue) TSTRIPPED;
TFLOAT AParticleQuadBatch_Stripped4(TINT a_iValue, TUINT a_uiValue)
{
    return (a_iValue + 1.0f) * (a_uiValue + 16384.0f) * 6.103515625e-05f;
}

TFLOAT AParticleQuadBatch_Stripped5(TINT a_iValue) TSTRIPPED;
TFLOAT AParticleQuadBatch_Stripped5(TINT a_iValue)
{
    return a_iValue;
}

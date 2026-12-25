#ifndef GAME_APARTICLEQUADBATCH_H
#define GAME_APARTICLEQUADBATCH_H

#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "game/ASysMesh.h"
#include "toshi/TNodeList.h"

// The current view (the pointer g_pParticleManagerView): its clip planes and the four
// corner offsets the particle quads are built from.
struct AParticleViewInfo {
    TUINT8 m_aUnk00[0x80];        // 0x0
    TVector4 m_aPlanes[6];        // 0x80
    TUINT m_uiPlaneCount;         // 0xE0
    TUINT8 m_aUnkE4[0xC];         // 0xE4
    TVector4 m_aCorners[4];       // 0xF0: quad corners 0, 2, 1, 3
};
extern AParticleViewInfo *g_pParticleView __asm__("g_pParticleManagerView");

// One index of the batch's mesh: the position, colour and UV indices of a
// vertex (all the same).
struct AParticleQuadIndex {
    TUINT16 m_uiPosition; // 0x0
    TUINT16 m_uiColour;   // 0x2
    TUINT16 m_uiUV;       // 0x4
    // The setters take TUINT16, so an index that is only a load (vertex 0
    // of the batch) is read as the low half of the count (lhz).
    void SetColour(TUINT16 a_uiIndex) { m_uiColour = a_uiIndex; }
    void SetPosition(TUINT16 a_uiIndex) { m_uiPosition = a_uiIndex; }
    void SetUV(TUINT16 a_uiIndex) { m_uiUV = a_uiIndex; }
};

// A block of quad vertices in a locked ASysMesh (OpenBarnyard's particle mesh
// lock), handed out by AParticleManager::GetBatch, filled in and handed back with
// AParticleQuadBatch::Advance. Four vertices per quad. The code is in game/AParticleQuadBatch.cpp.
// The particle manager's material entries (AParticleMaterialNode) hold one at 0x18;
// it starts as an unlinked list node with everything else cleared.
struct AParticleQuadBatch : public TNodeList<AParticleQuadBatch>::TNode {
    AParticleQuadBatch()
        : m_pMesh(TNULL), m_uiNumVertices(0), m_uiNumIndices(0), m_pIndices(TNULL), m_pPositions(TNULL),
          m_pColours(TNULL), m_pUVs(TNULL)
    {
    }

    // Locks a_pMesh and starts writing at its first vertex and index.
    void Begin(ASysMesh *a_pMesh, TMaterial *a_pMaterial);
    // Moves past a_uiNumVertices vertices and a_uiNumIndices indices; when
    // the mesh is full, unlocks, validates and renders it.
    void Advance(TUINT a_uiNumVertices, TUINT a_uiNumIndices);
    // Unlocks, validates and renders the mesh, if one is locked.
    void End();
    // Writes the indices of a_uiQuads quads (six each: a strip with the
    // first and last vertex doubled) and returns how many it wrote.
    TUINT16 WriteQuadIndices(TUINT a_uiQuads);

    // Sets vertex a_iVertex's colour (the particle writers only match with
    // the writes in an inline; the name is a guess).
    void SetColour(TINT a_iVertex, TUINT32 a_uiColour) { m_pColours[a_iVertex] = a_uiColour; }
    // Vertex a_iVertex's texture coordinates (the name is a guess).
    TVector2 &GetUV(TINT a_iVertex) { return m_pUVs[a_iVertex]; }
    // How many vertices a_iQuads quads take (the name is a guess).
    static TUINT16 GetQuadVertices(TINT a_iQuads) { return a_iQuads * 4; }
    // How many vertices still fit in the mesh (the name is a guess).
    TUINT GetFreeVertices() const { return m_pMesh->m_uiMaxVertices - m_uiNumVertices; }
    // TTRUE while a mesh is locked.
    TBOOL HasMesh() const { return m_pMesh != TNULL; }
    // The mesh index of vertex a_uiVertex of this batch.
    TUINT GetMeshVertex(TUINT16 a_uiVertex) const { return a_uiVertex + m_uiNumVertices; }
    // Points index a_iIndex at vertex a_uiVertex of this batch.
    void SetIndex(TINT a_iIndex, TUINT a_uiVertex)
    {
        m_pIndices[a_iIndex].SetColour(GetMeshVertex(a_uiVertex));
        m_pIndices[a_iIndex].SetPosition(GetMeshVertex(a_uiVertex));
        m_pIndices[a_iIndex].SetUV(GetMeshVertex(a_uiVertex));
    }
    // The same with a 16-bit vertex number (ARibbonParticles's strip): with
    // SetIndex's TUINT the number is cut to 16 bits again at every use, and
    // WriteQuadIndices needs that one. The name is a guess.
    void SetStripIndex(TINT a_iIndex, TUINT16 a_uiVertex)
    {
        m_pIndices[a_iIndex].SetColour(GetMeshVertex(a_uiVertex));
        m_pIndices[a_iIndex].SetPosition(GetMeshVertex(a_uiVertex));
        m_pIndices[a_iIndex].SetUV(GetMeshVertex(a_uiVertex));
    }

    ASysMesh *m_pMesh;                 // 0xC
    TUINT m_uiNumVertices;             // 0x10
    TUINT m_uiNumIndices;              // 0x14
    ASysMesh::LockBuffer m_oLockBuffer; // 0x18
    AParticleQuadIndex *m_pIndices;     // 0x48
    TVector3 *m_pPositions;            // 0x4C: four vertices per quad
    TUINT *m_pColours;                 // 0x50
    TVector2 *m_pUVs;                  // 0x54
};
// The particle manager's AParticleManager::GetBatch (the view is the
// manager): the arguments are the fewest vertices a fresh mesh must hold,
// the vertices wanted and the effect's material.
AParticleQuadBatch *GetBatch(AParticleViewInfo *a_pView, TUINT a_uiBytes, TINT a_iSize, TINT a_iUnk) __asm__("GetBatch__16AParticleManagerUiUiP21AParticleMaterialView");

#endif

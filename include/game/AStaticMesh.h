#ifndef GAME_ASTATICMESH_H
#define GAME_ASTATICMESH_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class TQuaternion;
class AModelInstance;
class TMatrix44;

// The 0x10-byte record at AStaticMesh+0x8. Its four words are copied into
// the stack vector in ANTWorldEntityStaticMesh's slot 20.
class ATranslationRecord {
public:
    TVector4 m_vPosition; // 0x00
};

// The 0x30-byte object at ANTWorldEntityStaticMesh's 0xD0. Its constructor
// (AStaticMesh::AStaticMesh) takes the two owner vectors the mesh passes it and zeroes
// the pointer at 0x2C. Only the members this unit reads are named, from
// their offsets; the code is in src/game/AStaticMesh.cpp.
class AStaticMesh {
public:
    AStaticMesh(TQuaternion *a_pRotation, void *a_pTranslation);
    // The two setters APropGlowStatic calls on the object at 0xD0.
    void SetUpMeshOpacity(TFLOAT a_fValue);
    void SetMeshOpacity(TFLOAT a_fValue);
    void GetBoneMatrix(TINT a_iBone, TMatrix44 &a_rOut);

    // APickupSolid checks the pointer at 0x2C three times before writing
    // m_fOpacity; the original calls this inline helper on each occasion.
    TBOOL HasModelInstance() const
    {
        TBOOL bFlag = TTRUE;
        if (m_pModelInstance == TNULL)
            bFlag = TFALSE;
        return bFlag;
    }

    AModelInstance *GetModel() const { return m_pModelInstance; }

    void *m_pUnk0;         // 0x00: the object itself (set by AStaticMesh::AStaticMesh)
    TQuaternion *m_pRotation;         // 0x04: the entity's rotation
    ATranslationRecord *m_pTranslation; // 0x08: the entity's translation as a vector record
    TUINT8 m_aUnk0C[0x4];  // 0x0C
    TVector4 m_vScale; // 0x10 (0xE0 in the entity): the scale
    TINT m_iVisible;         // 0x20 (0xF0 in the entity)
    TINT m_iVisibility;         // 0x24 (0xF4 in the entity): the static mesh's visibility state
    TFLOAT m_fOpacity;       // 0x28 (0xF8 in the entity)
    AModelInstance *m_pModelInstance; // 0x2C: the model instance
};

#endif

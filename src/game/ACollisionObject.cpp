// Unit 0x7F068444-0x7F069444: the collision object (ACollisionObject).
#include <new>
#include "game/AAINetwork.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "game/ASkinShader.h"
#include "game/ANTEntityManager.h"
#include "game/ASSeqController.h"
#include "game/AEnemyManager.h"
#include "game/AProjectileManager.h"
#include "game/ALevelPieceManager.h"
#include "game/APlayerManager.h"
#include "game/AEffectManagers.h"
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ATerrainInterface.h"
#include "toshi/TRenderInterface.h"
#include "game/ALevelWorld.h"
#include "game/ACollisionObject.h"
#include "game/AEntityParamList.h"
#include "game/AEntityParams.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPlane.h"
#include "toshi/TPString8Static.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"

// The mesh a_i of the list's set, with the offset first in the address
// as the original has it.
#define MESH(a_i) (*(ACollisionModelView **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


extern const TFLOAT lbl_80050090[];
extern const TFLOAT g_fEpsilon;
extern const TFLOAT lbl_80050088[];
extern const TFLOAT lbl_8005008C[];
extern const TFLOAT lbl_80050420[];
void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);

ACollisionObject::ACollisionObject(TObject *a_pOwner, TINT a_iUnk)
{
    m_vCentre = TVector4::VEC_ZERO;
    m_vHalfSize = TVector4::VEC_ZERO;
    m_iFlags = a_iUnk;
    m_pOwner = a_pOwner;
    m_pList = TNULL;
    if (a_pOwner->IsA(&ATerrainSection::ms_oClass) || m_pOwner->IsA(&ACameraCollisionEdge::ms_oClass)) {
        m_iOwnerKind = 0;
    } else if (m_pOwner->IsA(&ANTCharEntity::ms_oClass)) {
        m_iOwnerKind = 2;
    } else {
        TBOOL bWorld = m_pOwner->IsA(&ANTWorldEntity::ms_oClass);
        if (bWorld)
            m_iOwnerKind = 1;
        else
            m_iOwnerKind = bWorld;
    }
}

ACollisionObject::~ACollisionObject() {}

// The box swept against the world: a plain box test, or the list's meshes
// when the entity has a list. The argument names are those of the header
// (APickup2's call); the box test reads the 2nd as the half size and the 5th
// as the normal output.
TINT ACollisionObject::CollideSweptBox(const TVector4 &a_rEnd, void *a_pUnk, const TVector4 &a_rDirection,
                               const TFLOAT *a_pDistance, const TVector4 &a_rVelocity, TFLOAT a_fUnk,
                               TINT *a_piOut, TINT a_iUnk, TINT a_iStack)
{
    TINT iResult;
    if (m_pList == TNULL) {
        iResult = TMath::SweptAABBVsAABB(a_rEnd, *(const TVector4 *)a_pUnk, a_rDirection, m_vCentre, m_vHalfSize,
                                         *(TFLOAT *)a_pDistance, 0.0f, (TVector4 *)&a_rVelocity);
    } else {
        iResult = m_pList->CollideSweptBox((TINT)&a_rEnd, (TINT)a_pUnk, (TINT)&a_rDirection, (TINT)a_pDistance,
                                       (TINT)&a_rVelocity, a_fUnk, (TINT)a_piOut, a_iUnk, a_iStack);
    }
    return iResult;
}

TBOOL ACollisionObject::CollideRay(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pList == TNULL)
        bResult = TMath::RayVsAABB(a_rOrigin, a_rDirection, m_vCentre, m_vHalfSize, a_rDistance);
    else
        bResult = m_pList->CollideRay((TINT)&a_rOrigin, (TINT)&a_rDirection, (TINT)&a_rDistance, a_iUnk);
    return bResult;
}


TBOOL ACollisionObject::CollideRay(const TVector4 &a_rOrigin, const TVector4 &a_rDirection, TFLOAT &a_rDistance,
                                void *a_pHits, TINT a_iUnk)
{
    TBOOL bResult;
    if (m_pList != TNULL) {
        bResult = m_pList->CollideRay((TINT)&a_rOrigin, (TINT)&a_rDirection, (TINT)&a_rDistance, (TINT)a_pHits, a_iUnk);
        if (bResult && (TUINT)(m_iOwnerKind - 1) <= 1)
            ((ACollisionHitList *)a_pHits)->Back()->m_iEntity = (TINT)(ANTWorldEntity *)m_pOwner;
    } else {
        bResult = TMath::RayVsAABB(a_rOrigin, a_rDirection, m_vCentre, m_vHalfSize, a_rDistance);
        if (bResult && (TUINT)(m_iOwnerKind - 1) <= 1)
            ((ACollisionHitList *)a_pHits)->PushBack()->m_iEntity = (TINT)(ANTWorldEntity *)m_pOwner;
    }
    return bResult;
}

// Copies a plane's normal into a_rOut with w 1.0f. Through the reference,
// the 1.0f loads after x and before y and z, as in the original (a direct
// a_pOut->Set(...) loads it last).
static inline void SetNormal(TVector4 &a_rOut, const TVector4 &a_rPlane)
{
    a_rOut.Set(a_rPlane.x, a_rPlane.y, a_rPlane.z, 1.0f);
}

// The sphere at a_rCenter (radius a_fRadius) moving along a_rDirection
// against the box a_rBoxCenter +- a_rBoxHalf: each face is two triangles.
// The nearest hit before *a_pDistance is kept: its distance goes back to
// *a_pDistance and its face normal (w 1.0f) to *a_pOut.
TBOOL SweptSphereVsBox(const TVector4 &a_rCenter, TFLOAT a_fRadius, const TVector4 &a_rDirection, TFLOAT *a_pDistance,
                  TVector4 *a_pOut, const TVector4 &a_rBoxCenter, const TVector4 &a_rBoxHalf)
{
    TBOOL bHit = TFALSE;
    const TVector4 *apVertices[3];
    TVector4 aCorners[4];
    TVector4 vNormal;
    TPlane oPlane;
    TFLOAT fNearest = *a_pDistance;

    // One triangle of a face: a hit nearer than *a_pDistance is kept.
#define TRIANGLE(A, B, C)                                                                              \
    fDistance = *a_pDistance;                                                                          \
    apVertices[0] = &aCorners[A];                                                                      \
    apVertices[1] = &aCorners[B];                                                                      \
    apVertices[2] = &aCorners[C];                                                                      \
    oPlane.Set(aCorners[A].AsVector3(), aCorners[B].AsVector3(), aCorners[C].AsVector3());     \
    if (TMath::SweptSphereVsTriangle(a_rCenter, a_fRadius, a_rDirection, apVertices, fDistance, oPlane, vNormal) && \
        (fDistance <= *a_pDistance)) {                                                                \
        fNearest = fDistance;                                                                          \
        bHit = TTRUE;                                                                                  \
        SetNormal(*a_pOut, oPlane.AsVector4());                                                        \
    }

    // +z
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + TVector4::VEC_POSZ * a_rBoxHalf.z;
    aCorners[0].x -= a_rBoxHalf.x;
    aCorners[0].y -= a_rBoxHalf.y;
    aCorners[1].x += a_rBoxHalf.x;
    aCorners[1].y -= a_rBoxHalf.y;
    aCorners[2].x += a_rBoxHalf.x;
    aCorners[2].y += a_rBoxHalf.y;
    aCorners[3].x -= a_rBoxHalf.x;
    aCorners[3].y += a_rBoxHalf.y;
    TFLOAT fDistance;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // -z
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= TVector4::VEC_POSZ * a_rBoxHalf.z * 2.0f;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)

    // +x
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + TVector4::VEC_POSX * a_rBoxHalf.x;
    aCorners[0].z -= a_rBoxHalf.z;
    aCorners[0].y -= a_rBoxHalf.y;
    aCorners[1].z += a_rBoxHalf.z;
    aCorners[1].y -= a_rBoxHalf.y;
    aCorners[2].z += a_rBoxHalf.z;
    aCorners[2].y += a_rBoxHalf.y;
    aCorners[3].z -= a_rBoxHalf.z;
    aCorners[3].y += a_rBoxHalf.y;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)

    // -x
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= TVector4::VEC_POSX * a_rBoxHalf.x * 2.0f;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // +y
    for (TINT i = 0; i < 4; i++)
        aCorners[i] = a_rBoxCenter + TVector4::VEC_POSY * a_rBoxHalf.y;
    aCorners[0].x -= a_rBoxHalf.x;
    aCorners[0].z -= a_rBoxHalf.z;
    aCorners[1].x -= a_rBoxHalf.x;
    aCorners[1].z += a_rBoxHalf.z;
    aCorners[2].x += a_rBoxHalf.x;
    aCorners[2].z += a_rBoxHalf.z;
    aCorners[3].x += a_rBoxHalf.x;
    aCorners[3].z -= a_rBoxHalf.z;
    TRIANGLE(0, 1, 2)
    TRIANGLE(2, 3, 0)

    // -y
    for (TINT i = 0; i < 4; i++)
        aCorners[i] -= TVector4::VEC_POSY * a_rBoxHalf.y * 2.0f;
    TRIANGLE(2, 1, 0)
    TRIANGLE(0, 3, 2)
#undef TRIANGLE

    *a_pDistance = fNearest;
    return bHit;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT Unk7F068444_StrippedMinusOne() { return -1.0f; }

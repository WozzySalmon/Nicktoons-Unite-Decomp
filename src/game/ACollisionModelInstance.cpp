// Unit 0x7F067CF8-0x7F068444: the collision mesh list (ACollisionModelInstance).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "toshi/TModelSceneObject.h"
#include "game/ACollisionFunctor.h"

// The mesh a_i of the list's set, with the offset first in the address
// as the original has it.
#define MESH(a_i) (*(ACollisionModel **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


// OpenBarnyard's one-argument TMatrix44::Multiply: a_rMatrix = a_rMatrix *
// a_rcRight, through a copy.
static inline void Multiply(TMatrix44 &a_rMatrix, const TMatrix44 &a_rcRight)
{
    TMatrix44 oCopy = a_rMatrix;
    a_rMatrix.Multiply(oCopy, a_rcRight);
}

// Left out by the original linker: only their constants are in the file's
// .rodata, after the render-name strings.
TSTRIPPED static TFLOAT ACollisionModelInstance_StrippedFloats1(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5)
{
    return (a_f1 + 1.0f) * a_f2 * 0.01f + (a_f3 > 0.0f ? a_f4 * 0.1f : a_f5 * 0.004f);
}

TSTRIPPED static TFLOAT ACollisionModelInstance_StrippedFloats2(TFLOAT a_fValue)
{
    return a_fValue < 1.0f ? -1.0f : a_fValue;
}

// The three vertices of the triangle a hit record names: the list's mesh
// at word 1 and the triangle at word 2 (GetHitVertices).
void GetHitVertices(const ACollisionHitRecord *a_pHit, void **a_ppVertices);
void GetHitVertices(const ACollisionHitRecord *a_pHit, void **a_ppVertices)
{
    ((ACollisionModelInstance *)a_pHit->m_iModelInstance)->GetCollisionData(a_pHit->m_iMesh)->GetTriangleVertices(a_pHit->m_iTriangle, a_ppVertices);
}

// The normal of the triangle a hit names, in world space.
TVector4 GetHitNormal(void *a_pHit)
{
    const ACollisionHitRecord *pHit = (const ACollisionHitRecord *)a_pHit;
    TVector3 *apVertices[3];
    GetHitVertices(pHit, (void **)apVertices);
    TVector4 vNormal;
    TMath::TriangleUnscaledNormalCounterClockwise(vNormal, apVertices);
    vNormal.Normalise();
    TMatrix44 oMatrix;
    TINT iBone = ((ACollisionModelInstance *)pHit->m_iModelInstance)->GetCollisionData(pHit->m_iMesh)->m_iBoneID;
    ((ACollisionModelInstance *)pHit->m_iModelInstance)->GetTransformForBone(iBone, &oMatrix);
    TMatrix44::RotateVector(vNormal, oMatrix, vNormal);
    return vNormal;
}

ACollisionModelInstance::ACollisionModelInstance()
    : m_pSet(TNULL), m_pEntity(TNULL)
{
}

void ACollisionModelInstance::Destruct(TINT a_iMode)
{
    if (a_iMode & 1)
        TFree(this);
}

void ACollisionModelInstance::Create(ACollisionModelSet *a_pSet, TModelSceneObject *a_pEntity)
{
    m_pSet = a_pSet;
    m_pEntity = a_pEntity;
}

TModelCollisionData *ACollisionModelInstance::GetCollisionData(TINT a_iIndex)
{
    return MESH(a_iIndex)->GetCollisionData();
}

TBOOL ACollisionModelInstance::CollideRay(TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance, ACollisionHitList *a_pHits, TINT a_iMask)
{
    TINT iFirst = m_pSet->m_iFirstMesh;
    TBOOL bResult = TFALSE;
    TINT iEnd = m_pSet->Size();
    for (TINT i = iFirst; i < iEnd; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideRay(this, a_pStart, a_pDirection, a_pfDistance, a_pHits, a_iMask) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideRay(TVector4 *a_pStart, TVector4 *a_pDirection, TFLOAT *a_pfDistance, TINT a_iMask)
{
    TINT iCount = m_pSet->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++) {
        if (MESH(i)->CollideRay(this, a_pStart, a_pDirection, a_pfDistance, a_iMask))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL ACollisionModelInstance::CollideSphere(TVector4 *a_pSphere, TFLOAT *a_pfDepth, TVector4 *a_pNormal, TINT a_iMask, ACollisionFunctor *a_pFilter)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideSphere(this, a_pSphere, a_pfDepth, a_pNormal, a_iMask, a_pFilter) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideSweptBox(TVector4 *a_pCentre, TVector4 *a_pExtents, TVector4 *a_pDirection, TFLOAT *a_pfTime,
                                               TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                                               ACollisionFunctor *a_pFilter)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideSweptBox(this, a_pCentre, a_pExtents, a_pDirection, a_pfTime, a_pNormal, a_fMaxStep,
                                                           a_pfStep, a_iMask, a_pFilter) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideSweptSphere(TVector4 *a_pStart, TFLOAT a_fRadius, TVector4 *a_pDirection, TFLOAT *a_pfTime,
                                                  TVector4 *a_pNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, TINT a_iMask,
                                                  ACollisionFunctor *a_pFilter)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++) {
        bResult = (bResult != 0) | (MESH(i)->CollideSweptSphere(this, a_pStart, a_fRadius, a_pDirection, a_pfTime, a_pNormal, a_fMaxStep,
                                                              a_pfStep, a_iMask, a_pFilter) != 0);
        if (bResult)
            break;
    }
    return bResult;
}

void ACollisionModelInstance::GetTransformForBone(TINT a_iBone, TMatrix44 *a_pOut)
{
    if (a_iBone == -1) {
        m_pEntity->m_TransformObject.GetLocalMatrixImp(*a_pOut);
        return;
    }
    TMatrix44 oBone;
    m_pEntity->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, oBone);
    m_pEntity->m_TransformObject.GetLocalMatrixImp(*a_pOut);
    Multiply(*a_pOut, oBone);
}

TBOOL ACollisionModelInstance::TestBox(TVector4 *a_pCentre, TVector4 *a_pExtents, TINT a_iMask, ACollisionFunctor *a_pFilter)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->TestBox(this, a_pCentre, a_pExtents, a_iMask, a_pFilter) != 0);
    return bResult;
}

void ACollisionModelInstance::CollideBox(TVector4 *a_pCentre, TVector4 *a_pExtents, ACollisionHitBlockOwner *a_pHits, TINT a_iMask)
{
    TINT iCount = m_pSet->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        MESH(i)->CollideBox(this, a_pCentre, a_pExtents, a_pHits, a_iMask);
}

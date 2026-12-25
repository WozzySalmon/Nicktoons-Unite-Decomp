// Unit 0x7F067CF8-0x7F068444: the collision mesh list (ACollisionModelInstance).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TModelInstanceView.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"

// The mesh a_i of the list's set, with the offset first in the address
// as the original has it.
#define MESH(a_i) (*(ACollisionModelView **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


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

void ACollisionModelInstance::Create(ACollisionModelSet *a_pSet, AModelInstanceView *a_pEntity)
{
    m_pSet = a_pSet;
    m_pEntity = a_pEntity;
}

TModelCollisionData *ACollisionModelInstance::GetCollisionData(TINT a_iIndex)
{
    ACollisionModelView *pMesh = *(ACollisionModelView **)(a_iIndex * 4 + (TUINT)m_pSet->GetMeshes());
    return pMesh->GetCollisionData();
}

TBOOL ACollisionModelInstance::CollideRay(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TINT iFirst = m_pSet->m_iFirstMesh8C;
    TBOOL bResult = TFALSE;
    TINT iEnd = m_pSet->Size();
    for (TINT i = iFirst; i < iEnd; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideRay(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideRay(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++) {
        if (MESH(i)->CollideRay(this, a_i1, a_i2, a_i3, a_i4))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL ACollisionModelInstance::CollideSphere(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideSphere(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideSweptBox(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TINT a_i6, TINT a_i7, TINT a_i8)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideSweptBox(this, a_i1, a_i2, a_i3, a_i4, a_i5, a_f1, a_i6, a_i7, a_i8) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideSweptSphere(TINT a_i1, TFLOAT a_f1, TINT a_i2, TINT a_i3, TINT a_i4, TFLOAT a_f2, TINT a_i5, TINT a_i6, TINT a_i7)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++) {
        bResult = (bResult != 0) | (MESH(i)->CollideSweptSphere(this, a_i1, a_f1, a_i2, a_i3, a_i4, a_f2, a_i5, a_i6, a_i7) != 0);
        if (bResult)
            break;
    }
    return bResult;
}

void ACollisionModelInstance::GetTransformForBone(TINT a_iBone, TMatrix44 *a_pOut)
{
    if (a_iBone == -1) {
        m_pEntity->m_oTransform.GetLocalMatrixImp(*a_pOut);
        return;
    }
    TMatrix44 oBone;
    ((TSkeletonInstance *)m_pEntity->m_pModelInstance->m_pSkeletonInstance)->GetBoneTransformCurrent(a_iBone, oBone);
    m_pEntity->m_oTransform.GetLocalMatrixImp(*a_pOut);
    Multiply(*a_pOut, oBone);
}

TBOOL ACollisionModelInstance::TestBox(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->TestBox(this, a_i1, a_i2, a_i3, a_i4) != 0);
    return bResult;
}

void ACollisionModelInstance::CollideBox(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        MESH(i)->CollideBox(this, a_i1, a_i2, a_i3, a_i4);
}


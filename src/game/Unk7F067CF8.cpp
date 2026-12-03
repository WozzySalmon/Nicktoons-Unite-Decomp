// Unit 0x7F067CF8-0x7F068444: the collision mesh list (TUnk7F067DE0).
#include <new>
#include "game/AAINetwork.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "game/ASkinShader.h"
#include "game/ANTEntityManager.h"
#include "game/ASSeqController.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D30.h"
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ATerrainInterface.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F06A114.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk7F069A64.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnk801958E8.h"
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
#define MESH(a_i) (*(TUnk7F06741C **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


extern const TFLOAT lbl_8004FE64[];
extern const TFLOAT lbl_8004FE68[];
extern const TFLOAT lbl_8004FE6C[];
extern const TFLOAT lbl_8004FFA0[];
extern const TFLOAT lbl_80050094[];
extern const TFLOAT lbl_80050090[];
extern const TFLOAT lbl_801984F0;
extern const TFLOAT lbl_80050088[];
extern const TFLOAT lbl_8005008C[];
extern const TFLOAT lbl_80050420[];
void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);

// The three vertices of the triangle a hit record names: the list's mesh
// at word 1 and the triangle at word 2 (fn_7F067CF8).
void Unk7F067CF8(const TUnk7F0649Hit *a_pHit, void **a_ppVertices) __asm__("fn_7F067CF8");
void Unk7F067CF8(const TUnk7F0649Hit *a_pHit, void **a_ppVertices)
{
    ((TUnk7F067DE0 *)a_pHit->m_iUnk0)->Unk7F067E30(a_pHit->m_iUnk4)->Unk7F2A4F5C(a_pHit->m_iUnk8, a_ppVertices);
}

// The normal of the triangle a hit names, in world space.
TVector4 Unk7F067D3C(void *a_pHit)
{
    const TUnk7F0649Hit *pHit = (const TUnk7F0649Hit *)a_pHit;
    TVector3 *apVertices[3];
    Unk7F067CF8(pHit, (void **)apVertices);
    TVector4 vNormal;
    TMath::TriangleUnscaledNormalCounterClockwise(vNormal, apVertices);
    vNormal.Normalise();
    TMatrix44 oMatrix;
    TINT iBone = ((TUnk7F067DE0 *)pHit->m_iUnk0)->Unk7F067E30(pHit->m_iUnk4)->m_iBoneID;
    ((TUnk7F067DE0 *)pHit->m_iUnk0)->Unk7F068230(iBone, &oMatrix);
    TMatrix44::RotateVector(vNormal, oMatrix, vNormal);
    return vNormal;
}

TUnk7F067DE0::TUnk7F067DE0()
    : m_pSet(TNULL), m_pEntity(TNULL)
{
}

void TUnk7F067DE0::Unk7F067DFC(TINT a_iMode)
{
    if (a_iMode & 1)
        TFree(this);
}

void TUnk7F067DE0::Unk7F067E24(TUnk7F067434 *a_pSet, TUnk7F0674F8 *a_pEntity)
{
    m_pSet = a_pSet;
    m_pEntity = a_pEntity;
}

TModelCollisionData *TUnk7F067DE0::Unk7F067E30(TINT a_iIndex)
{
    TUnk7F06741C *pMesh = *(TUnk7F06741C **)(a_iIndex * 4 + (TUINT)m_pSet->GetMeshes());
    return pMesh->Unk7F06741C();
}

TBOOL TUnk7F067DE0::Unk7F067E60(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TINT iFirst = m_pSet->m_iFirstMesh8C;
    TBOOL bResult = TFALSE;
    TINT iEnd = m_pSet->Unk7F00FCC8();
    for (TINT i = iFirst; i < iEnd; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F0650D0(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL TUnk7F067DE0::Unk7F067F1C(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++) {
        if (MESH(i)->Unk7F065414(this, a_i1, a_i2, a_i3, a_i4))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F067DE0::Unk7F067FB4(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F065644(this, a_i1, a_i2, a_i3, a_i4, a_i5) != 0);
    return bResult;
}

TBOOL TUnk7F067DE0::Unk7F068068(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4, TINT a_i5, TFLOAT a_f1, TINT a_i6, TINT a_i7, TINT a_i8)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F066200(this, a_i1, a_i2, a_i3, a_i4, a_i5, a_f1, a_i6, a_i7, a_i8) != 0);
    return bResult;
}

TBOOL TUnk7F067DE0::Unk7F068144(TINT a_i1, TFLOAT a_f1, TINT a_i2, TINT a_i3, TINT a_i4, TFLOAT a_f2, TINT a_i5, TINT a_i6, TINT a_i7)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++) {
        bResult = (bResult != 0) | (MESH(i)->Unk7F066A50(this, a_i1, a_f1, a_i2, a_i3, a_i4, a_f2, a_i5, a_i6, a_i7) != 0);
        if (bResult)
            break;
    }
    return bResult;
}

void TUnk7F067DE0::Unk7F068230(TINT a_iBone, TMatrix44 *a_pOut)
{
    if (a_iBone == -1) {
        m_pEntity->m_oTransform.GetLocalMatrixImp(*a_pOut);
        return;
    }
    TMatrix44 oBone;
    ((TSkeletonInstance *)m_pEntity->m_pSkeleton04->m_pUnk04)->GetBoneTransformCurrent(a_iBone, oBone);
    m_pEntity->m_oTransform.GetLocalMatrixImp(*a_pOut);
    TMatrix44 oLocal = *a_pOut;
    TMatrix44 &rOut = *a_pOut;
    rOut.Multiply(oLocal, oBone);
}

TBOOL TUnk7F067DE0::Unk7F068318(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->Unk7F065F5C(this, a_i1, a_i2, a_i3, a_i4) != 0);
    return bResult;
}

void TUnk7F067DE0::Unk7F0683C4(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4)
{
    TINT iCount = m_pSet->m_iNumMeshes88;
    for (TINT i = 0; i < iCount; i++)
        MESH(i)->Unk7F065CCC(this, a_i1, a_i2, a_i3, a_i4);
}


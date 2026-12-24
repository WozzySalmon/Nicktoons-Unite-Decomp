// Unit 0x7F059C10-0x7F05A498: TUnk7F059C10.
#include <new>
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F057970.h"
#include "game/TUnk80195870.h"
#include "game/ACamera.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/ANTWorldMaterial.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldMaterial.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "game/TUnk7F054400.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F05ABDC.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/Unk7F2A40E0.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ASysMesh.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "game/TUnk7F311134.h"
#include "toshi/TMath.h"
#include "toshi/TResource.h"
#include "toshi/TShader.h"
#include "toshi/TTRB.h"
#include "game/ASSeqController.h"
#include "game/ATerrainInterface.h"
#include "game/TUnk80195C20.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/T2GUIElement.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F059C10.h"
#include "game/TUnk80195864.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1ACA78.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");


void DestroyInstance(TUnk7F05EF50 *a_pManager, TINT a_iKey) __asm__("DestroyInstance__12TUnk7F05EF50P14AModelInstance");

// Finds the slot with a key (or TNULL).
// The model an instance draws.
static inline TModel *ModelOf(AModelInstance *a_pInstance)
{
    return ((TModelSceneObject *)a_pInstance->m_pUnk04)->m_pModelInstance->m_pModel;
}

// The signed distance of a point from a plane (as a vector: normal, then
// distance).
static inline TFLOAT PlaneDistance(const TVector4 &a_rPlane, const TVector4 &a_rPoint)
{
    return a_rPlane.x * a_rPoint.x + a_rPlane.y * a_rPoint.y + a_rPlane.z * a_rPoint.z - a_rPlane.w;
}

// A stripped function's 0.0 comes before the constructor's 1.0.
static TSTRIPPED TFLOAT TUnk7F059C10_StrippedZero() { return 0.0f; }

TUnk7F059C10::TUnk7F059C10(void *a_pUnk4, void *a_pUnk8)
    : m_pUnk4(a_pUnk4), m_pUnk8((TUnk7F086FF4 *)a_pUnk8)
{
    m_pUnk0 = this;
    m_vUnk10.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_fUnk28 = 1.0f;
    m_iUnk20 = 0;
    m_iUnk24 = 0;
    m_pUnk2C = TNULL;
}

// The world matrix of bone a_iBone: the bone's current transform with its
// position scaled by 0x10, then turned and moved by the owner's rotation and
// translation.
void TUnk7F059C10::GetBoneMatrix(TINT a_iBone, TMatrix44 &a_rOut)
{
    TMatrix44 mBone;
    ((TModelSceneObject *)m_pUnk2C->m_pUnk04)->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, mBone);
    mBone.GetTranslation().Multiply(m_vUnk10);
    a_rOut.SetFromQuaternion(*(const TQuaternion *)m_pUnk4);
    a_rOut.GetTranslation() = m_pUnk8->m_vUnk00;
    a_rOut.Multiply(mBone);
}

void TUnk7F059C10::SetUpMeshOpacity(TFLOAT a_fValue)
{
    m_pUnk2C->SetUpOpacity();
    m_fUnk28 = a_fValue;
}

void TUnk7F059C10::SetMeshOpacity(TFLOAT a_fValue)
{
    m_pUnk2C->SetObjectOpacity(a_fValue);
    m_fUnk28 = a_fValue;
}

TUnk80195870::TUnk80195870() {}

TUnk80195870::~TUnk80195870()
{
    ClearItems();
    DestroyEntries();
}

// Lets go of every item's slot, then deletes the items.
void TUnk80195870::ClearItems()
{
    TUnk80195870 *pSingleton = ms_pSingleton;
    T2SList<TUnk80195870Item>::Iterator it;
    T2SList<TUnk80195870Item>::Iterator itEnd;
    for (it = pSingleton->m_oList328.Begin(), itEnd = pSingleton->m_oList328.End(); it != itEnd; it++) {
        TUnk80195870Entry *pEntry = pSingleton->FindEntry(it->m_iKey);
        if (--pEntry->m_sUsers == 0) {
            DestroyInstance(lbl_801958A0, pEntry->m_iKey);
            pEntry->m_iKey = 0;
        }
        it->m_iKey = 0;
    }
    m_oList328.DeleteAll();
}

// Registers a mesh under the model of the given name.
TBOOL TUnk80195870::RegisterMesh(const TString8 *a_pName, TUnk7F059C10 *a_pNode)
{
    TUnk80195870Entry *pEntry = FindOrLoadModel(*a_pName);
    pEntry->m_sUsers++;
    m_oList4.PushBack((T2GenericSList::Node *)a_pNode);
    a_pNode->m_pUnk2C = (AModelInstance *)pEntry->m_iKey;
    return TTRUE;
}

// Takes a mesh out of the list and lets go of its model.
void TUnk80195870::RemoveMesh(TUnk7F059C10 *a_pNode)
{
    T2SList<T2GenericSList::Node>::Iterator it = m_oList4.Begin();
    T2SList<T2GenericSList::Node>::Iterator itEnd = m_oList4.End();
    while (it != itEnd) {
        if ((T2GenericSList::Node *)it == (T2GenericSList::Node *)a_pNode) {
            TUnk80195870Entry *pEntry = FindEntry((TINT)a_pNode->m_pUnk2C);
            if (--pEntry->m_sUsers == 0) {
                TUnk801958A0::ms_pSingleton->DestroyInstance((TUnk7F05F25C *)pEntry->m_iKey);
                pEntry->m_iKey = 0;
            }
            a_pNode->m_pUnk2C = TNULL;
            m_oList4.Erase(it);
            return;
        }
        it++;
    }
}

// Updates the models of the listed meshes (and draws the loose ones).
void TUnk80195870::UpdateMeshes()
{
    {
        T2SList<T2GenericSList::Node>::Iterator it = m_oList4.Begin();
        T2SList<T2GenericSList::Node>::Iterator itEnd = m_oList4.End();
        for (; it != itEnd; it++) {
            TUnk7F059C10 *pMesh = (TUnk7F059C10 *)it.m_pNode;
            if (pMesh->m_iUnk20 != 0 && pMesh->m_iUnk24 != 0) {
                TMatrix44 mTransform;
                mTransform.SetFromQuaternion(*(TQuaternion *)pMesh->m_pUnk4);
                mTransform.GetTranslation() = pMesh->m_pUnk8->m_vUnk00;
                pMesh->m_pUnk2C->SetMatrix(mTransform);
                pMesh->m_pUnk2C->SetVisible(1);
                pMesh->m_pUnk2C->SetUnk20(pMesh->m_vUnk10);
                pMesh->m_pUnk2C->SetOpacity(pMesh->m_fUnk28);
                pMesh->m_pUnk2C->UpdateBillboard();
                ((TModelSceneObject *)pMesh->m_pUnk2C->m_pUnk04)->RenderIfVisible();
                pMesh->m_pUnk2C->SetVisible(0);
            }
        }
    }
    {
        T2SList<TUnk80195870Item>::Iterator it = m_oList328.Begin();
        T2SList<TUnk80195870Item>::Iterator itEnd = m_oList328.End();
        for (; it != itEnd; it++) {
            TUnk80195870Item *pItem = (TUnk80195870Item *)it.m_pNode;
            ((AModelInstance *)pItem->m_iKey)->SetMatrix(pItem->m_oMatrix);
            ((AModelInstance *)pItem->m_iKey)->SetVisible(1);
            ((AModelInstance *)pItem->m_iKey)->SetOpacity(1.0f);
            ((AModelInstance *)pItem->m_iKey)->UpdateBillboard();
            ((TModelSceneObject *)((AModelInstance *)pItem->m_iKey)->m_pUnk04)->RenderIfVisible();
            ((AModelInstance *)pItem->m_iKey)->SetVisible(0);
        }
    }
}

// The loop over the slots' (empty) destructors.
void TUnk80195870::DestroyEntries()
{
    for (TINT i = 0; i < 100; i++)
        m_aEntries[i].~TUnk80195870Entry();
}

// Finds the slot of the model with the given name, or takes a free slot and
// loads the model into it.
TUnk80195870Entry *TUnk80195870::FindOrLoadModel(const TString8 &a_rName)
{
    TINT iFree = -1;
    for (TINT i = 0; i < 100; i++) {
        if (m_aEntries[i].m_iKey != 0) {
            if (((AModelInstance *)m_aEntries[i].m_iKey)->GetModelName()->CompareNoCase(a_rName, -1) == 0)
                return &m_aEntries[i];
        } else if (iFree == -1) {
            iFree = i;
        }
    }
    TUnk80195870Entry *pEntry = &m_aEntries[iFree];
    pEntry->m_iKey = (TINT)TUnk801958A0::ms_pSingleton->CreateInstance(a_rName);
    return pEntry;
}

TUnk80195870Entry *TUnk80195870::FindEntry(TINT a_iKey)
{
    for (TINT i = 0; i < 100; i++) {
        if (m_aEntries[i].m_iKey == a_iKey)
            return &m_aEntries[i];
    }
    return TNULL;
}

// Marks each placed model visible (0x54) when its first LOD's bounding
// sphere (turned from the model's z-up frame), placed at the item's
// position, is inside every plane.
void TUnk80195870::CullItems(const TPlane *a_pPlanes, TINT a_iNumPlanes)
{
    TVector4 vCentre;
    T2SList<TUnk80195870Item>::Iterator it = m_oList328.Begin();
    T2SList<TUnk80195870Item>::Iterator end = m_oList328.End();
    TVector4 vSphere;
    for (; it != end; it++) {
        TUnk80195870Item *pItem = it;
        vCentre = pItem->m_oMatrix.GetTranslation();
        vSphere = *(TVector4 *)&ModelOf((AModelInstance *)pItem->m_iKey)->m_LODs[0].m_BoundingSphere;
        TFLOAT fY = vSphere.y;
        vSphere.y = -vSphere.z;
        vSphere.z = fY;
        // The sum, then Set(TVector3) to make it a point (w = 1.0f): the
        // original stores w through the same pointer as y and z, between them.
        vCentre.Add(vSphere, vCentre);
        vCentre.Set(vCentre.AsVector3());
        TBOOL bVisible = TTRUE;
        for (TINT i = 0; i < a_iNumPlanes; i++) {
            if (PlaneDistance(a_pPlanes[i].AsVector4(), vCentre) < -vSphere.w) {
                bVisible = TFALSE;
                break;
            }
        }
        pItem->m_iUnk54 = bVisible;
    }
}

// Unit 0x7F059C10-0x7F05A498: AStaticMesh.
#include <new>
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/ASkyDome.h"
#include "game/AStaticMeshManager.h"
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
#include "game/ASkinRenderData.h"
#include "game/TModelSceneObjectView.h"
#include "game/AModel.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ASysMesh.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "game/ArcCosine.h"
#include "toshi/TMath.h"
#include "toshi/TResource.h"
#include "toshi/TShader.h"
#include "toshi/TTRB.h"
#include "game/ASSeqController.h"
#include "game/ATerrainInterface.h"
#include "game/AProjectileManager.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/AModelManager.h"
#include "game/T2GUIElement.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/AStaticMesh.h"
#include "game/ALightingData.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/ALevelArea.h"

extern AModelManager *g_pModelManager __asm__("g_pModelManager");


void DestroyInstance(AModelManager *a_pManager, TINT a_iKey) __asm__("DestroyInstance__13AModelManagerP14AModelInstance");

// Finds the slot with a key (or TNULL).
// The model an instance draws.
static inline TModel *ModelOf(AModelInstance *a_pInstance)
{
    return ((TModelSceneObject *)a_pInstance->m_pSceneObject)->m_pModelInstance->m_pModel;
}

// The signed distance of a point from a plane (as a vector: normal, then
// distance).
static inline TFLOAT PlaneDistance(const TVector4 &a_rPlane, const TVector4 &a_rPoint)
{
    return a_rPlane.x * a_rPoint.x + a_rPlane.y * a_rPoint.y + a_rPlane.z * a_rPoint.z - a_rPlane.w;
}

// A stripped function's 0.0 comes before the constructor's 1.0.
static TSTRIPPED TFLOAT AStaticMesh_StrippedZero() { return 0.0f; }

AStaticMesh::AStaticMesh(void *a_pUnk4, void *a_pUnk8)
    : m_pRotation(a_pUnk4), m_pTranslation((ATranslationRecord *)a_pUnk8)
{
    m_pUnk0 = this;
    m_vScale.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_fOpacity = 1.0f;
    m_iVisible = 0;
    m_iVisibility = 0;
    m_pModelInstance = TNULL;
}

// The world matrix of bone a_iBone: the bone's current transform with its
// position scaled by 0x10, then turned and moved by the owner's rotation and
// translation.
void AStaticMesh::GetBoneMatrix(TINT a_iBone, TMatrix44 &a_rOut)
{
    TMatrix44 mBone;
    ((TModelSceneObject *)m_pModelInstance->m_pSceneObject)->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, mBone);
    mBone.GetTranslation().Multiply(m_vScale);
    a_rOut.SetFromQuaternion(*(const TQuaternion *)m_pRotation);
    a_rOut.GetTranslation() = m_pTranslation->m_vPosition;
    a_rOut.Multiply(mBone);
}

void AStaticMesh::SetUpMeshOpacity(TFLOAT a_fValue)
{
    m_pModelInstance->SetUpOpacity();
    m_fOpacity = a_fValue;
}

void AStaticMesh::SetMeshOpacity(TFLOAT a_fValue)
{
    m_pModelInstance->SetObjectOpacity(a_fValue);
    m_fOpacity = a_fValue;
}

AStaticMeshManager::AStaticMeshManager() {}

AStaticMeshManager::~AStaticMeshManager()
{
    ClearItems();
    DestroyEntries();
}

// Lets go of every item's slot, then deletes the items.
void AStaticMeshManager::ClearItems()
{
    AStaticMeshManager *pSingleton = ms_pSingleton;
    T2SList<AStaticMeshItem>::Iterator it;
    T2SList<AStaticMeshItem>::Iterator itEnd;
    for (it = pSingleton->m_oList328.Begin(), itEnd = pSingleton->m_oList328.End(); it != itEnd; it++) {
        AStaticMeshEntry *pEntry = pSingleton->FindEntry(it->m_iKey);
        if (--pEntry->m_sUsers == 0) {
            DestroyInstance(g_pModelManager, pEntry->m_iKey);
            pEntry->m_iKey = 0;
        }
        it->m_iKey = 0;
    }
    m_oList328.DeleteAll();
}

// Registers a mesh under the model of the given name.
TBOOL AStaticMeshManager::RegisterMesh(const TString8 *a_pName, AStaticMesh *a_pNode)
{
    AStaticMeshEntry *pEntry = FindOrLoadModel(*a_pName);
    pEntry->m_sUsers++;
    m_oList4.PushBack((T2GenericSList::Node *)a_pNode);
    a_pNode->m_pModelInstance = (AModelInstance *)pEntry->m_iKey;
    return TTRUE;
}

// Takes a mesh out of the list and lets go of its model.
void AStaticMeshManager::RemoveMesh(AStaticMesh *a_pNode)
{
    T2SList<T2GenericSList::Node>::Iterator it = m_oList4.Begin();
    T2SList<T2GenericSList::Node>::Iterator itEnd = m_oList4.End();
    while (it != itEnd) {
        if ((T2GenericSList::Node *)it == (T2GenericSList::Node *)a_pNode) {
            AStaticMeshEntry *pEntry = FindEntry((TINT)a_pNode->m_pModelInstance);
            if (--pEntry->m_sUsers == 0) {
                AModelManagerView::ms_pSingleton->DestroyInstance((AModelInstanceHolderView *)pEntry->m_iKey);
                pEntry->m_iKey = 0;
            }
            a_pNode->m_pModelInstance = TNULL;
            m_oList4.Erase(it);
            return;
        }
        it++;
    }
}

// Updates the models of the listed meshes (and draws the loose ones).
void AStaticMeshManager::UpdateMeshes()
{
    {
        T2SList<T2GenericSList::Node>::Iterator it = m_oList4.Begin();
        T2SList<T2GenericSList::Node>::Iterator itEnd = m_oList4.End();
        for (; it != itEnd; it++) {
            AStaticMesh *pMesh = (AStaticMesh *)it.m_pNode;
            if (pMesh->m_iVisible != 0 && pMesh->m_iVisibility != 0) {
                TMatrix44 mTransform;
                mTransform.SetFromQuaternion(*(TQuaternion *)pMesh->m_pRotation);
                mTransform.GetTranslation() = pMesh->m_pTranslation->m_vPosition;
                pMesh->m_pModelInstance->SetMatrix(mTransform);
                pMesh->m_pModelInstance->SetVisible(1);
                pMesh->m_pModelInstance->SetScale(pMesh->m_vScale);
                pMesh->m_pModelInstance->SetOpacity(pMesh->m_fOpacity);
                pMesh->m_pModelInstance->UpdateBillboard();
                ((TModelSceneObject *)pMesh->m_pModelInstance->m_pSceneObject)->RenderIfVisible();
                pMesh->m_pModelInstance->SetVisible(0);
            }
        }
    }
    {
        T2SList<AStaticMeshItem>::Iterator it = m_oList328.Begin();
        T2SList<AStaticMeshItem>::Iterator itEnd = m_oList328.End();
        for (; it != itEnd; it++) {
            AStaticMeshItem *pItem = (AStaticMeshItem *)it.m_pNode;
            ((AModelInstance *)pItem->m_iKey)->SetMatrix(pItem->m_oMatrix);
            ((AModelInstance *)pItem->m_iKey)->SetVisible(1);
            ((AModelInstance *)pItem->m_iKey)->SetOpacity(1.0f);
            ((AModelInstance *)pItem->m_iKey)->UpdateBillboard();
            ((TModelSceneObject *)((AModelInstance *)pItem->m_iKey)->m_pSceneObject)->RenderIfVisible();
            ((AModelInstance *)pItem->m_iKey)->SetVisible(0);
        }
    }
}

// The loop over the slots' (empty) destructors.
void AStaticMeshManager::DestroyEntries()
{
    for (TINT i = 0; i < 100; i++)
        m_aEntries[i].~AStaticMeshEntry();
}

// Finds the slot of the model with the given name, or takes a free slot and
// loads the model into it.
AStaticMeshEntry *AStaticMeshManager::FindOrLoadModel(const TString8 &a_rName)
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
    AStaticMeshEntry *pEntry = &m_aEntries[iFree];
    pEntry->m_iKey = (TINT)AModelManagerView::ms_pSingleton->CreateInstance(a_rName);
    return pEntry;
}

AStaticMeshEntry *AStaticMeshManager::FindEntry(TINT a_iKey)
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
void AStaticMeshManager::CullItems(const TPlane *a_pPlanes, TINT a_iNumPlanes)
{
    TVector4 vCentre;
    T2SList<AStaticMeshItem>::Iterator it = m_oList328.Begin();
    T2SList<AStaticMeshItem>::Iterator end = m_oList328.End();
    TVector4 vSphere;
    for (; it != end; it++) {
        AStaticMeshItem *pItem = it;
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
        pItem->m_iVisible = bVisible;
    }
}

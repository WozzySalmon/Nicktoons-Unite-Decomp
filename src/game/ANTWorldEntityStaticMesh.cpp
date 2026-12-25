// Unit 0x7F086C64-0x7F0873E0: ANTWorldEntityStaticMesh
// (include/game/ANTWorldEntityStaticMesh.h).
// A world entity that owns a static model: its constructor builds the mesh
// object at 0xD0 from the owner's rotation and translation, slot 34 reads the
// "Model" property, and slot 20 switches the mesh between three visibility
// states by testing its bounding sphere against a list of planes.

#include <new>
#include "game/AGUIMenu.h"
#include "game/ANTWorldEntityStaticMesh.h"
#include "game/AEntityParams.h"
#include "game/AModelInstance.h"
#include "toshi/TModelSceneObject.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AStaticMeshManager.h"
#include "toshi/TSphere.h"
#include "toshi/TModel.h"

TDEFINE_CLASS(ANTWorldEntityStaticMesh, ANTWorldEntity, 0x10000, 16);

ANTWorldEntityStaticMesh::ANTWorldEntityStaticMesh()
    : m_oStaticMesh(&m_qRotation, &m_vTranslation)
{
}

ANTWorldEntityStaticMesh::~ANTWorldEntityStaticMesh()
{
    if (m_oStaticMesh.HasModelInstance())
        AStaticMeshManager::ms_pSingleton->RemoveMesh(&m_oStaticMesh);
}

ANTWorldEntityStaticMesh::ANTWorldEntityStaticMesh(const TPString8 &a_rName)
    : m_oStaticMesh(&m_qRotation, &m_vTranslation)
{
    AStaticMeshManager *pManager = AStaticMeshManager::ms_pSingleton;
    const TString8 *pName = a_rName.GetPtr() ? &a_rName.GetPtr()->m_oString : &TPString8::ms_sEmpty;
    pManager->RegisterMesh(pName, &m_oStaticMesh);
    ANTWorldEntityStaticMesh::SetVisible(1);
}

void ANTWorldEntityStaticMesh::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);

    TPString8 oModel;
    if (a_pProperties->GetString(oModel, "Model")) {
        const TString8 *pName = oModel.GetPtr() ? &oModel.GetPtr()->m_oString : &TPString8::ms_sEmpty;
        if (pName->Length() > 0) {
            AStaticMeshManager::ms_pSingleton->RegisterMesh(oModel.GetPtr() ? &oModel.GetPtr()->m_oString : &TPString8::ms_sEmpty, &m_oStaticMesh);
            SetVisible(1);
        }
    }
}

TINT ANTWorldEntityStaticMesh::IsVisible()
{
    return m_oStaticMesh.m_iVisible;
}

void ANTWorldEntityStaticMesh::SetVisible(TINT a_iVisible)
{
    m_oStaticMesh.m_iVisible = a_iVisible;
}

void ANTWorldEntityStaticMesh::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::SetMatrix(a_rcTransform);
}

void ANTWorldEntityStaticMesh::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::SetPosition(a_rcPosition);
}

void ANTWorldEntityStaticMesh::UpdateVisibility(void *a_pPlanes, TINT a_iCount)
{
    if (!m_oStaticMesh.HasModelInstance()) {
        ANTWorldEntity::UpdateVisibility(a_pPlanes, a_iCount);
        return;
    }
    TVector4 vCentre;
    vCentre = m_oStaticMesh.m_pTranslation->m_vPosition;
    TVector4 &rCentre = vCentre;
    TBOOL bVisible = TTRUE;
    // The model's bounding sphere, turned from the file's z-up axes.
    TSphere oSphere;
    oSphere = m_oStaticMesh.GetModel()->m_pSceneObject->m_pModelInstance->m_pModel->m_LODs[0].m_BoundingSphere;
    TFLOAT fZ = oSphere.m_Origin.z;
    oSphere.m_Origin.z = oSphere.m_Origin.y;
    oSphere.m_Origin.y = -fZ;
    TranslateCentre(rCentre, oSphere.m_Origin, rCentre.AsVector3());

    const TVector4 *pPlanes = (const TVector4 *)a_pPlanes;
    for (TINT i = 0; i < a_iCount; i++) {
        if (pPlanes[i].x * rCentre.x + pPlanes[i].y * rCentre.y + pPlanes[i].z * rCentre.z - pPlanes[i].w < -oSphere.m_fRadius) {
            bVisible = TFALSE;
            break;
        }
    }

    // On screen: detail 0; off screen: 1 near the camera, 2 far from it.
    if (bVisible)
        SetEntityLOD(0);
    else if (TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), vCentre) < 2500.0f)
        SetEntityLOD(1);
    else
        SetEntityLOD(2);

    if (m_oStaticMesh.m_iVisibility != 0) {
        if (!bVisible)
            OnVisibilityChanged(0);
    } else if (bVisible) {
        OnVisibilityChanged(1);
    }

    SetEntityBits(0x10, bVisible);
    m_oStaticMesh.m_iVisibility = bVisible;

    if (IsVisible()) {
        if (m_ucEntityBits & 0x10)
            PreRenderUpdate();
        else
            UpdateAttachments();
    }
}

void ANTWorldEntityStaticMesh::SetOpacity(TFLOAT a_fOpacity)
{
    if (m_oStaticMesh.HasModelInstance())
        m_oStaticMesh.m_fOpacity = a_fOpacity;
}

void ANTWorldEntityStaticMesh::PreRenderUpdate()
{
    ANTWorldEntity::PreRenderUpdate();
    AStaticMesh *pMesh = &m_oStaticMesh;
    if (pMesh->HasModelInstance())
        pMesh->m_pModelInstance->UpdateBillboard();
}

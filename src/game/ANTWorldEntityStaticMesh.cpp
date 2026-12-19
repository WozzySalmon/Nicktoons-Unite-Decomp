// Unit 0x7F086C64-0x7F0873E0: ANTWorldEntityStaticMesh
// (include/game/ANTWorldEntityStaticMesh.h).
// A world entity that owns a static model: its constructor builds the mesh
// object at 0xD0 from the owner's rotation and translation, slot 34 reads the
// "Model" property, and slot 20 switches the mesh between three visibility
// states by testing its bounding sphere against a list of planes.

#include <new>
#include "game/TUnk7F20EFA4.h"
#include "game/ANTWorldEntityStaticMesh.h"
#include "game/TUnk7F069E78.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk80195670.h"
#include "game/TUnk80195870.h"

TDEFINE_CLASS(ANTWorldEntityStaticMesh, ANTWorldEntity, 0x10000, 16);

ANTWorldEntityStaticMesh::ANTWorldEntityStaticMesh()
    : m_oUnkD0(&m_qRotation, &m_vTranslation)
{
}

ANTWorldEntityStaticMesh::~ANTWorldEntityStaticMesh()
{
    if (m_oUnkD0.Unk2C())
        TUnk80195870::ms_pSingleton->Unk7F059FB8(&m_oUnkD0);
}

ANTWorldEntityStaticMesh::ANTWorldEntityStaticMesh(const TPString8 &a_rName)
    : m_oUnkD0(&m_qRotation, &m_vTranslation)
{
    TUnk80195870 *pManager = TUnk80195870::ms_pSingleton;
    const TString8 *pName = a_rName.GetPtr() ? &a_rName.GetPtr()->m_oString : &TPString8::ms_sEmpty;
    pManager->Unk7F059F60(pName, &m_oUnkD0);
    ANTWorldEntityStaticMesh::Unk7F08461C(1);
}

void ANTWorldEntityStaticMesh::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);

    TPString8 oModel;
    if (a_pProperties->Unk7F069F8C(oModel, "Model")) {
        const TString8 *pName = oModel.GetPtr() ? &oModel.GetPtr()->m_oString : &TPString8::ms_sEmpty;
        if (pName->Length() > 0) {
            TUnk80195870::ms_pSingleton->Unk7F059F60(oModel.GetPtr() ? &oModel.GetPtr()->m_oString : &TPString8::ms_sEmpty, &m_oUnkD0);
            Unk7F08461C(1);
        }
    }
}

TINT ANTWorldEntityStaticMesh::Unk7F084614()
{
    return m_oUnkD0.m_iUnk20;
}

void ANTWorldEntityStaticMesh::Unk7F08461C(TINT a_iUnk)
{
    m_oUnkD0.m_iUnk20 = a_iUnk;
}

void ANTWorldEntityStaticMesh::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::Unk7F083FF4(a_rcTransform);
}

void ANTWorldEntityStaticMesh::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::Unk7F084118(a_rcPosition);
}

void ANTWorldEntityStaticMesh::Unk7F083414(void *a_pPlanes, TINT a_iCount)
{
    if (!m_oUnkD0.Unk2C()) {
        ANTWorldEntity::Unk7F083414(a_pPlanes, a_iCount);
        return;
    }
    TVector4 vCentre;
    vCentre = m_oUnkD0.m_pUnk8->m_vUnk00;
    TVector4 &rCentre = vCentre;
    TBOOL bVisible = TTRUE;
    // The model's bounding sphere, turned from the file's z-up axes.
    TSphere oSphere;
    oSphere = m_oUnkD0.GetModel()->m_pUnk04->m_pModelInstance->m_pModel->m_LODs[0].m_BoundingSphere;
    TFLOAT fZ = oSphere.m_Origin.z;
    oSphere.m_Origin.z = oSphere.m_Origin.y;
    oSphere.m_Origin.y = -fZ;
    rCentre.x = oSphere.m_Origin.x + rCentre.x;
    rCentre.y = oSphere.m_Origin.y + rCentre.y;
    rCentre.z = oSphere.m_Origin.z + rCentre.z;
    rCentre.w = 1.0f;

    const TVector4 *pPlanes = (const TVector4 *)a_pPlanes;
    for (TINT i = 0; i < a_iCount; i++) {
        if (pPlanes[i].x * rCentre.x + pPlanes[i].y * rCentre.y + pPlanes[i].z * rCentre.z - pPlanes[i].w < -oSphere.m_fRadius) {
            bVisible = TFALSE;
            break;
        }
    }

    // On screen: detail 0; off screen: 1 near the camera, 2 far from it.
    if (bVisible)
        SetUnkCC(0);
    else if (!(TVector4::DistanceSq(TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), vCentre) >= 2500.0f))
        SetUnkCC(1);
    else
        SetUnkCC(2);

    if (m_oUnkD0.m_iUnk24 != 0) {
        if (!bVisible)
            Unk7F082814(0);
    } else if (bVisible) {
        Unk7F082814(1);
    }

    // The original tests bVisible again here and again after the store
    // below; GCC threads the second test into these branches (and the
    // centre's stores are scheduled differently): 6 differ. File-local
    // helpers taking the flags and the centre by reference matched, but the
    // review rejected them as workarounds.
    if (bVisible)
        m_ucUnkB8 |= 0x10;
    else
        m_ucUnkB8 &= ~0x10;
    m_oUnkD0.m_iUnk24 = bVisible;

    if (Unk7F084614()) {
        if (m_ucUnkB8 & 0x10)
            Unk7F083C50();
        else
            Unk7F084708();
    }
}

void ANTWorldEntityStaticMesh::Unk7F084620(TFLOAT a_fUnk)
{
    if (m_oUnkD0.Unk2C())
        m_oUnkD0.m_fUnk28 = a_fUnk;
}

void ANTWorldEntityStaticMesh::Unk7F083C50()
{
    ANTWorldEntity::Unk7F083C50();
    TUnk7F059C10 *pMesh = &m_oUnkD0;
    if (pMesh->Unk2C())
        pMesh->m_pUnk2C->Unk7F05D8B4();
}

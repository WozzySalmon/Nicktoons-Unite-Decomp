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
    const TString8 *pName = a_rName.m_pPtr ? &a_rName.m_pPtr->m_oString : &TPString8::ms_sEmpty;
    pManager->Unk7F059F60(pName, &m_oUnkD0);
    ANTWorldEntityStaticMesh::Unk7F08461C(1);
}

void ANTWorldEntityStaticMesh::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);

    TPString8 oModel;
    if (a_pProperties->Unk7F069F8C(oModel, "Model")) {
        const TString8 *pName = oModel.m_pPtr ? &oModel.m_pPtr->m_oString : &TPString8::ms_sEmpty;
        if (pName->Length() > 0) {
            TUnk80195870::ms_pSingleton->Unk7F059F60(oModel.m_pPtr ? &oModel.m_pPtr->m_oString : &TPString8::ms_sEmpty, &m_oUnkD0);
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

void ANTWorldEntityStaticMesh::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    TINT iCount = a_iCount;
    TUnk7F059C10 *pMesh = &m_oUnkD0;
    TBOOL bInside = TFALSE;
    if (!pMesh->Unk2C()) {
        ANTWorldEntity::Unk7F083414(a_pUnk, a_iCount);
        return;
    }
    bInside = TTRUE;

    TUnk7F086FF4 *pFirst = pMesh->m_pUnk8;
    TVector4 oSphere = pFirst->m_vUnk00;
    TUnk7F2A7624 *pTransform = pMesh->m_pUnk2C->m_pUnk04;
    TUnk7F2A7624 *pNext = pTransform->m_pUnk04;
    TUnk7F2A7624 *pSecond = pNext->m_pUnk00;
    TVector4 oOther;
    oOther.x = pSecond->m_Matrix.m_f21;
    oOther.y = pSecond->m_Matrix.m_f22;
    oOther.z = pSecond->m_Matrix.m_f23;
    oOther.w = pSecond->m_Matrix.m_f24;

    oSphere.x = oOther.x + oSphere.x;
    oSphere.y = -oOther.z + oSphere.y;
    oSphere.z = oOther.y + oSphere.z;
    oSphere.w = 1.0f;
    TFLOAT fLimit = -oOther.w;

    TVector4 *pPlane = (TVector4 *)a_pUnk;
    for (TINT i = 0; i < iCount; i++, pPlane++) {
        TFLOAT fDistance = pPlane->x * oSphere.x + pPlane->y * oSphere.z +
                           pPlane->z * oSphere.y - pPlane->w;
        if (fDistance < fLimit) {
            bInside = TFALSE;
            break;
        }
    }

    TINT iState;
    if (!bInside) {
        iState = 0;
    } else {
        TFLOAT fDistanceSq = TVector4::DistanceSq(TUnk80195670::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), oSphere);
        if (!(fDistanceSq >= 2500.0f))
            iState = 2;
        else
            iState = 1;
    }

    if (iState != m_iUnkCC)
        Unk7F084790((void *)iState, iCount);
    m_iUnkCC = iState;

    if (pMesh->m_iUnk24 != 0) {
        if (!bInside)
            Unk7F082814(0);
    } else if (bInside) {
        Unk7F082814(1);
    }

    if (bInside)
        m_ucUnkB8 |= 0x10;
    else
        m_ucUnkB8 &= ~0x10;
    pMesh->m_iUnk24 = bInside;

    if (Unk7F084614() != 0 && (m_ucUnkB8 & 0x10))
        Unk7F083C50();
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

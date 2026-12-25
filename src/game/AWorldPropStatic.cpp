// Unit 0x7F13E6EC-0x7F13ED24 (was game/AWorldPropStatic.cpp): AWorldPropStatic
// (include/game/AWorldPropStatic.h). Linked as Matching.

#include <new>
#include "toshi/TRenderName.h"
#include "game/AWorldPropStatic.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/AEntityParams.h"
#include "game/AEntityHash.h"
#include "game/ATimmyWeapon.h"

TDEFINE_CLASS(AWorldPropStatic, ANTWorldEntityStaticMesh, 0x10000, 16);

// Shared by the slot-12 and slot-14 overrides (its code starts at
// 0x7F13EAA4). The out-of-line copy is stripped, as in the original.
static inline void AWorldPropStatic_Moved(AWorldPropStatic *a_pThis, const TVector4 &a_rOld, const TVector4 &a_rTrans)
{
    TVector4 oVec = a_pThis->GetCentre();
    a_pThis->m_pCollision->m_vCentre = oVec;
    if ((a_pThis->m_ucEntityBits & 4) != 0) {
        TFLOAT fDistSq = (a_rTrans.x - a_rOld.x) * (a_rTrans.x - a_rOld.x) +
                         (a_rTrans.z - a_rOld.z) * (a_rTrans.z - a_rOld.z);
        if (fDistSq <= 0.0f)
            return;
        AEntityHash::ms_pSingleton->InsertEntity(a_pThis, 0);
    }
}

AWorldPropStatic::AWorldPropStatic()
{
    m_pCollision = new ACollisionObject(this, 7);
}

AWorldPropStatic::AWorldPropStatic(const TPString8 &a_rName)
    : ANTWorldEntityStaticMesh(a_rName)
{
    m_pCollision = new ACollisionObject(this, 7);
}

AWorldPropStatic::~AWorldPropStatic()
{
    if (m_pCollision) {
        if (m_pCollision->m_pList)
            m_pCollision->m_pList->Destruct(3);
    }
    delete m_pCollision;
}

void AWorldPropStatic::ProcessParams(AEntityParams *a_pProperties)
{
    AStaticMesh *pMesh = &m_oStaticMesh;
    ANTWorldEntityStaticMesh::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    TVector4 oVec;
    a_pProperties->GetVector(oVec, "AABBDimensions");
    SetHalfSize(oVec);
    UpdateRadius();

    // APropBall's matching APropBall::CreateCollision and APropShrinkable read this 0x44
    // word as an int and cast it to the collision set; the model's 0x4 is
    // passed as the list's opaque entity pointer (Create only stores it).
    ACollisionModelSet *pSet = pMesh->m_pModelInstance->m_pModel->m_pCollision;
    if (pSet) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        pList->Create(pSet, (AModelInstanceView *)pMesh->m_pModelInstance->m_pSceneObject);
        m_pCollision->m_pList = pList;
    } else {
        m_pCollision->m_vHalfSize = oVec;
    }

    m_pCollision->m_iFlags |= 0x200;
    TBOOL bSolid = TTRUE;
    a_pProperties->GetIntAsBool(bSolid, "Solid");
    if (bSolid == TFALSE)
        m_pCollision->m_iFlags = bSolid;
}

void AWorldPropStatic::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntityStaticMesh::SetMatrix(a_rcTransform);
    AWorldPropStatic_Moved(this, oOld, m_vTranslation);
}

void AWorldPropStatic::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntityStaticMesh::SetPosition(a_rcPosition);
    AWorldPropStatic_Moved(this, oOld, m_vTranslation);
}

// The original's linker removed a function that used -1.0f; its constant stays
// in .rodata after the two 0.0f of the shared check above.
static TSTRIPPED TFLOAT AWorldPropStatic_StrippedConstant() { return -1.0f; }

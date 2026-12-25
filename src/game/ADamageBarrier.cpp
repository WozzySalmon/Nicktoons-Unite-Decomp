// Unit 0x7F15DC10-0x7F15E5FC: ADamageBarrier (include/game/ADamageBarrier.h).

#include <new>
#include "game/ADamageBarrier.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ATimmyWeapon.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(ADamageBarrier, ANTWorldEntity, 0x10000, 16);

ADamageBarrier::ADamageBarrier() : m_iEnabled(0)
{
}

ADamageBarrier::~ADamageBarrier()
{
    AModelInstance *pModel = m_pModel.Get();
    if (pModel != TNULL) {
        m_pModel = TNULL;
        AModelManagerView::ms_pSingleton->DestroyInstance((AModelInstanceHolderView *)pModel);
    }

    if (m_pCollision != TNULL) {
        if (m_pCollision->m_pList)
            m_pCollision->m_pList->Destruct(3);
        delete m_pCollision;
    }
}

void ADamageBarrier::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);

    TPString8 oName;
    if (a_pProperties->GetString(oName, "Model")) {
        if (((const TString8 *)oName)->Length() > 0) {
            AModelManagerView *pManager = AModelManagerView::ms_pSingleton;
            const TString8 *pName = oName;
            AModelInstance *pNew = (AModelInstance *)pManager->CreateInstance(*pName);
            m_pModel = pNew;
        }
    }

    m_pCollision = new ACollisionObject(static_cast<TObject *>(this), -1);

    TVector4 oVec;
    a_pProperties->GetVector(oVec, "AABBDimensions");
    SetHalfSize(oVec);
    UpdateRadius();

    TINT iUnk44 = (TINT)m_pModel.Get()->m_pModel->m_pCollision;
    ACollisionModelSet *pSet = (ACollisionModelSet *)(TUINT)iUnk44;
    if (pSet != TNULL) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        pList->Create(pSet, (AModelInstanceView *)m_pModel.Get()->m_pSceneObject);
        m_pCollision->m_pList = pList;
    } else {
        m_pCollision->SetHalfSize(oVec);
    }
}

void ADamageBarrier::PostCreate()
{
    AModelInstance *pModel = m_pModel.Get();
    TMatrix44 oMatrix = GetTransform();
    pModel->SetMatrix(oMatrix);
    m_pModel.Get()->SetPosition(m_vTranslation);
    m_pCollision->m_iFlags = 0;
}

void ADamageBarrier::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iEnabled == 1)
        ANTWorldEntity::OnTouched(a_rObject, a_pUnk, a_pUnk2, TNULL);
}

void ADamageBarrier::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);
}

void ADamageBarrier::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iEnabled == 1) {
        SetInHash(TTRUE);
        m_iEnabled = 0;
    } else {
        SetInHash(TFALSE);
        m_iEnabled = 1;
    }
}

void ADamageBarrier::SetEnabled(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        SetInHash(TTRUE);
        m_iEnabled = a_iUnk;
        TouchEntitiesInside();
        return;
    }
    SetInHash(TFALSE);
    m_iEnabled = 0;
}

void ADamageBarrier::TouchEntitiesInside()
{
    ABarrierTouchCallback oCallback(this);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, 1.5f, &uiCount,
                                                                         &oCallback, 1, 0x1F4, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTWorldEntity *pEntity = apFound[i].m_pEntity;
        TVector4 oVec = pEntity->m_vTranslation;
        OnTouched(*static_cast<TObject *>(pEntity), &oVec, TNULL, TNULL);
    }
}

// Shared by the slot-12 and slot-14 overrides, as AWorldPropStatic's: the
// collision filter follows the entity and the entity hash is told when it
// moved. The out-of-line copy is stripped, as in the original.
static inline void ADamageBarrier_Moved(ADamageBarrier *a_pThis, const TVector4 &a_rOld, const TVector4 &a_rTrans)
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

void ADamageBarrier::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntity::SetMatrix(a_rcTransform);
    ADamageBarrier_Moved(this, oOld, m_vTranslation);
}

void ADamageBarrier::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntity::SetPosition(a_rcPosition);
    ADamageBarrier_Moved(this, oOld, m_vTranslation);
}

// Stand-in: the -1.0f in the original's .rodata, after slot 14's 0.0f,
// belongs to a function the original linker removed.
static TSTRIPPED TFLOAT ADamageBarrier_StrippedConstant()
{
    return -1.0f;
}

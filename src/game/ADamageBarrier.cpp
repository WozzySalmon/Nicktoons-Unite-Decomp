// Unit 0x7F15DC10-0x7F15E5FC: ADamageBarrier (include/game/ADamageBarrier.h).

#include <new>
#include "game/ADamageBarrier.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ATimmyWeapon.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(ADamageBarrier, ANTWorldEntity, 0x10000, 16);

ADamageBarrier::ADamageBarrier() : m_iUnkD0(0)
{
}

ADamageBarrier::~ADamageBarrier()
{
    AModelInstance *pModel = m_pModel.Get();
    if (pModel != TNULL) {
        m_pModel = TNULL;
        TUnk801958A0::ms_pSingleton->Unk7F05F410((TUnk7F05F25C *)pModel);
    }

    if (m_pUnk20 != TNULL) {
        if (m_pUnk20->m_pList)
            m_pUnk20->m_pList->Unk7F067DFC(3);
        delete m_pUnk20;
    }
}

void ADamageBarrier::Unk7F0828CC(AEntityParams *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);

    TPString8 oName;
    if (a_pProperties->Unk7F069F8C(oName, "Model")) {
        if (((const TString8 *)oName)->Length() > 0) {
            TUnk801958A0 *pManager = TUnk801958A0::ms_pSingleton;
            const TString8 *pName = oName;
            AModelInstance *pNew = (AModelInstance *)pManager->Unk7F05F25C(*pName);
            m_pModel = pNew;
        }
    }

    m_pUnk20 = new ACollisionObject(static_cast<TObject *>(this), -1);

    TVector4 oVec;
    a_pProperties->Unk7F069D88(oVec, "AABBDimensions");
    Unk7F082B04(oVec);
    Unk7F0827A0();

    TINT iUnk44 = (TINT)m_pModel.Get()->m_pUnk18->m_pCollision;
    ACollisionModelSet *pSet = (ACollisionModelSet *)(TUINT)iUnk44;
    if (pSet != TNULL) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)m_pModel.Get()->m_pUnk04);
        m_pUnk20->m_pList = pList;
    } else {
        m_pUnk20->SetUnk20(oVec);
    }
}

void ADamageBarrier::Unk7F084654()
{
    AModelInstance *pModel = m_pModel.Get();
    TMatrix44 oMatrix = Unk7F083F24();
    pModel->Unk7F05BBDC(oMatrix);
    m_pModel.Get()->Unk7F05BEC0(m_vTranslation);
    m_pUnk20->m_iUnk38 = 0;
}

void ADamageBarrier::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iUnkD0 == 1)
        ANTWorldEntity::Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, TNULL);
}

void ADamageBarrier::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
}

void ADamageBarrier::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnkD0 == 1) {
        Unk7F0823C4(TTRUE);
        m_iUnkD0 = 0;
    } else {
        Unk7F0823C4(TFALSE);
        m_iUnkD0 = 1;
    }
}

void ADamageBarrier::Unk7F15E184(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        Unk7F0823C4(TTRUE);
        m_iUnkD0 = a_iUnk;
        Unk7F15E1E4();
        return;
    }
    Unk7F0823C4(TFALSE);
    m_iUnkD0 = 0;
}

void ADamageBarrier::Unk7F15E1E4()
{
    TUnk7F15E538 oCallback(this);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, 1.5f, &uiCount,
                                                                         &oCallback, 1, 0x1F4, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTWorldEntity *pEntity = apFound[i].m_pEntity;
        TVector4 oVec = pEntity->m_vTranslation;
        Unk7F0836B8(*static_cast<TObject *>(pEntity), &oVec, TNULL, TNULL);
    }
}

// Shared by the slot-12 and slot-14 overrides, as AWorldPropStatic's: the
// collision filter follows the entity and the entity hash is told when it
// moved. The out-of-line copy is stripped, as in the original.
static inline void ADamageBarrier_Moved(ADamageBarrier *a_pThis, const TVector4 &a_rOld, const TVector4 &a_rTrans)
{
    TVector4 oVec = a_pThis->Unk7F0847A8();
    a_pThis->m_pUnk20->m_vUnk10 = oVec;
    if ((a_pThis->m_ucUnkB8 & 4) != 0) {
        TFLOAT fDistSq = (a_rTrans.x - a_rOld.x) * (a_rTrans.x - a_rOld.x) +
                         (a_rTrans.z - a_rOld.z) * (a_rTrans.z - a_rOld.z);
        if (fDistSq <= 0.0f)
            return;
        AEntityHash::ms_pSingleton->Unk7F075594(a_pThis, 0);
    }
}

void ADamageBarrier::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntity::Unk7F083FF4(a_rcTransform);
    ADamageBarrier_Moved(this, oOld, m_vTranslation);
}

void ADamageBarrier::Unk7F084118(const TVector4 &a_rcPosition)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntity::Unk7F084118(a_rcPosition);
    ADamageBarrier_Moved(this, oOld, m_vTranslation);
}

// Stand-in: the -1.0f in the original's .rodata, after slot 14's 0.0f,
// belongs to a function the original linker removed.
static TSTRIPPED TFLOAT ADamageBarrier_StrippedConstant()
{
    return -1.0f;
}

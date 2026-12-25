// Unit 0x7F0DC3B4-0x7F0DCBC4 (was game/AGhostGuard.cpp): AGhostGuard
// (include/game/AGhostGuard.h, include/game/AGhost.h).

#include <new>
// Nothing here uses these directly, but the original's .rodata has their
// strings after "bad_alloc" (TRenderName.h's "", the message and the two
// HAL names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AGhostGuard.h"
#include "game/AWeaponGhostBaton.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "toshi/TPString8Static.h"

// Pooled string (a TPString8Static fills it in).
static TPString8Static s_strGhostGuard = "ghostguard";

TDEFINE_CLASS(AGhostGuard, AGhost, 0x10000, 16);

AGhostGuard::AGhostGuard()
    : AGhost(s_strGhostGuard.m_oString)
{
    CreateComponents();
    ResetGhost();

    m_iWeaponBone = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    m_pWeapon = new AWeaponGhostBaton();
    m_pWeapon->SetOwner(pChar);

    m_pWeapon->SetGhostly(m_iGhostState != 3);
    this->AGhostGuard::UpdateAttachments();

    AModelInstance *pModel = m_pWeapon->GetModel();
    {
        TString8 sSecondLocator("locator_01");
        m_iWeaponBone2 = pModel->GetBone(sSecondLocator);
    }

    m_uiRibbonColour = 0x30E62EFF;
    m_fRibbonScale = 0.9f;
    m_iCanPossess = 0;
    m_iUnk410 = 0;

    pChar->m_pAnimatable->GetModelRef()->SetCallback(&AGhostGuard::UpdateAttachmentsCallback, this);
}

AGhostGuard::~AGhostGuard()
{
    delete m_pWeapon;
}

// The product comes back by value: the original copies it to a temporary
// and then into mOut.
static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 mResult;
    mResult.Multiply(a_rcLeft, a_rcRight);
    return mResult;
}

void AGhostGuard::UpdateAttachments()
{
    TMatrix44 mBone, mLocal, mOut;

    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->GetBoneLocalMatrix(m_iWeaponBone, mBone);
    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->m_pSceneObject->m_TransformObject.GetLocalMatrixImp(mLocal);

    mOut = Multiply(mLocal, mBone);

    m_pWeapon->GetModel()->SetMatrix(mOut);
}

void AGhostGuard::UpdateAttachmentsCallback(void *a_pArg)
{
    static_cast<AGhostGuard *>(a_pArg)->UpdateAttachments();
}

void AGhostGuard::GetIceCubeSize(TVector4 &a_rOut)
{
    ANTWorldEntity::GetIceCubeSize(a_rOut);
    a_rOut.Multiply(TVector4(2.0f, 2.0f, 1.0f));
}

// Inline in the original: emitted after the static initialiser, in this
// order.
inline TINT AGhostGuard::GetEnemyType()
{
    return 0xF;
}

inline TINT AGhostGuard::Unk7F080474()
{
    return 0;
}

inline void AGhostGuard::PostCreate()
{
    ANTWorldEntityAnimated::PostCreate();
}

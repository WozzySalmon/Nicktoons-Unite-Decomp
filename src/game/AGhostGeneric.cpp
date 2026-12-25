// Unit 0x7F0DF328-0x7F0DFAB0 (was game/AGhostGeneric.cpp): AGhostGeneric
// (include/game/AGhostGeneric.h, include/game/AGhost.h).

#include <new>
// Nothing here uses these directly, but the original's .rodata has their
// strings after "bad_alloc" (TRenderName.h's "", the message and the two
// HAL names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AGhostGeneric.h"
#include "game/AWeaponGhostMace.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "toshi/TPString8Static.h"

// Pooled string (a TPString8Static fills it in).
static TPString8Static s_strGhostGen = "ghostgen";

TDEFINE_CLASS(AGhostGeneric, AGhost, 0x10000, 16);

AGhostGeneric::AGhostGeneric()
    : AGhost(s_strGhostGen.m_oString)
{
    CreateComponents();
    ResetGhost();

    m_iWeaponBone = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator"));

    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this));
    m_pWeapon = new AWeaponGhostMace();
    m_pWeapon->SetOwner(pChar);

    m_pWeapon->SetGhostly(m_iGhostState != 3);
    this->AGhostGeneric::UpdateAttachments();

    AModelInstance *pModel = m_pWeapon->GetModel();
    {
        TString8 sSecondLocator("locator_01");
        m_iWeaponBone2 = pModel->GetBone(sSecondLocator);
    }

    m_uiRibbonColour = 0x30E62EFF;
    m_fRibbonScale = 0.9f;
    m_iCanPossess = 1;
    m_iUnk410 = 0;

    pChar->m_pAnimatable->GetModelRef()->SetCallback(&AGhostGeneric::UpdateAttachmentsCallback, this);
}

AGhostGeneric::~AGhostGeneric()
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

void AGhostGeneric::UpdateAttachments()
{
    TMatrix44 mBone, mLocal, mOut;

    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->GetBoneLocalMatrix(m_iWeaponBone, mBone);
    static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))->m_pAnimatable->GetModelRef()->m_pSceneObject->m_TransformObject.GetLocalMatrixImp(mLocal);

    mOut = Multiply(mLocal, mBone);

    m_pWeapon->GetModel()->SetMatrix(mOut);
}

// The model's callback (registered in the constructor): a_pArg is the ghost.
void AGhostGeneric::UpdateAttachmentsCallback(void *a_pArg)
{
    static_cast<AGhostGeneric *>(a_pArg)->UpdateAttachments();
}

// Inline in the original: emitted after the static initialiser.
inline TINT AGhostGeneric::GetEnemyType()
{
    return 0x10;
}

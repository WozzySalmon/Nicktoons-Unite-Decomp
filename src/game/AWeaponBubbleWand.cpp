// Unit 0x7F18CDDC-0x7F18D698: AWeaponBubbleWand.

#include <new>
// The original's .rodata has TRenderName's message and the two texture HAL
// names between "bad_alloc" and the unit's own strings, as in
// game/AWeaponGhostPhaseable.cpp.
#include "toshi/TTextureFactory.h"
#include "game/AWeaponBubbleWand.h"
#include "toshi/TString8.h"

// The pooled-name global whose address AParticleManager::StartEffect receives.
extern TPString8 lbl_80196E9C __asm__("lbl_80196E9C");

TDEFINE_CLASS(AWeaponBubbleWand, TObject, 0x10000, 4);

AWeaponBubbleWand::AWeaponBubbleWand()
{
    m_iUnk14 = 0;
    m_pUnk18 = TNULL;
    m_pUnk1C = TNULL;
    AModelManager *pManager = lbl_801958A0;
    {
        TString8 oName("bob_bubblewand", 0);
        m_pUnk04 = pManager->CreateInstance(oName);
    }
    m_pUnk04->SetVisible(0);
    m_pUnk04->Unk7F05D0AC();
    AModelInstance *pModel2 = m_pUnk04;
    {
        TString8 oNozzle("nozzle", 0);
        m_iUnk10 = pModel2->FindBone(oNozzle);
    }
    new ABombManager;
}

AWeaponBubbleWand::~AWeaponBubbleWand()
{
    AModelInstance *pModel = m_pUnk04;
    if (pModel) {
        m_pUnk04 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    ABombManager *pUnk = ABombManager::ms_pSingleton;
    if (pUnk)
        delete pUnk;
}

void AWeaponBubbleWand::StartBubble(TINT a_iUnk)
{
    // Blows a bubble bomb in front of the wand, unless the ground is too
    // close below it.
    TMatrix44 oMatrix;
    m_pUnk04->GetBoneMatrix(m_iUnk10, oMatrix);
    TVector4 vForward = static_cast<ANTWorldEntity *>(m_pEntity)->GetFacing();
    vForward.Normalise();
    vForward.w = 1.0f;
    vForward.Multiply(AGameplayData::ms_pSingleton->m_pWeapons->m_fBubbleSpeed);
    TVector4 vPosition = oMatrix.GetTranslation() + vForward;
    vPosition.w = 1.0f;
    TVector4 vGround = vPosition;
    if (IsBlocked(vGround) == TFALSE) {
        APropBomb *pBomb = ABombManager::ms_pSingleton->TakeBomb();
        if (pBomb) {
            pBomb->m_iUnk25C = (TINT)m_pEntity;
            pBomb->SetCollisionEnabled(0);
            pBomb->SetPosition(vPosition);
            pBomb->StartFuse(m_iUnk14);
            if (m_iUnk14 == 1)
                m_pUnk1C = pBomb;
            else
                GetShotCost(0, 1);
        }
    }
    m_iUnk14 = 0;
}

// Transforms a vector in place. An inline function: the call passes its
// reference parameter twice (addi r3; mr r5, r3) where a direct call reuses
// the vector's address register.
static inline void TransformInPlace(TVector4 &a_rVector, const TMatrix44 &a_rcMatrix)
{
    TMatrix44::TransformVector(a_rVector, a_rcMatrix, a_rVector);
}

void AWeaponBubbleWand::Update(TFLOAT a_fDeltaTime)
{
    if (!m_pUnk1C)
        return;
    // The bomb follows the nozzle, turned with the holder.
    TMatrix44 oMatrix;
    m_pUnk04->GetBoneMatrix(m_iUnk10, oMatrix);
    TVector4 vTranslation = oMatrix.GetTranslation();
    oMatrix = static_cast<ANTWorldEntity *>(m_pEntity)->GetTransform();
    oMatrix.SetTranslation(vTranslation);
    TVector4 vOffset = *m_pUnk1C->GetHalfSize();
    vOffset.x = 0.0f;
    TVector4 vPosition = vOffset;
    TransformInPlace(vPosition, oMatrix);
    m_pUnk1C->SetPosition(vPosition);
}

// Stands for a member the original linker stripped: its -1.0f constant
// follows the update's 0.0f in this unit's .rodata.
TSTRIPPED TFLOAT AWeaponBubbleWand::UnkStripped1() { return -1.0f; }

void AWeaponBubbleWand::ReleaseBubble()
{
    m_pUnk1C->PickUp();
    m_pUnk1C = TNULL;
    GetShotCost(1, 1);
}

void AWeaponBubbleWand::SetVisible(TBOOL a_bUnk)
{
    AWeapon::SetVisible(a_bUnk);
    if (a_bUnk) {
        if (!m_pUnk18)
            m_pUnk18 = static_cast<AParticleSystemGeneric *>(AParticleManager::ms_pSingleton->StartEffect(
                lbl_80196E9C, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 0));
    }
    else if (m_pUnk18) {
        m_pUnk18->StopEmitting(0, 1);
        m_pUnk18 = TNULL;
    }
}

void AWeaponBubbleWand::SetWandMatrix(const TMatrix44 &a_rcTransform)
{
    m_pUnk04->SetMatrix(a_rcTransform);
    if (m_pUnk18) {
        m_pUnk18->Start();
        TMatrix44 oMatrix;
        m_pUnk04->GetBoneMatrix(m_iUnk10, oMatrix);
        m_pUnk18->m_vPosition = oMatrix.GetTranslation();
    }
}

TBOOL AWeaponBubbleWand::IsBlocked(TVector4 &a_rOut)
{
    a_rOut.w = AGameplayData::ms_pSingleton->m_pWeapons->m_fUnk54;
    TVector4 oNegY = TVector4::VEC_NEGY;
    return ACollisionManager2::ms_pSingleton->CollideSphere(
        &a_rOut,
        &AGameplayData::ms_pSingleton->m_pWeapons->m_fUnk54,
        &oNegY,
        static_cast<ANTWorldEntity *>(m_pEntity)->m_pCollision,
        TNULL, 0, 0xC1, 0x27) != TNULL;
}

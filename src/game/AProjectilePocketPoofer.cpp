// Unit 0x7F186D10-0x7F1875A8 (was game/AProjectilePocketPoofer.cpp): the
// AProjectilePocketPoofer projectile (include/game/AProjectilePocketPoofer.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectilePocketPoofer.h"
#include "game/ACollisionObject.h"
#include "game/APlayerEntity.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AGameplayData.h"
#include "game/AWeaponManager.h"
#include "game/ACollisionManager2.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 g_strPooferPuff;
extern TPString8 g_strPooferStar;
extern TPString8 g_strPooferStarExplosion;
extern TPString8 g_strStarTrail;

extern TINT g_uiProjectileHitMask __asm__("g_uiProjectileHitMask");

TDEFINE_CLASS(AProjectilePocketPoofer, AProjectile, 0x10000, 16);

AProjectilePocketPoofer::AProjectilePocketPoofer()
    : AProjectile(6)
{
    m_fProgress = 0.0f;
    m_pShooter = TNULL;
    m_pEffect2 = TNULL;
    m_pEffect1 = TNULL;
    m_pParticle = TNULL;
    m_iKind = 0;
}

AProjectilePocketPoofer::~AProjectilePocketPoofer() {}

void AProjectilePocketPoofer::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();

    m_fProgress = 0.0f;
}

void AProjectilePocketPoofer::SetUp(ANTWorldEntity *a_pOwner, TINT a_iType)
{
    m_pShooter = a_pOwner;
    m_iKind = a_iType;
    if (a_iType != 0)
        m_vVelocity.Multiply(2.0f);

    TVector4 oDirection(m_vVelocity);
    oDirection.Normalise();
    m_pEffect1 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strStarTrail, m_vPosition, oDirection, TTRUE);
    m_pEffect2 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strPooferStar, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffect2) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pEffect2)->GetEmitter(g_strPooferStar);
        TINT iType = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0xC), 0xC);
        AParticle *pParticle = (AParticle *)pObj->EmitOne();
        if ((m_pParticle = pParticle) != TNULL) {
            TFLOAT fUnk5C;
            if (a_iType != 0) {
                if (iType == 2)
                    fUnk5C = 2.0f;
                else
                    fUnk5C = 1.2f;
            } else {
                fUnk5C = 0.8f;
            }
            pParticle->m_fSize = fUnk5C;
            m_pParticle->m_vPosition = m_vPosition;
        }
    }
}

void AProjectilePocketPoofer::Finish()
{
    if (m_iActive == 0)
        return;

    AParticleManager::ms_pSingleton->StartEffect(
        g_strPooferStarExplosion, m_vPosition, TVector4::VEC_NEGY, TTRUE);
    AParticleManager::ms_pSingleton->StartEffect(
        g_strPooferPuff, m_vPosition, TVector4::VEC_NEGY, TTRUE);
    if (m_pEffect1) {
        m_pEffect1->StopEmitting(0, 1);
        m_pEffect1 = TNULL;
    }
    if (m_pParticle) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
    }
    if (m_pEffect2) {
        m_pEffect2->Kill();
        m_pEffect2 = TNULL;
    }
    m_pShooter = TNULL;
    AProjectile::Finish();
}

void AProjectilePocketPoofer::OnLifeTimeEnd()
{
    Finish();
}

void AProjectilePocketPoofer::Update(TFLOAT a_fDeltaTime)
{
    if (m_fProgress > 1.0f ||
        (m_fProgress = m_fProgress + a_fDeltaTime / AGameplayData::ms_pSingleton->m_pEffects->m_fPooferTime) > 1.0f) {
        Finish();
        return;
    }

    TVector4 vPrev = m_vPosition;
    AProjectile::Update(a_fDeltaTime);

    if (m_pEffect1)
        m_pEffect1->m_vPosition = m_vPosition;
    if (m_pParticle)
        m_pParticle->m_vPosition = m_vPosition;

    TVector4 vCurrent = m_vPosition;
    TVector4 vDirection = vCurrent - vPrev;
    TFLOAT fDistance = vDirection.NormaliseMag();
    TINT iType = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0xC), 0xC);
    TBOOL bBoth = iType == 2 && m_iKind == 1;

    TVector4 vHit;
    void *pUnk;
    ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideSweptSphere(
        vPrev, 0.1f, 0.0f, &vDirection, &fDistance, &vHit, &pUnk, TNULL, m_pShooter->m_pCollision,
        bBoth ? 0xD1 : 0xC1, 0x20, g_uiProjectileHitMask);
    if (pResult) {
        if ((TUINT32)(pResult->m_iOwnerKind - 1) <= 1U) {
            TObject &rObject = *pResult->m_pOwner;
            ANTWorldEntity &rTarget = static_cast<ANTWorldEntity &>(rObject);
            if (rObject.IsA(&APlayerEntity::ms_oClass))
                return;
            TVector4 vSum = vPrev + vDirection * fDistance;
            TINT iFlag;
            if (iType == 2 && m_iKind == 1)
                iFlag = 0x10;
            else if ((iType == 1 && m_iKind == 1) || iType == 2)
                iFlag = 0xF;
            else
                iFlag = 0xE;
            rTarget.HandleMessage(static_cast<TObject *>(this), iFlag, &vSum);
        }
        Finish();
    }
}

TFLOAT AProjectilePocketPoofer::StrippedNegOne() { return -1.0f; }

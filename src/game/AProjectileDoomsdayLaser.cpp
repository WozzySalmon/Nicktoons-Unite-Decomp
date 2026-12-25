// Unit 0x7F17DB40-0x7F17F2C4: AProjectileDoomsdayLaser
// (include/game/AProjectileDoomsdayLaser.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TModel.h"
#include "toshi/TMath.h"
#include "game/AProjectileDoomsdayLaser.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANamedAnimationSet.h"
#include "game/ANTCharEntity.h"
#include "game/AParticle.h"
#include "game/ARandom.h"
#include "game/ATimmyWeapon.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AModelManager.h"
#include "game/ACollisionManager2.h"

extern TPString8 g_strAnimLoop __asm__("g_strAnimLoop");

extern TPString8 g_strDdtrooperTrail __asm__("g_strDdtrooperTrail");

extern TPString8 g_strFxDdaytroopermissile __asm__("g_strFxDdaytroopermissile");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

TDEFINE_CLASS_NORUNTIME(AProjectileDoomsdayLaser, AProjectile, 0x10000, 1);

AProjectileDoomsdayLaser::AProjectileDoomsdayLaser(TINT a_iUnk38, TINT a_iUnkC4, TINT a_iUnkC8)
    : AProjectile(a_iUnk38),
      m_pModel(TNULL),
      m_pMissile(TNULL),
      m_pMissileAnimation(TNULL),
      m_pTrail(TNULL),
      m_fSpiralAngle(0.0f),
      m_fSpiralOffset(0.0f),
      m_fStartDelay(0.0f),
      m_mStart(TMatrix44::IDENTITY),
      m_fSpiralDistance(0.0f),
      m_pShooter(TNULL),
      m_iShotState(0),
      m_fTime(0.0f),
      m_iPhased(0),
      m_iNormalFilter(a_iUnkC4),
      m_iPhasedFilter(a_iUnkC8),
      m_oShadow(this, 0x561588FF, 3.0f)
{
}

AProjectileDoomsdayLaser::~AProjectileDoomsdayLaser()
{
    Finish();
}

void AProjectileDoomsdayLaser::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_iShotState = 1;
    m_fTime = 0.0f;
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();

    m_vLastPosition = a_rUnk10;

    {
        AModelManager *pMgr = g_pModelManager;
        TString8 sName("fx_ddaytroopermissileadd");
        m_pModel = pMgr->CreateInstance(sName);
    }
    m_pModel->SetVisible(1);
    m_pModel->SetBlendModeAlpha();
    m_pModel->m_iFlags |= 0x10;

    {
        AAnimatableObjectManagerView *pUnk = AAnimatableObjectManagerView::ms_pSingleton;
        void *pFound = pUnk->FindType(&g_strFxDdaytroopermissile);
        if (pFound == TNULL) {
            m_pMissile = pUnk->CreateObjectFromModel("fx_ddaytroopermissile", 0, 0);
        }
        else {
            m_pMissile = pUnk->CreateObjectFromType(pFound, 0, 0);
        }
    }

    CreateAnimations();

    m_pMissile->GetModelRef()->SetBlendModeByClass();
    m_pMissile->GetModelRef()->m_iFlags |= 0x10;

    m_pMissile->PlayAnimation(g_strAnimLoop);
    m_pMissile->SetVisible(1);

    {
        AParticleSystemGeneric *pEffect = static_cast<AParticleSystemGeneric *>(AParticleManager::ms_pSingleton->StartEffect(g_strDdtrooperTrail, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE));
        if (pEffect) {
            m_pTrail = pEffect->GetEmitter(g_strDdtrooperTrail);
        }
    }

    {
        TVector4 vDir = m_vVelocity;
        vDir.Normalise();
        m_mStart = TMatrix44::IDENTITY;
        const TVector4 &rUp = TVector4::VEC_NEGY;
        if (TMath::Abs(TVector4::DotProduct3(vDir, rUp)) < 0.9f) {
            m_mStart.LookAtDirection(vDir, rUp);
        }
        else {
            m_mStart.LookAtDirection(vDir, TVector4::VEC_POSX);
        }

        m_mStart.GetTranslation() = m_vPosition;
    }

    m_fSpiralDistance = 0.0f;
    {
        TFLOAT fMin = 0.05f;
        TFLOAT fMax = 0.1f;
        m_fStartDelay = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
    }
    {
        TFLOAT fTwoPi = g_fTwoPi;
        m_fSpiralOffset = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
        m_fSpiralAngle = 0.0f;
    }

    m_oShadow.Start();
}

void AProjectileDoomsdayLaser::Update(TFLOAT a_fDeltaTime)
{
    TINT iUnk;
    TINT iType;

    if (m_pShooter->m_iPossessed != 0) {
        iUnk = m_iPhasedFilter;
        iType = 0xC1;
    }
    else {
        iUnk = m_iNormalFilter;
        iType = -0x93;
    }

    if (m_fStartDelay > 0.0f) {
        m_fStartDelay -= a_fDeltaTime;
        if (m_fStartDelay < 0.0f) {
            TFLOAT fMin = 0.05f;
            TFLOAT fMax = 0.1f;
            m_fStartDelay = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
            TFLOAT fTwoPi = g_fTwoPi;
            m_pModel->m_fTurn = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
        }
    }

    m_fTime += a_fDeltaTime;

    if (m_iShotState == 1) {
        AProjectile::Update(a_fDeltaTime);

        if (m_pModel) {
            m_pModel->SetPosition(m_vPosition);
        }

        if (m_pMissile) {
            m_pMissile->GetModelRef()->SetPosition(m_vPosition);
        }

        m_oShadow.UpdateBelowOwner();

        {
            TFLOAT fStep = g_fTwoPi * 0.1f;
            TINT iCount = (TINT)((g_fTwoPi * 4.0f * m_fTime - m_fSpiralAngle) / fStep);
            TFLOAT fDistStep = (TVector4::Distance(m_mStart.GetTranslation(), m_vPosition) - m_fSpiralDistance) / (TFLOAT)iCount;
            for (TINT i = 0; i < iCount; i++) {
                TFLOAT fScale = 0.25f;
                AParticle *pParticle = (AParticle *)m_pTrail->EmitOne();
                TFLOAT fSin;
                TFLOAT fCos;
                TMath::SinCos(m_fSpiralAngle + m_fSpiralOffset, fSin, fCos);
                if (pParticle) {
                    pParticle->SetPosition(m_mStart.GetTranslation() +
                                           m_mStart.AsBasisVector4(BASISVECTOR_RIGHT) * (fSin * fScale) +
                                           m_mStart.AsBasisVector4(BASISVECTOR_UP) * (fCos * fScale) +
                                           m_mStart.AsBasisVector4(BASISVECTOR_FORWARD) * m_fSpiralDistance);
                }
                m_fSpiralDistance += fDistStep;
                m_fSpiralAngle += fStep;
            }
        }

        {
            TVector4 vDir = m_vVelocity;
            TFLOAT fMag = vDir.NormaliseMag() * a_fDeltaTime;
            {
                TVector4 vPos = m_vPosition + vDir * 1.0f;
                m_vLastPosition = vPos;
            }

            if (m_fTime >= 1.0f) {
                m_iShotState = 2;
                m_fTime = 0.0f;
                return;
            }

            ACollisionObject *pHit;
            if (m_iPhased == 0) {
                pHit = CheckHit(iType);
            }
            else {
                pHit = CheckHit(-1);
            }
            if (pHit) {
                if ((TUINT)(pHit->m_iOwnerKind - 1) <= 1U) {
                    TVector4 vPos = m_vPosition + vDir * fMag;
                    TObject &rObject = *pHit->m_pOwner;
                    ANTWorldEntity &rTarget = static_cast<ANTWorldEntity &>(rObject);
                    rTarget.HandleMessage(static_cast<TObject *>(this), iUnk, &vPos);
                }
                Finish();
                return;
            }
        }
    }
    else {
        AProjectile::Update(a_fDeltaTime);
        // Each starts at 1 and is lowered on its own: the original computes
        // the two differences separately and loads 1.0f again for the w below.
        TFLOAT fAlpha = 1.0f;
        fAlpha -= 2.0f * m_fTime;
        TFLOAT fScale = 1.0f;
        fScale -= 2.0f * m_fTime;

        if (fAlpha < 0.0f || fScale <= 0.0f) {
            Finish();
            return;
        }

        if (m_pModel) {
            m_pModel->SetPosition(m_vPosition);
            m_pModel->SetOpacity(fAlpha);
            m_pModel->m_vScale.Set(fScale, fScale, fScale, 1.0f);
        }

        if (m_pMissile) {
            m_pMissile->GetModelRef()->SetPosition(m_vPosition);
            m_pMissile->GetModelRef()->SetOpacity(fAlpha);
            m_pMissile->GetModelRef()->m_vScale.Set(fScale, fScale, fScale, 1.0f);
        }
    }
}

ACollisionObject *AProjectileDoomsdayLaser::CheckHit(TINT a_iUnk)
{
    // The sphere's radius goes in w; declared first, as its constant comes
    // before 0.5f in the original's pool.
    const TFLOAT fRadius = 0.2f;
    TFLOAT fUnk30 = 0.5f;
    TVector4 vPos = m_vPosition;
    TUINT8 aUnk20[0x10];
    vPos.w = fRadius;

    return ACollisionManager2::ms_pSingleton->CollideSphere(
        &vPos,
        &fUnk30,
        aUnk20,
        m_pShooter->m_pCollision,
        0,
        0,
        a_iUnk,
        0x27);
}

void AProjectileDoomsdayLaser::UpdateBillboards()
{
    if (RefDiffers(0, &m_pModel) != 0) {
        m_pModel->UpdateBillboard();
    }

    if (m_pMissile)
        m_pMissile->GetModelRef()->UpdateBillboard();
}

void AProjectileDoomsdayLaser::Finish()
{
    m_iShotState = 0;
    if (m_pModel) {
        AModelInstance *pOld = m_pModel.Get();
        m_pModel = TNULL;
        g_pModelManager->DestroyInstance(pOld);
    }
    if (m_pMissile) {
        if (m_pMissileAnimation) {
            m_pMissile->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pMissileAnimation);
            delete m_pMissileAnimation;
            m_pMissileAnimation = TNULL;
        }
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pMissile);
        m_pMissile = TNULL;
    }
    if (m_pTrail) {
        m_pTrail->m_pData->m_iEndTrail = 1;
        m_pTrail = TNULL;
    }
    m_oShadow.Stop();
    AProjectile::Finish();
}

void AProjectileDoomsdayLaser::CreateAnimations()
{
    m_pMissileAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pMissileAnimation->Create(&g_strAnimLoop, m_pMissile->GetModelRef()->GetSkeleton(), oVec);
    m_pMissile->m_oAnimations.GetNamedAnimationSet()->AddAnimation(m_pMissileAnimation);
}

TFLOAT AProjectileDoomsdayLaser::GetShadowHeight()
{
    return 1.5625f;
}

TFLOAT AProjectileDoomsdayLaser::GetShadowScale()
{
    return 1.0f;
}

void AProjectileDoomsdayLaser::OnLifeTimeEnd()
{
    Finish();
}

inline TINT AProjectileDoomsdayLaser::IsPhased()
{
    return m_iPhased;
}

inline void AProjectileDoomsdayLaser::SetPhased(TINT a_iUnk)
{
    m_iPhased = a_iUnk;
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT AProjectileDoomsdayLaser_StrippedConstant() { return -1.0f; }

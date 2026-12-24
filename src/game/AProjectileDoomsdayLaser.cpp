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

extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");

extern TPString8 lbl_80196F20 __asm__("lbl_80196F20");

extern TPString8 lbl_80197004 __asm__("lbl_80197004");

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

TDEFINE_CLASS_NORUNTIME(AProjectileDoomsdayLaser, AProjectile, 0x10000, 1);

AProjectileDoomsdayLaser::AProjectileDoomsdayLaser(TINT a_iUnk38, TINT a_iUnkC4, TINT a_iUnkC8)
    : AProjectile(a_iUnk38),
      m_pUnk40(TNULL),
      m_pUnk44(TNULL),
      m_pUnk48(TNULL),
      m_pUnk4C(TNULL),
      m_fUnk50(0.0f),
      m_fUnk54(0.0f),
      m_fUnk58(0.0f),
      m_mUnk60(TMatrix44::IDENTITY),
      m_fUnkA0(0.0f),
      m_pUnkA4(TNULL),
      m_iUnkA8(0),
      m_fUnkAC(0.0f),
      m_iUnkC0(0),
      m_iUnkC4(a_iUnkC4),
      m_iUnkC8(a_iUnkC8),
      m_oUnkCC(this, 0x561588FF, 3.0f)
{
}

AProjectileDoomsdayLaser::~AProjectileDoomsdayLaser()
{
    Finish();
}

void AProjectileDoomsdayLaser::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_iUnkA8 = 1;
    m_fUnkAC = 0.0f;
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();

    m_vUnkB0 = a_rUnk10;

    {
        AModelManager *pMgr = lbl_801958A0;
        TString8 sName("fx_ddaytroopermissileadd");
        m_pUnk40 = pMgr->CreateInstance(sName);
    }
    m_pUnk40->SetVisible(1);
    m_pUnk40->SetBlendModeAlpha();
    m_pUnk40->m_iFlags |= 0x10;

    {
        AAnimatableObjectManagerView *pUnk = AAnimatableObjectManagerView::ms_pSingleton;
        void *pFound = pUnk->FindType(&lbl_80197004);
        if (pFound == TNULL) {
            m_pUnk44 = pUnk->CreateObjectFromModel("fx_ddaytroopermissile", 0, 0);
        }
        else {
            m_pUnk44 = pUnk->CreateObjectFromType(pFound, 0, 0);
        }
    }

    CreateAnimations();

    m_pUnk44->GetModelRef()->SetBlendModeByClass();
    m_pUnk44->GetModelRef()->m_iFlags |= 0x10;

    m_pUnk44->PlayAnimation(lbl_80196E60);
    m_pUnk44->SetVisible(1);

    {
        AParticleSystemGeneric *pEffect = static_cast<AParticleSystemGeneric *>(AParticleManager::ms_pSingleton->StartEffect(lbl_80196F20, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE));
        if (pEffect) {
            m_pUnk4C = pEffect->GetEmitter(lbl_80196F20);
        }
    }

    {
        TVector4 vDir = m_vUnk20;
        vDir.Normalise();
        m_mUnk60 = TMatrix44::IDENTITY;
        const TVector4 &rUp = TVector4::VEC_NEGY;
        if (TMath::Abs(TVector4::DotProduct3(vDir, rUp)) < 0.9f) {
            m_mUnk60.LookAtDirection(vDir, rUp);
        }
        else {
            m_mUnk60.LookAtDirection(vDir, TVector4::VEC_POSX);
        }

        m_mUnk60.GetTranslation() = m_vUnk10;
    }

    m_fUnkA0 = 0.0f;
    {
        TFLOAT fMin = 0.05f;
        TFLOAT fMax = 0.1f;
        m_fUnk58 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
    }
    {
        TFLOAT fTwoPi = lbl_801984D0;
        m_fUnk54 = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
        m_fUnk50 = 0.0f;
    }

    m_oUnkCC.Start();
}

void AProjectileDoomsdayLaser::Update(TFLOAT a_fDeltaTime)
{
    TINT iUnk;
    TINT iType;

    if (m_pUnkA4->m_iPossessed != 0) {
        iUnk = m_iUnkC8;
        iType = 0xC1;
    }
    else {
        iUnk = m_iUnkC4;
        iType = -0x93;
    }

    if (m_fUnk58 > 0.0f) {
        m_fUnk58 -= a_fDeltaTime;
        if (m_fUnk58 < 0.0f) {
            TFLOAT fMin = 0.05f;
            TFLOAT fMax = 0.1f;
            m_fUnk58 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
            TFLOAT fTwoPi = lbl_801984D0;
            m_pUnk40->m_fUnk30 = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
        }
    }

    m_fUnkAC += a_fDeltaTime;

    if (m_iUnkA8 == 1) {
        AProjectile::Update(a_fDeltaTime);

        if (m_pUnk40) {
            m_pUnk40->SetPosition(m_vUnk10);
        }

        if (m_pUnk44) {
            m_pUnk44->GetModelRef()->SetPosition(m_vUnk10);
        }

        m_oUnkCC.UpdateBelowOwner();

        {
            TFLOAT fStep = lbl_801984D0 * 0.1f;
            TINT iCount = (TINT)((lbl_801984D0 * 4.0f * m_fUnkAC - m_fUnk50) / fStep);
            TFLOAT fDistStep = (TVector4::Distance(m_mUnk60.GetTranslation(), m_vUnk10) - m_fUnkA0) / (TFLOAT)iCount;
            for (TINT i = 0; i < iCount; i++) {
                TFLOAT fScale = 0.25f;
                AParticle *pParticle = (AParticle *)m_pUnk4C->EmitOne();
                TFLOAT fSin;
                TFLOAT fCos;
                TMath::SinCos(m_fUnk50 + m_fUnk54, fSin, fCos);
                if (pParticle) {
                    pParticle->SetPosition(m_mUnk60.GetTranslation() +
                                           m_mUnk60.AsBasisVector4(BASISVECTOR_RIGHT) * (fSin * fScale) +
                                           m_mUnk60.AsBasisVector4(BASISVECTOR_UP) * (fCos * fScale) +
                                           m_mUnk60.AsBasisVector4(BASISVECTOR_FORWARD) * m_fUnkA0);
                }
                m_fUnkA0 += fDistStep;
                m_fUnk50 += fStep;
            }
        }

        {
            TVector4 vDir = m_vUnk20;
            TFLOAT fMag = vDir.NormaliseMag() * a_fDeltaTime;
            {
                TVector4 vPos = m_vUnk10 + vDir * 1.0f;
                m_vUnkB0 = vPos;
            }

            if (m_fUnkAC >= 1.0f) {
                m_iUnkA8 = 2;
                m_fUnkAC = 0.0f;
                return;
            }

            ACollisionObject *pHit;
            if (m_iUnkC0 == 0) {
                pHit = CheckHit(iType);
            }
            else {
                pHit = CheckHit(-1);
            }
            if (pHit) {
                if ((TUINT)(pHit->m_iOwnerKind - 1) <= 1U) {
                    TVector4 vPos = m_vUnk10 + vDir * fMag;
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
        fAlpha -= 2.0f * m_fUnkAC;
        TFLOAT fScale = 1.0f;
        fScale -= 2.0f * m_fUnkAC;

        if (fAlpha < 0.0f || fScale <= 0.0f) {
            Finish();
            return;
        }

        if (m_pUnk40) {
            m_pUnk40->SetPosition(m_vUnk10);
            m_pUnk40->SetOpacity(fAlpha);
            m_pUnk40->m_vScale.Set(fScale, fScale, fScale, 1.0f);
        }

        if (m_pUnk44) {
            m_pUnk44->GetModelRef()->SetPosition(m_vUnk10);
            m_pUnk44->GetModelRef()->SetOpacity(fAlpha);
            m_pUnk44->GetModelRef()->m_vScale.Set(fScale, fScale, fScale, 1.0f);
        }
    }
}

ACollisionObject *AProjectileDoomsdayLaser::CheckHit(TINT a_iUnk)
{
    // The sphere's radius goes in w; declared first, as its constant comes
    // before 0.5f in the original's pool.
    const TFLOAT fRadius = 0.2f;
    TFLOAT fUnk30 = 0.5f;
    TVector4 vPos = m_vUnk10;
    TUINT8 aUnk20[0x10];
    vPos.w = fRadius;

    return ACollisionManager2::ms_pSingleton->CollideSphere(
        &vPos,
        &fUnk30,
        aUnk20,
        m_pUnkA4->m_pCollision,
        0,
        0,
        a_iUnk,
        0x27);
}

void AProjectileDoomsdayLaser::UpdateBillboards()
{
    if (RefDiffers(0, &m_pUnk40) != 0) {
        m_pUnk40->UpdateBillboard();
    }

    if (m_pUnk44)
        m_pUnk44->GetModelRef()->UpdateBillboard();
}

void AProjectileDoomsdayLaser::Finish()
{
    m_iUnkA8 = 0;
    if (m_pUnk40) {
        AModelInstance *pOld = m_pUnk40.Get();
        m_pUnk40 = TNULL;
        lbl_801958A0->DestroyInstance(pOld);
    }
    if (m_pUnk44) {
        if (m_pUnk48) {
            m_pUnk44->m_oUnk18.GetNamedAnimationSet()->RemoveAnimation(m_pUnk48);
            delete m_pUnk48;
            m_pUnk48 = TNULL;
        }
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pUnk44);
        m_pUnk44 = TNULL;
    }
    if (m_pUnk4C) {
        m_pUnk4C->m_pUnkC->m_iEndTrail = 1;
        m_pUnk4C = TNULL;
    }
    m_oUnkCC.Stop();
    AProjectile::Finish();
}

void AProjectileDoomsdayLaser::CreateAnimations()
{
    m_pUnk48 = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pUnk48->Create(&lbl_80196E60, m_pUnk44->GetModelRef()->GetSkeleton(), oVec);
    m_pUnk44->m_oUnk18.GetNamedAnimationSet()->AddAnimation(m_pUnk48);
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

inline TINT AProjectileDoomsdayLaser::Unk11()
{
    return m_iUnkC0;
}

inline void AProjectileDoomsdayLaser::Unk12(TINT a_iUnk)
{
    m_iUnkC0 = a_iUnk;
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT AProjectileDoomsdayLaser_StrippedConstant() { return -1.0f; }

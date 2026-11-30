// Unit 0x7F17DB40-0x7F17F2C4: AProjectileDoomsdayLaser
// (include/game/AProjectileDoomsdayLaser.h).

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
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"

extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");
extern TPString8 lbl_80196F20 __asm__("lbl_80196F20");
extern TPString8 lbl_80197004 __asm__("lbl_80197004");

TDEFINE_CLASS_NORUNTIME(AProjectileDoomsdayLaser, AProjectile, 0x10000, 1);

AProjectileDoomsdayLaser::AProjectileDoomsdayLaser(TINT a_iUnk38, TINT a_iUnkC4, TINT a_iUnkC8)
    : AProjectile(a_iUnk38)
    , m_oUnkCC(this, 0x561588FF, 3.0f)
{
    m_pUnk4C = TNULL;
    m_fUnk58 = 0.0f;
    m_pUnk40 = TNULL;
    m_pUnk44 = TNULL;
    m_pUnk48 = TNULL;
    m_fUnk50 = 0.0f;
    m_fUnk54 = 0.0f;
    m_mUnk60 = TMatrix44::IDENTITY;
    m_iUnkC4 = a_iUnkC4;
    m_iUnkC8 = a_iUnkC8;
    m_fUnkAC = 0.0f;
    m_iUnkC0 = 0;
    m_fUnkA0 = 0.0f;
    m_pUnkA4 = TNULL;
    m_iUnkA8 = 0;
}

AProjectileDoomsdayLaser::~AProjectileDoomsdayLaser()
{
    Unk06();
}

void AProjectileDoomsdayLaser::Unk07()
{
    Unk06();
}

TFLOAT AProjectileDoomsdayLaser::Unk08()
{
    return 1.5625f;
}

TFLOAT AProjectileDoomsdayLaser::Unk09()
{
    return 1.0f;
}

TINT AProjectileDoomsdayLaser::Unk11()
{
    return m_iUnkC0;
}

void AProjectileDoomsdayLaser::Unk12(TINT a_iUnk)
{
    m_iUnkC0 = a_iUnk;
}

void AProjectileDoomsdayLaser::Unk04()
{
    if (Unk7F0D11F4(0, &m_pUnk40) != 0) {
        m_pUnk40->Unk7F05D8B4();
    }

    if (m_pUnk44) {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk44->GetModelInstance();
        oRef->Unk7F05D8B4();
    }
}

void AProjectileDoomsdayLaser::Unk06()
{
    m_iUnkA8 = 0;
    if (m_pUnk40) {
        AModelInstance *pOld = m_pUnk40.Get();
        m_pUnk40 = TNULL;
        lbl_801958A0->Unk7F05F410(pOld);
    }
    if (m_pUnk44) {
        if (m_pUnk48) {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pUnk44->m_oUnk18.m_pNamedAnimationSet;
            oRef->Unk7F023B6C(m_pUnk48);
        }
        if (m_pUnk48) {
            delete m_pUnk48;
        }
        m_pUnk48 = TNULL;
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk44);
        m_pUnk44 = TNULL;
    }
    if (m_pUnk4C) {
        m_pUnk4C->m_pUnkC->m_iUnk88 = 1;
        m_pUnk4C = TNULL;
    }
    m_oUnkCC.Unk7F1E187C();
    AProjectile::Unk06();
}

void AProjectileDoomsdayLaser::Unk7F17EFEC()
{
    m_pUnk48 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oRef;
        oRef = m_pUnk44->GetModelInstance();
        m_pUnk48->Unk7F02322C(&lbl_80196E60, oRef->Unk7F05BBAC(), oVec);
    }
    {
        TRef<ANamedAnimationSet> oRef;
        oRef = m_pUnk44->m_oUnk18.m_pNamedAnimationSet;
        oRef->Unk7F023B34(m_pUnk48);
    }
}

TObject *AProjectileDoomsdayLaser::Unk7F17ECD4(TINT a_iUnk)
{
    TFLOAT fUnk30 = 0.5f;
    TVector4 vPos = m_vUnk10;
    TUINT8 aUnk20[0x10];
    vPos.w = 0.2f;

    return TUnk801958E8::ms_pSingleton->Unk7F064424(
        &vPos,
        &fUnk30,
        aUnk20,
        m_pUnkA4->m_pUnk20,
        0,
        0,
        a_iUnk,
        0x27);
}

void AProjectileDoomsdayLaser::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_iUnkA8 = 1;
    m_fUnkAC = 0.0f;
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_vUnkB0 = a_rUnk10;

    {
        TUnk7F05EF50 *pMgr = lbl_801958A0;
        TString8 sName("fx_ddaytroopermissileadd");
        m_pUnk40 = pMgr->Unk7F05F25C(sName);
    }
    m_pUnk40->Unk7F05C010(1);
    m_pUnk40->Unk7F05C808();
    m_pUnk40->m_uiUnk14 |= 0x10;

    {
        TUnk80195678 *pUnk = TUnk80195678::ms_pSingleton;
        void *pFound = pUnk->Unk7F021938(&lbl_80197004);
        if (pFound == TNULL) {
            m_pUnk44 = pUnk->Unk7F021524("fx_ddaytroopermissile", 0, 0);
        }
        else {
            m_pUnk44 = pUnk->Unk7F02149C(pFound, 0, 0);
        }
    }

    Unk7F17EFEC();

    {
        TRef<AModelInstance> oRef(m_pUnk44->GetModelInstance());
        oRef->Unk7F05CBEC();
    }
    {
        TRef<AModelInstance> oRef(m_pUnk44->GetModelInstance());
        oRef->m_uiUnk14 |= 0x10;
    }

    m_pUnk44->PlayAnimation(lbl_80196E60);
    m_pUnk44->Unk7F021188(1);

    {
        TUnk7F22CE88Obj *pEffect = static_cast<TUnk7F22CE88Obj *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F20, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE));
        if (pEffect) {
            m_pUnk4C = pEffect->Unk7F22CE88Ex(lbl_80196F20);
        }
    }

    TUnk7F1E16F0 *pCC = &m_oUnkCC;
    {
        TVector4 vDir = m_vUnk20;
        vDir.Normalise();
        m_mUnk60 = TMatrix44::IDENTITY;

        if (TMath::Abs(vDir.Unk7F299154(TVector4::VEC_NEGY)) >= 0.9f) {
            m_mUnk60.Unk7F2933F8(vDir, TVector4::VEC_POSX);
        }
        else {
            m_mUnk60.Unk7F2933F8(vDir, TVector4::VEC_NEGY);
        }

        m_mUnk60.GetTranslation() = m_vUnk10;
    }

    m_fUnkA0 = 0.0f;
    {
        TFLOAT fMin = 0.05f;
        TFLOAT fMax = 0.1f;
        m_fUnk58 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
    }
    m_fUnk50 = 0.0f;
    {
        TFLOAT fTwoPi = 6.283185307f;
        m_fUnk54 = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
    }

    pCC->Unk7F1E1740();
}

void AProjectileDoomsdayLaser::Unk03(TFLOAT a_fDeltaTime)
{
    TINT iUnk;
    TINT iType;

    if (m_pUnkA4->m_iUnk2B4 != 0) {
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
            TFLOAT fTwoPi = 6.283185307f;
            m_pUnk40->m_fUnk30 = fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloat();
        }
    }

    m_fUnkAC += a_fDeltaTime;

    if (m_iUnkA8 == 1) {
        AProjectile::Unk03(a_fDeltaTime);

        if (m_pUnk40) {
            m_pUnk40->Unk7F05BEC0(m_vUnk10);
        }

        if (m_pUnk44) {
            TRef<AModelInstance> oRef(m_pUnk44->GetModelInstance());
            oRef->Unk7F05BEC0(m_vUnk10);
        }

        m_oUnkCC.Unk7F1E18F0();

        {
            TFLOAT fStep = 6.283185307f * 0.1f;
            TINT iCount = (TINT)(((6.283185307f * (m_fUnkAC * 4.0f)) - m_fUnk50) / fStep);
            TFLOAT fDistStep = (TVector4::Distance(m_mUnk60.GetTranslation(), m_vUnk10) - m_fUnkA0) / (TFLOAT)iCount;
            if (iCount > 0) {
                TFLOAT fScale = 0.25f;
                TINT i;
                for (i = iCount; i != 0; i--) {
                    AParticle *pParticle = (AParticle *)m_pUnk4C->Unk7F233D80();
                    TFLOAT fSin;
                    TFLOAT fCos;
                    TMath::Unk7F28FE58(m_fUnk50 + m_fUnk54, fSin, fCos);
                    if (pParticle) {
                        TVector4 vRight;
                        vRight.Multiply(m_mUnk60.AsBasisVector4(BASISVECTOR_RIGHT), fSin * fScale);
                        TVector4 vTmp = m_mUnk60.GetTranslation() + vRight;
                        TVector4 vUp;
                        vUp.Multiply(m_mUnk60.AsBasisVector4(BASISVECTOR_UP), fCos * fScale);
                        TVector4 vPos = vTmp + vUp;
                        TVector4 vFwd;
                        vFwd.Multiply(m_mUnk60.AsBasisVector4(BASISVECTOR_FORWARD), m_fUnkA0);
                        vPos = vPos + vFwd;
                        pParticle->m_vUnk10 = vPos;
                    }
                    m_fUnkA0 += fDistStep;
                    m_fUnk50 += fStep;
                }
            }
        }

        {
            TVector4 vDir = m_vUnk20;
            TFLOAT fMag = vDir.NormaliseMag() * a_fDeltaTime;
            TVector4 vLookahead;
            vLookahead.Multiply(vDir, 1.0f);
            vLookahead = m_vUnk10 + vLookahead;
            m_vUnkB0 = vLookahead;

            if (!(m_fUnkAC < 1.0f)) {
                m_iUnkA8 = 2;
                m_fUnkAC = 0.0f;
                return;
            }

            TINT iCollide = (m_iUnkC0 == 0) ? iType : -1;
            ANTWorldEntity *pHit = static_cast<ANTWorldEntity *>(Unk7F17ECD4(iCollide));
            if (pHit) {
                if ((TUINT)(pHit->m_iUnk3C - 1) <= 1U) {
                    TVector4 vStep;
                    vStep.Multiply(vDir, fMag);
                    TVector4 vHitPos = m_vUnk10 + vStep;
                    ANTWorldEntity &rTarget = static_cast<ANTWorldEntity &>(*pHit->m_pUnk34);
                    rTarget.Unk7F084650(static_cast<TObject *>(this), iUnk, &vHitPos);
                }
                Unk06();
                return;
            }
        }
    }
    else {
        AProjectile::Unk03(a_fDeltaTime);
        TFLOAT fScale = 1.0f - 2.0f * m_fUnkAC;

        if (fScale < 0.0f || !(fScale > 0.0f)) {
            Unk06();
            return;
        }

        if (m_pUnk40) {
            m_pUnk40->Unk7F05BEC0(m_vUnk10);
            m_pUnk40->Unk7F05C5A0(fScale);
            m_pUnk40->m_vUnk20.x = fScale;
            m_pUnk40->m_vUnk20.y = fScale;
            m_pUnk40->m_vUnk20.z = fScale;
            m_pUnk40->m_vUnk20.w = 1.0f;
        }

        if (m_pUnk44) {
            {
                TRef<AModelInstance> oRef(m_pUnk44->GetModelInstance());
                oRef->Unk7F05BEC0(m_vUnk10);
            }
            {
                TRef<AModelInstance> oRef(m_pUnk44->GetModelInstance());
                oRef->Unk7F05C5A0(fScale);
            }
            {
                TRef<AModelInstance> oRef(m_pUnk44->GetModelInstance());
                oRef->m_vUnk20.x = fScale;
                oRef->m_vUnk20.y = fScale;
                oRef->m_vUnk20.z = fScale;
                oRef->m_vUnk20.w = 1.0f;
            }
        }
    }
}

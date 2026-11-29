// Unit 0x7F17A2F4-0x7F17AE9C (was game/Unk7F17A2F4.cpp): AProjectileCleft
// (include/game/AProjectileCleft.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCleft.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/ARandom.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F1FBFBC.h"
#include "toshi/TRandom.h"

extern TPString8 lbl_80196ED4;
extern TINT lbl_80198068;

TDEFINE_CLASS(AProjectileCleft, AProjectile, 0x10000, 16);


AProjectileCleft::AProjectileCleft()
    : AProjectile(0x16)
    , m_pUnk40(TNULL)
    , m_pUnk64(TNULL)
{
}

AProjectileCleft::~AProjectileCleft()
{
    if (m_pUnk64 != TNULL) {
        m_pUnk64->m_pUnkC->m_iUnk88 = 1;
        m_pUnk64 = TNULL;
    }
}

void AProjectileCleft::Unk03(TFLOAT a_fDeltaTime)
{
    m_fUnk44 -= a_fDeltaTime;
    if (m_fUnk44 <= 0.0f) {
        Unk06();
        return;
    }

    TVector4 vStart = m_vUnk10;
    AProjectile::Unk03(a_fDeltaTime);
    TVector4 vDelta = m_vUnk20 - m_vUnk10;
    TFLOAT fMag = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fMag);
    TVector4 vHit;
    TVector4 vScaled;

    TUnk7F063540Hit *pHit = TUnk801958E8::ms_pSingleton->Unk7F063D0C(
        vStart, vDelta, fMag, m_pUnk40->m_pUnk20, TNULL, 0x20, 0xC1, lbl_80198068);
    if (pHit != TNULL) {
        if (pHit->m_uiUnk3C - 1 <= 1U) {
            vScaled.Multiply(vDelta, fMag);
            vHit = vScaled + vStart;
            Unk7F069704(pHit)->Unk7F084650(
                m_pUnk40 != TNULL ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x15, &vHit);
        }
    } else {
        TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
        TFLOAT fEnemyDistance = pInner->m_fUnkD8;
        TBOOL bHit = TUnk801958E8::ms_pSingleton->Unk7F063950(
            fEnemyDistance, m_pUnk40->m_pUnk20, &vStart, &vHit, &vScaled,
            TUnk8019599C::ms_pSingleton, pInner);
        if (bHit != 0 && 0.3f <= vScaled.Unk7F299154(TVector4::VEC_NEGY)) {
            if (m_pUnk64 != TNULL) {
                m_pUnk64->m_pUnkC->m_pUnk0->m_vUnk20 = vHit;
                m_fUnk68 = m_pUnk64->m_pUnkC->m_pUnk4->m_vUnk10.w * a_fDeltaTime + m_fUnk68;
                TINT iCount = (TINT)m_fUnk68;
                if (iCount > 0) {
                    for (TINT i = iCount; i > 0; i--) {
                        AParticle *pParticle = m_pUnk64->Unk7F233D80();
                        if (pParticle != TNULL) {
                            pParticle->m_pUnk6C = &m_aMatrices[m_iUnk570];
                            m_iUnk570++;
                            if (m_iUnk570 > 0x13)
                                m_iUnk570 = 0;
                        }
                    }
                    m_fUnk68 -= (TFLOAT)iCount;
                }
                m_pUnk64->Unk7F233FCC();
            }

            TVector4 vDirection = m_vUnk20;
            vDirection.Normalise();
            vDirection.x = -vDirection.x;
            vDirection.y = -vDirection.y;
            vDirection.z = -vDirection.z;
            vDirection.Multiply(0.2f);

            if (m_iUnk60 == 1) {
                TVector4 vTarget = vHit + vDirection;
                TVector4 vOffset = vTarget - m_vUnk50;
                TFLOAT fDistance = vOffset.NormaliseMag();
                if (fDistance > 0.64f) {
                    do {
                        TVector4 vStep = vOffset * 0.8f;
                        fDistance -= 0.64f;
                        vOffset = vStep;
                        vStep = vOffset * 0.8f;
                        vOffset = vStep;
                        m_vUnk50.Add(vOffset);
                        TUnk7F1FBFBC::ms_pSingleton->Unk7F1FBD28(m_vUnk50, vScaled, vDelta);
                    } while (fDistance > 0.64f);
                }
            } else {
                TVector4 vTarget = vHit + vDirection;
                m_vUnk50 = vTarget;
                TUnk7F1FBFBC::ms_pSingleton->Unk7F1FBD28(m_vUnk50, vScaled, vDelta);
                m_iUnk60 = 1;
            }

            vStart.x = -vStart.x;
            vStart.y = -vStart.y;
            vStart.z = -vStart.z;
            TUnk7F1FBFBC::ms_pSingleton->Unk7F1FBC74(vStart, vScaled, vDelta);
            return;
        }
    }

    m_fUnk48 -= a_fDeltaTime;
    if (m_fUnk48 > 0.0f)
        return;

    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
    TFLOAT fMax = pInner->m_fUnkE4;
    TFLOAT fMin = pInner->m_fUnkE0;
    TUINT32 uiRandom = pRandom->RandRaw();
    m_fUnk48 = (fMax - fMin) * ((TFLOAT)(TINT)(uiRandom >> 1) * 4.6566129E-10f) + fMin;
    Unk06();
}

void AProjectileCleft::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
    m_iUnk60 = 0;
    m_vUnk50 = a_rUnk10;
    m_fUnk48 = 0.0f;

    TUnk7F22CE90 *pEffect = (TUnk7F22CE90 *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196ED4, a_rUnk10, TVector4::VEC_NEGY, TTRUE);
    if (pEffect != TNULL) {
        m_pUnk64 = ((TUnk7F22CE88Obj *)pEffect)->Unk7F22CE88Ex(lbl_80196ED4);
        m_fUnk68 = 0.0f;
        m_iUnk570 = 0;
        for (TINT i = 0; i <= 0x13; i++)
            m_aMatrices[i] = TMatrix44::IDENTITY;
    }
}

void AProjectileCleft::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    AProjectile::Unk06();
    m_pUnk40 = TNULL;
    if (m_pUnk64 != TNULL) {
        m_pUnk64->m_pUnkC->m_iUnk88 = 1;
        m_pUnk64 = TNULL;
    }
}

void AProjectileCleft::Unk07()
{
    Unk06();
}

void AProjectileCleft::Unk7F17AD10(TFLOAT a_fUnk44, void *a_pUnk40)
{
    m_pUnk40 = (ANTWorldEntity *)a_pUnk40;
    m_fUnk44 = a_fUnk44;
}

TFLOAT AProjectileCleft::UnkStripped() { return -1.0f; }

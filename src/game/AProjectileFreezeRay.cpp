// Unit 0x7F1820F8-0x7F183040 (was game/Unk7F1820F8.cpp): AProjectileFreezeRay
// (include/game/AProjectileFreezeRay.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's constants and vtables.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileFreezeRay.h"
#include "game/AParticle.h"
#include "game/AWeaponGhostFist.h"

// Untouched units' functions and globals used by the projectile and by its
// collision-query callback; all of them keep their addresses' names.
extern TINT lbl_80198068;
extern TPString8 lbl_80196E2C;
extern TPString8 lbl_80196FF8;
extern const TFLOAT lbl_8019847C;

TDEFINE_CLASS(AProjectileFreezeRay, AProjectile, 0x10000, 16);

AProjectileFreezeRay::AProjectileFreezeRay()
    : AProjectile(0x10), m_pUnk40(TNULL), m_pUnk68(0), m_iUnk6C(0)
{
    m_iUnk470 = 0;
    m_iUnk478 = 0;
}

AProjectileFreezeRay::~AProjectileFreezeRay() {}

void AProjectileFreezeRay::Unk03(TFLOAT a_fDeltaTime)
{
    m_fUnk60 -= a_fDeltaTime;
    TBOOL bRelease = TFALSE;
    if (!(m_fUnk60 > 0.0f)) {
        bRelease = TTRUE;
    } else {
        TVector4 vOldPosition(m_vUnk10);
        AProjectile::Unk03(a_fDeltaTime);
        TVector4 vDelta(m_vUnk10 - vOldPosition);
        TFLOAT fDistance = vDelta.Magnitude();
        TVector4 vDirection(vDelta);
        vDirection.Multiply(vDelta, 1.0f / fDistance);

        TVector4 vNormal;
        TUnk7F182EBC oQuery;
        oQuery.m_pOwner = this;
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063D0C(vOldPosition, vDirection, fDistance,
                                 m_pUnk40->m_pUnk20, &oQuery, 0x20, 0xC1, lbl_80198068);
        if (pHit == TNULL) {
            if (m_iUnk474)
                bRelease = TTRUE;
        } else {
            TUnk7F068444 *pTrace = pHit;
            if ((TUINT)(pTrace->m_iUnk3C - 1) <= 1U) {
                TObject &rObject = *pTrace->m_pUnk34;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                if (rEntity.Unk7F08470C())
                    TUnk80195DA0::ms_pSingleton->Unk7F1FD598(&rEntity);
            }
            bRelease = TTRUE;
        }
        if (bRelease == TFALSE) {
            m_fUnk64 -= a_fDeltaTime;
            if (!(m_fUnk64 > 0.0f)) {
                TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
                TUnk8019599CInner *pCfg = TUnk8019599C::ms_pSingleton->m_pUnk34;
                m_fUnk64 = pCfg->m_fUnkA0 + (pCfg->m_fUnkA4 - pCfg->m_fUnkA0) * pRandom->GetFloat();

                TVector4 vSpread(m_vUnk50);
                vSpread.Multiply(m_vUnk50, -pCfg->m_fUnkA8 + (pCfg->m_fUnkA8 + pCfg->m_fUnkA8) * pRandom->GetFloat());

                TVector4 vTarget(vOldPosition + vSpread);
                if (Unk7F182A04(vTarget, vDirection, vNormal) == 1) {
                    TUnk7F1FBFBC::ms_pSingleton->Unk7F1FBC1C(vDirection, vNormal);
                    if (m_iUnk6C && m_pUnk68) {
                        AParticle *pParticle = m_pUnk68->Unk7F233D80();
                        if (pParticle != TNULL) {
                            vDelta.x += -0.02f;
                            pParticle->m_vUnk10 = vDelta;
                            TMatrix44 *pMatrix = &m_aoUnk70[m_iUnk470];
                            pMatrix->Unk7F2933F8(vNormal, TVector4::VEC_POSX);
                            pMatrix->Unk7F293358(lbl_801984D0 * pRandom->GetFloat());
                            pParticle->m_pUnk6C = pMatrix;
                            ++m_iUnk470;
                        }
                    }
                } else {
                    Unk06();
                }
                m_iUnk6C ^= 1;
            }
        }
    }
    if (bRelease != TFALSE) {
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196E2C, m_vUnk20, TVector4::VEC_NEGY, TTRUE);
        Unk06();
        m_iUnk474 = 0;
    }
}

void AProjectileFreezeRay::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    TUnk8019599CInner *pCfg = TUnk8019599C::ms_pSingleton->m_pUnk34;
    TFLOAT fMin = pCfg->m_fUnkA0;
    TFLOAT fMax = pCfg->m_fUnkA4;
    m_fUnk64 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();

    TVector4 vDirection(a_rUnk20);
    vDirection.Normalise();
    m_vUnk50.CrossProduct(vDirection, TVector4::VEC_NEGY);

    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FF8, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (pEffect != TNULL) {
        m_pUnk68 = ((AParticleSystemGeneric *)pEffect)->GetEmitter(lbl_80196FF8);
    }
    m_iUnk6C = 0;
    m_iUnk470 = 0;
}

void AProjectileFreezeRay::Unk7F182934(TUnk7F1820F8Obj *a_pUnk40, TBOOL a_bUnk474)
{
    m_pUnk40 = a_pUnk40;
    m_iUnk474 = a_bUnk474;
    if (a_bUnk474) {
        m_fUnk60 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk98;
    } else {
        m_fUnk60 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk94;
    }
}

void AProjectileFreezeRay::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    AProjectile::Unk06();
    m_pUnk40 = TNULL;
    AParticleEmitter *pEffect = m_pUnk68;
    if (pEffect != TNULL) {
        pEffect->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
        m_pUnk68 = TNULL;
    }
}

void AProjectileFreezeRay::Unk07()
{
    Unk06();
}

TBOOL AProjectileFreezeRay::Unk7F182A04(const TVector4 &a_rUnk10, TVector4 &a_rOut, TVector4 &a_rNormal)
{
    {
        TFLOAT fDistance = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk9C;
        TUnk7F063540Hits oHits;
        oHits.m_iCount = TNULL;
        TUnk7F0649Hit *p = oHits.m_aHits;
        for (TINT i = 256; i != 0; --i, ++p) {
            p->m_iUnk0 = 0;
            p->m_iUnk4 = -1;
            p->m_iUnk8 = -1;
            p->m_fUnkC = -1.0f;
            p->m_iUnk10 = 0;
        }
        TUnk7F182EBC oQuery;
        oQuery.m_pOwner = this;
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
                                 a_rUnk10, TVector4::VEC_POSY, fDistance, &oHits,
                                 m_pUnk40->m_pUnk20, &oQuery, 0xA, -0xB1, 0x27);
        if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1U && !(fDistance < 0.0f) &&
            Unk7F069704(pHit)->TestUnkB8(0x80)) {
            a_rOut = a_rUnk10 + TVector4::VEC_POSY * fDistance;
            a_rNormal = TVector4::VEC_NEGY;
            return 1;
        }
    }
    {
        TFLOAT fDistance = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk9C;
        TUnk7F063540Hits oHits;
        oHits.m_iCount = TNULL;
        TUnk7F0649Hit *p = oHits.m_aHits;
        for (TINT i = 256; i != 0; --i, ++p) {
            p->m_iUnk0 = 0;
            p->m_iUnk4 = -1;
            p->m_iUnk8 = -1;
            p->m_fUnkC = -1.0f;
            p->m_iUnk10 = 0;
        }
        TUnk7F182EBC oQuery;
        oQuery.m_pOwner = this;
        if (TUnk801958E8::ms_pSingleton->Unk7F063540(a_rUnk10, TVector4::VEC_POSY, fDistance,
                        &oHits, m_pUnk40->m_pUnk20, &oQuery, 1, -0xB1, 0x27) != 0) {
            TUnk7F063540Hits *pHits = &oHits;
            TUnk7F063540HitsIterator oCur = pHits->Begin();
            if (oCur != pHits->End()) {
                a_rOut = a_rUnk10 + TVector4::VEC_POSY * fDistance;
                a_rNormal = Unk7F067D3C(&oCur.m_pHits->m_aHits[oCur.m_iIndex]);
                if (!(lbl_8019847C > a_rNormal.Unk7F299154(TVector4::VEC_NEGY)))
                    return 1;
            }
        }
    }
    return 0;
}

inline TBOOL TUnk7F182EBC::Unk5(TUnk7F068444 *a_pHit)
{
    if ((TUINT)(a_pHit->m_iUnk3C - 1) <= 1U) {
        TObject &rObject = *a_pHit->m_pUnk34;
        TClass *pClass = &APropTrigger::ms_oClass;
        ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
        if (rObject.GetClass()->IsA(pClass)) {
            // A fresh read of the hit object after the class test; the
            // casts go through named references, so there is no null test.
            TObject &rTriggerObject = *a_pHit->m_pUnk34;
            ANTWorldEntity &rTrigger = static_cast<ANTWorldEntity &>(rTriggerObject);
            rTrigger.Unk7F0836B8(*static_cast<TObject *>(m_pOwner), TNULL, TNULL, TNULL);
        } else if (rEntity.Unk7F08470C()) {
            TUnk80195DA0::ms_pSingleton->Unk7F1FD598(&rEntity);
            m_pOwner->m_iUnk478 = 1;
        }
    }
    return TFALSE;
}

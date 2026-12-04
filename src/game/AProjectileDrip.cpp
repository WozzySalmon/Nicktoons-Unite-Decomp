// Unit 0x7F17F2C4-0x7F17F9E4 (was game/Unk7F17F2C4.cpp): AProjectileDrip
// (include/game/AProjectileDrip.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/ASoundManager.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"
#include "game/TUnk80195D60.h"
#include "game/AProjectileDrip.h"

TDEFINE_CLASS(AProjectileDrip, AProjectile, 0x10000, 16);

AProjectileDrip::AProjectileDrip()
    : AProjectile(3)
{
    m_iUnk40 = 0;
    m_pUnk44 = TNULL;
}

AProjectileDrip::~AProjectileDrip() {}

void AProjectileDrip::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_pUnk44 == TNULL) {
        Unk06();
        return;
    }

    m_vUnk20.y = m_fUnk48 * a_fDeltaTime + m_vUnk20.y;
    {
        TVector4 vStep = m_vUnk20 * -m_fUnk4C * a_fDeltaTime;
        m_vUnk20.Add(vStep);
    }

    TVector4 vStart = m_vUnk10;
    TVector4 vDirection = m_vUnk20;
    AProjectile::Unk03(a_fDeltaTime);

    m_pUnk44->m_vUnk10 = m_vUnk10;
    vDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);

    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    TUnk7F0649Hit *pHit = oHits.m_aHits;
    for (TINT i = 0; i < 0x100; i++) {
        pHit->m_iUnk0 = 0;
        pHit->m_iUnk4 = -1;
        pHit->m_iUnk8 = -1;
        pHit->m_fUnkC = -1.0f;
        pHit->m_iUnk10 = 0;
        pHit++;
    }

    if (TUnk801958E8::ms_pSingleton->Unk7F063540(vStart, vDirection, fDistance, &oHits, (void *)m_iUnk40, TNULL, 0, -0xB1, 0x27)) {
        ASoundManager::ms_pSingleton->Unk7F03CE84(100, m_vUnk10.AsVector3(), -1.0f);

        TUnk7F063540HitsIterator oIt(0, (TUnk7F063540Hits *)TNULL);
        oIt = oHits.Begin();
        while (oIt != oHits.End()) {
            TUnk7F0649Hit &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
            if (rHit.m_iUnk10 == 0) {
                TVector4 vNormal = Unk7F067D3C(&rHit);
                if (TMath::Abs(vNormal.Unk7F299154(TVector4::VEC_NEGY)) >= 0.75f) {
                    TVector4 vPosition = vStart + vDirection * fDistance;
                    TUnk80195D60::ms_pSingleton->Unk7F1E1590(vPosition, vNormal, m_iUnk50, m_pUnk44->m_fUnk5C * 2.0f);
                    break;
                }
            }
            ++oIt;
        }
        Unk06();
    }
}

void AProjectileDrip::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();
}

void AProjectileDrip::Unk7F17F828(TINT a_iUnk, AParticle *a_pUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2)
{
    m_iUnk40 = a_iUnk;
    m_fUnk48 = a_fUnk1;
    m_fUnk4C = a_fUnk2;
    m_iUnk50 = a_iUnk2;
    m_pUnk44 = a_pUnk;
    a_pUnk->m_vUnk10 = m_vUnk10;
}

void AProjectileDrip::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    if (m_pUnk44) {
        m_pUnk44->Reset();
        m_pUnk44 = TNULL;
        m_iUnk40 = 0;
    }
    AProjectile::Unk06();
}

void AProjectileDrip::Unk07()
{
    Unk06();
}

TFLOAT AProjectileDrip::StrippedNegOne() { return -1.0f; }


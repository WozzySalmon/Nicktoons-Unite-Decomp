// Unit 0x7F17F2C4-0x7F17F9E4 (was game/Unk7F17F2C4.cpp): AProjectileDrip
// (include/game/AProjectileDrip.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/ASoundManager.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"
#include "game/AWaterSplashManager.h"
#include "game/AProjectileDrip.h"

TDEFINE_CLASS(AProjectileDrip, AProjectile, 0x10000, 16);

AProjectileDrip::AProjectileDrip()
    : AProjectile(3)
{
    m_iUnk40 = 0;
    m_pParticle = TNULL;
}

AProjectileDrip::~AProjectileDrip() {}

void AProjectileDrip::Update(TFLOAT a_fDeltaTime)
{
    if (m_pParticle == TNULL) {
        Finish();
        return;
    }

    m_vVelocity.y = m_fUnk48 * a_fDeltaTime + m_vVelocity.y;
    {
        TVector4 vStep = m_vVelocity * -m_fUnk4C * a_fDeltaTime;
        m_vVelocity.Add(vStep);
    }

    TVector4 vStart = m_vPosition;
    TVector4 vDirection = m_vVelocity;
    AProjectile::Update(a_fDeltaTime);

    m_pParticle->m_vPosition = m_vPosition;
    vDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);

    ACollisionHitList oHits;

    if (ACollisionManager2::ms_pSingleton->CollideRay(vStart, vDirection, fDistance, &oHits, (void *)m_iUnk40, TNULL, 0, -0xB1, 0x27)) {
        ASoundManager::ms_pSingleton->PlayCue3D(100, m_vPosition.AsVector3(), -1.0f);

        ACollisionHitListIterator oIt(0, (ACollisionHitList *)TNULL);
        oIt = oHits.Begin();
        while (oIt != oHits.End()) {
            ACollisionHitRecord &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
            if (rHit.m_iUnk10 == 0) {
                TVector4 vNormal = GetHitNormal(&rHit);
                if (TMath::Abs(vNormal.DotProduct3(TVector4::VEC_NEGY)) >= 0.75f) {
                    TVector4 vPosition = vStart + vDirection * fDistance;
                    AWaterSplashManager::ms_pSingleton->StartSplash(vPosition, vNormal, m_iUnk50, m_pParticle->m_fSize * 2.0f);
                    break;
                }
            }
            ++oIt;
        }
        Finish();
    }
}

void AProjectileDrip::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();
}

void AProjectileDrip::SetUp(TINT a_iUnk, AParticle *a_pUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2)
{
    m_iUnk40 = a_iUnk;
    m_fUnk48 = a_fUnk1;
    m_fUnk4C = a_fUnk2;
    m_iUnk50 = a_iUnk2;
    m_pParticle = a_pUnk;
    a_pUnk->m_vPosition = m_vPosition;
}

void AProjectileDrip::Finish()
{
    if (m_iActive == 0)
        return;

    if (m_pParticle) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
        m_iUnk40 = 0;
    }
    AProjectile::Finish();
}

void AProjectileDrip::OnLifeTimeEnd()
{
    Finish();
}

TFLOAT AProjectileDrip::StrippedNegOne() { return -1.0f; }


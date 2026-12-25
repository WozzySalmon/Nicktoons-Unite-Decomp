// Unit 0x7F17F2C4-0x7F17F9E4 (was game/AProjectileDrip.cpp): AProjectileDrip
// (include/game/AProjectileDrip.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/ASoundManager.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AWaterSplashManager.h"
#include "game/AProjectileDrip.h"

TDEFINE_CLASS(AProjectileDrip, AProjectile, 0x10000, 16);

AProjectileDrip::AProjectileDrip()
    : AProjectile(3)
{
    m_pIgnoredObject = TNULL;
    m_pParticle = TNULL;
}

AProjectileDrip::~AProjectileDrip() {}

void AProjectileDrip::Update(TFLOAT a_fDeltaTime)
{
    if (m_pParticle == TNULL) {
        Finish();
        return;
    }

    m_vVelocity.y = m_fGravity * a_fDeltaTime + m_vVelocity.y;
    {
        TVector4 vStep = m_vVelocity * -m_fDrag * a_fDeltaTime;
        m_vVelocity.Add(vStep);
    }

    TVector4 vStart = m_vPosition;
    TVector4 vDirection = m_vVelocity;
    AProjectile::Update(a_fDeltaTime);

    m_pParticle->m_vPosition = m_vPosition;
    vDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition);

    ACollisionHitList oHits;

    if (ACollisionManager2::ms_pSingleton->CollideRay(vStart, vDirection, fDistance, &oHits, m_pIgnoredObject, TNULL, 0, -0xB1, 0x27)) {
        ASoundManager::ms_pSingleton->PlayCue3D(100, m_vPosition.AsVector3(), -1.0f);

        ACollisionHitListIterator oIt(0, (ACollisionHitList *)TNULL);
        oIt = oHits.Begin();
        while (oIt != oHits.End()) {
            ACollisionHitRecord &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
            if (rHit.m_iEntity == 0) {
                TVector4 vNormal = GetHitNormal(&rHit);
                if (TMath::Abs(vNormal.DotProduct3(TVector4::VEC_NEGY)) >= 0.75f) {
                    TVector4 vPosition = vStart + vDirection * fDistance;
                    AWaterSplashManager::ms_pSingleton->StartSplash(vPosition, vNormal, m_iSplashType, m_pParticle->m_fSize * 2.0f);
                    break;
                }
            }
            ++oIt;
        }
        Finish();
    }
}

void AProjectileDrip::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();
}

void AProjectileDrip::SetUp(ACollisionObject *a_pIgnoredObject, AParticle *a_pParticle, TFLOAT a_fGravity, TFLOAT a_fDrag, TINT a_iSplashType)
{
    m_pIgnoredObject = a_pIgnoredObject;
    m_fGravity = a_fGravity;
    m_fDrag = a_fDrag;
    m_iSplashType = a_iSplashType;
    m_pParticle = a_pParticle;
    a_pParticle->m_vPosition = m_vPosition;
}

void AProjectileDrip::Finish()
{
    if (m_iActive == 0)
        return;

    if (m_pParticle) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
        m_pIgnoredObject = TNULL;
    }
    AProjectile::Finish();
}

void AProjectileDrip::OnLifeTimeEnd()
{
    Finish();
}

TFLOAT AProjectileDrip::StrippedNegOne() { return -1.0f; }

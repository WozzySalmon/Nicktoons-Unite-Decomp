// Unit 0x7F180A14-0x7F18146C: AProjectileFlareFalling
// (include/game/AProjectileFlareFalling.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TColor.h"
#include "game/AProjectileFlareFalling.h"
#include "game/ACollisionManager2.h"
#include "game/AEnemy.h"
#include "game/ARandom.h"
#include "game/APropIgnitableBreakable.h"
#include "game/APropInteractable.h"
#include "game/AEntityHash.h"

// A pooled name (a TPString8Initialiser table fills it in).
extern TPString8 g_strFlare;


TDEFINE_CLASS(AProjectileFlareFalling, AProjectile, 0x10000, 16);

AProjectileFlareFalling::AProjectileFlareFalling()
    : AProjectile(0xC), m_iFalling(0), m_pFlame(TNULL), m_pFlameEffect(TNULL),
      m_oUnk4C(), m_oShadow(this, 0xFFD3FCFF, 3.0f), m_iToggle(0)
{
}

AProjectileFlareFalling::~AProjectileFlareFalling() {}

void AProjectileFlareFalling::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    m_fTimeLeft = 4.0f;
    m_pFlameEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strFlare, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pFlameEffect) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pFlameEffect)->GetEmitter(g_strFlare);
        m_pFlame = (AParticle *)pObj->EmitOne();
        if (m_pFlame) {
            m_pFlame->m_vPosition = a_rcPosition;
            m_pFlame->m_fSize = 1.5625f;
        }
    }
    m_oShadow.Start();
}

void AProjectileFlareFalling::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft <= 0.0f) {
        Finish();
        return;
    }

    if (m_pFlame) {
        m_pFlame->m_uiColour = MakeColourFromFloats(1.0f, 1.0f, 1.0f, GetShadowScale());
    }

    if (m_iToggle != 0 && m_pFlame) {
        TFLOAT fScale = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.75f, 1.25f) * 0.25f;
        m_pFlame->m_fSize = fScale * m_fTimeLeft / 0.64f;
    }

    m_iToggle ^= 1;
    m_vVelocity.y += a_fDeltaTime * 4.0f;
    m_vVelocity.Add(m_vVelocity * -4.0f * a_fDeltaTime);

    TVector4 vOld(m_vPosition);
    AProjectile::Update(a_fDeltaTime);

    TVector4 vDelta = m_vPosition - vOld;
    TFLOAT fMagnitude = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fMagnitude);

    if (ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vOld, vDelta, fMagnitude, TNULL, TNULL, 8, 0x41, 0x27) != TNULL) {
        m_vVelocity = TVector4::VEC_ZERO;
        m_vPosition = vOld;
        Finish();
        return;
    }

    if (m_pFlame) {
        m_pFlame->m_vPosition = m_vPosition;
    }
    m_oShadow.UpdateBelowOwner();
    IgniteNearby(5.0f);
}

void AProjectileFlareFalling::IgniteNearby(TFLOAT a_fRadius)
{
    TVector4 oBox(m_vPosition);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&oBox, a_fRadius, &uiCount, TNULL, 0, 500, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&APropIgnitableBreakable::ms_oClass) ||
            apFound[i].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
            apFound[i].m_pEntity->HandleMessage(static_cast<TObject *>(this), 7, &oBox);
        } else if (apFound[i].m_pEntity->IsA(&AEnemy::ms_oClass)) {
            // The search result points at the ANTCharEntity part of the enemy,
            // whose AEnemy owner sits 0x10 before it.
            ANTWorldEntity &rEntity = *apFound[i].m_pEntity;
            AEnemy &rEnemy = static_cast<AEnemy &>(rEntity);
            // A stunned or otherwise busy enemy is only lit when slot 85
            // returns something.
            if ((rEnemy.IsKnockedDown() == 0 && rEnemy.IsResized() == 0 &&
                 rEnemy.IsResizing() == 0) ||
                rEnemy.GetPhasedOut() != 0) {
                rEnemy.HandleMessage(static_cast<TObject *>(this), 7, &oBox);
            }
        }
    }
}

void AProjectileFlareFalling::Finish()
{
    AProjectile::Finish();

    if (m_pFlame) {
        m_pFlame->Reset();
        m_pFlame = TNULL;
    }
    if (m_pFlameEffect) {
        m_pFlameEffect->Kill();
        m_pFlameEffect = TNULL;
    }
    m_oShadow.Stop();
    m_iFalling = 0;
}

void AProjectileFlareFalling::OnLifeTimeEnd()
{
    Finish();
}

TFLOAT AProjectileFlareFalling::GetShadowHeight()
{
    if (m_pFlame != TNULL)
        return m_pFlame->m_fSize;
    return 0.0f;
}

TFLOAT AProjectileFlareFalling::GetShadowScale()
{
    TFLOAT fMin = 1.0f;
    TFLOAT fValue = (m_fTimeLeft + m_fTimeLeft) * 0.25f;
    return TMath::Min(fMin, fValue);
}

TFLOAT AProjectileFlareFalling::UnkStripped()
{
    return -1.0f;
}

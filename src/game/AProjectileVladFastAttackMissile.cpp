// Unit 0x7F174AB4-0x7F175460 (was game/AProjectileVladFastAttackMissile.cpp):
// AProjectileVladFastAttackMissile.

#include <new>
// TTextureFactory's strings are in this unit's .rodata, before its floats.
#include "toshi/TTextureFactory.h"
#include "game/ACollisionManager2.h"
#include "game/AProjectileVladFastAttackMissile.h"
#include "game/ASoundManager.h"
#include "game/AShockwave.h"


extern TPString8 g_strDustRingVlad;
extern TPString8 g_strExplosionVlad;
extern TPString8 g_strFlare;
extern TPString8 g_strShockwaveVlad;
extern TPString8 g_strVladFastMissileTrail;

TDEFINE_CLASS(AProjectileVladFastAttackMissile, AProjectile, 0x10000, 16);

AProjectileVladFastAttackMissile::AProjectileVladFastAttackMissile()
    : AProjectile(0x14), m_iHasHit(0), m_iOwner(0), m_pParticle(TNULL), m_pEffect(TNULL),
      m_oShadow(this, 0xFFD3FCFF, 5.0f),
      m_oPulse(ABossData::ms_pSingleton->m_pEffects->m_fFistMissilePulse, ABossData::ms_pSingleton->m_pEffects->m_fFistMissilePulsePull, 30.0f),
      m_pTrail(TNULL),
      m_oShockwave(0, 0x51, &g_strShockwaveVlad, &g_strDustRingVlad, -0x93,
                  ABossData::ms_pSingleton->m_pEffects->m_fUnk50),
      m_iHitSound(-1)
{
}

AProjectileVladFastAttackMissile::~AProjectileVladFastAttackMissile()
{
}

void AProjectileVladFastAttackMissile::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    AProjectile::FireFrom(a_rcPosition, a_rcVelocity);

    m_iHasHit = 0;
    m_fFlyTime = 1.6f;

    m_pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strFlare, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (!m_pEffect)
        return;

    m_pParticle = ((AParticleSystemGeneric *)m_pEffect)->GetEmitter(g_strFlare)->EmitOne();
    if (!m_pParticle) {
        m_pEffect->Kill();
        m_pEffect = TNULL;
        return;
    }

    const TVector4 *pZero = &TVector4::VEC_ZERO;
    m_pParticle->m_vPosition = a_rcPosition;
    m_pParticle->m_fSize = ABossData::ms_pSingleton->m_pEffects->m_fFistMissileSize + m_oPulse.m_fValue;
    if (m_pParticle->m_uiFlags & 5)
        m_pParticle->m_vAngularSpeed.z = pZero->z;
    else if (!(m_pParticle->m_uiFlags & 4))
        m_pParticle->m_vAngularSpeed = *pZero;

    m_oShadow.Start();

    m_pTrail = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
        g_strVladFastMissileTrail, m_vPosition, TVector4::VEC_POSY, TTRUE);
}

void AProjectileVladFastAttackMissile::SetUp(TINT a_iOwner, TINT a_iHitSound)
{
    m_iHitSound = a_iHitSound;
    if (!m_pParticle) {
        Finish();
        return;
    }
    m_iOwner = a_iOwner;
    m_oShockwave.SetEffectOwner(a_iOwner);
}

void AProjectileVladFastAttackMissile::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;
    if (m_iHasHit)
        UpdateExplosion(a_fDeltaTime);
    else
        UpdateFlight(a_fDeltaTime);
}

void AProjectileVladFastAttackMissile::UpdateExplosion(TFLOAT a_fDeltaTime)
{
    AMissileEffect *pHelper80 = &m_oShockwave;
    pHelper80->Update(a_fDeltaTime);

    TINT iFlag = 1;
    if (pHelper80->m_pEffectAC == TNULL)
        iFlag = 0;
    if (iFlag == 0) {
        m_iHasHit = 0;
        Finish();
    }
}

void AProjectileVladFastAttackMissile::StopEffects()
{
    if (m_pParticle) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
    }
    if (m_pEffect) {
        m_pEffect->Kill();
        m_pEffect = TNULL;
    }
    m_oShadow.Stop();
    if (m_pTrail) {
        m_pTrail->StopEmitting(0, 1);
        m_pTrail = TNULL;
    }
    m_iOwner = 0;
}

void AProjectileVladFastAttackMissile::OnLifeTimeEnd()
{
    StopEffects();
    Finish();
}

void AProjectileVladFastAttackMissile::UpdateFlight(TFLOAT a_fDeltaTime)
{
    m_fFlyTime -= a_fDeltaTime;
    if (m_fFlyTime <= 0.0f) {
        StopEffects();
        Finish();
        return;
    }

    TFLOAT fOffset = ABossData::ms_pSingleton->m_pEffects->m_fFistMissileSize * 0.1f;
    TVector4 vOld = m_vPosition;
    vOld.y -= fOffset;
    AProjectile::Update(a_fDeltaTime);

    TVector4 vCurrent = m_vPosition;
    vCurrent.y += fOffset;
    TVector4 vDelta = vCurrent - vOld;
    TFLOAT fLength = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fLength);

    if (ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vOld, vDelta, fLength, TNULL, TNULL, 0, -0xB1, 0x27)) {
        TVector4 vHit = vOld + vDelta * fLength;
        AParticleManager::ms_pSingleton->StartEffect(g_strExplosionVlad, vHit, TVector4::VEC_NEGY, TTRUE);
        m_oShockwave.StartShot(vHit, 0, 1.0f);
        if (m_iHitSound != -1)
            ASoundManager::ms_pSingleton->PlayCue3D(m_iHitSound, vHit.AsVector3(), -1.0f);
        m_iHasHit = 1;
        StopEffects();
        return;
    }

    m_pParticle->m_vPosition = m_vPosition;
    m_oPulse.Update(a_fDeltaTime);
    m_pParticle->m_fSize = ABossData::ms_pSingleton->m_pEffects->m_fFistMissileSize * 1.5f + m_oPulse.GetValue();
    m_oShadow.UpdateAt(TVector4::VEC_ZERO, -ABossData::ms_pSingleton->m_pEffects->m_fMissileHeight);

    if (m_pTrail)
        m_pTrail->m_vPosition = m_vPosition;
}

TFLOAT AProjectileVladFastAttackMissile::GetShadowHeight()
{
    return m_pParticle->m_fSize;
}

// A stand-in for a function the original linker removed: the second -1.0f
// before the vtables in this unit's .rodata is its constant.
static TFLOAT UnkStripped2() TSTRIPPED;
static TFLOAT UnkStripped2()
{
    return -1.0f;
}

// Unit 0x7F17845C-0x7F17985C (was game/AProjectileAirBlastGrenade.cpp):
// AProjectileAirBlastGrenade (include/game/AProjectileAirBlastGrenade.h).
#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's strings, floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AProjectileAirBlastGrenade.h"
#include "game/AParticleManager.h"
#include "game/AEnemy.h"
#include "game/AIceCube.h"
#include "game/APlayerEntity.h"
#include "game/APropInteractable.h"
#include "game/AShield.h"
#include "game/AModelManager.h"
#include "game/AGameplayData.h"
#include "game/AEntityHash.h"
#include "game/ACollisionManager2.h"
#include "game/AProjectileManager.h"

// Pooled names and the debug globals the collision query takes.
extern TPString8 g_strAirRing;

extern TPString8 g_strAirTrail;

extern TINT g_uiProjectileHitMask;

extern const TFLOAT g_fDebrisLifeTime;


extern const TFLOAT g_fTwoPi;


// The vortex's model matrix, returned by value (the other unit declares the
// same function with no result, but the caller here supplies r4).
void GetVortexPosition(AProjectileAirBlastVortex *a_pObject, TVector4 &a_rOut);


TDEFINE_CLASS(AProjectileAirBlastGrenade, AProjectile, 0x10000, 16);

AProjectileAirBlastGrenade::AProjectileAirBlastGrenade()
    : AProjectile(9), m_fCountdown(-1.0f), m_pThrower(TNULL), m_iStage(0),
      m_oEffect(g_strAirRing, *(TINT *)&AGameplayData::ms_pSingleton->m_pEffects->m_iDustRingCount, 0.0f)
{
    m_pVortex = TNULL;
    m_pEffect = TNULL;
    m_fBlastRadius = AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeBlastRadius;

    m_refSphere = AModelManager::ms_pSingleton->CreateInstance(TString8("jimmy_wpnsphere", 0));
    m_refSphere->SetVisible(0);
    m_refSphere->SetMatrix(TMatrix44::IDENTITY);
    m_refSphere->SetBlendModeAlpha();

    m_refGlow = AModelManager::ms_pSingleton->CreateInstance(TString8("jimmy_weaponglow", 0));
    m_refGlow->SetVisible(0);
    m_refGlow->SetBlendModeAlpha();
    m_refGlow->m_iFlags |= 0x10;
}

AProjectileAirBlastGrenade::~AProjectileAirBlastGrenade()
{
    AModelInstance *pGlow = m_refGlow.Get();
    if (pGlow) {
        m_refGlow = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pGlow);
    }
    AModelInstance *pSphere = m_refSphere.Get();
    if (pSphere) {
        m_refSphere = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pSphere);
    }
}

void AProjectileAirBlastGrenade::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    m_pEffect = AParticleManager::ms_pSingleton->StartEffect(
        g_strAirTrail, m_vPosition, TVector4::VEC_NEGY, TTRUE);
}

void AProjectileAirBlastGrenade::Start(ANTWorldEntity *a_pThrower, TINT a_iAttackType, TFLOAT a_fModelScale)
{
    m_fModelScale = a_fModelScale;
    m_iStage = 1;
    m_iAttackType = a_iAttackType;
    m_pThrower = a_pThrower;
    m_refSphere->SetOpacity(1.0f);
    m_refGlow->SetOpacity(1.0f);
    TVector4 &vSphere = m_refSphere->m_vScale;
    vSphere.x = 1.0f;
    vSphere.y = 1.0f;
    vSphere.z = 1.0f;
    vSphere.w = 1.0f;
    TVector4 &vGlow = m_refGlow->m_vScale;
    vGlow.x = 1.0f;
    vGlow.y = 1.0f;
    vGlow.z = 1.0f;
    vGlow.w = 1.0f;
    m_fBlastRadius = AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeBlastRadius;
    if (m_iAttackType == 100)
        m_fBlastRadius = 2.0f;
}

void AProjectileAirBlastGrenade::Update(TFLOAT a_fDeltaTime)
{
    if (m_iStage == 1) {
        UpdateFlight(a_fDeltaTime);
        return;
    }
    UpdateExplosion(a_fDeltaTime);
}

void AProjectileAirBlastGrenade::UpdateFlight(TFLOAT a_fDeltaTime)
{
    if (g_fDebrisLifeTime == m_fLifeTime) {
        m_refSphere->SetVisible(1);
        m_refGlow->SetVisible(1);
    }
    m_vVelocity.y += AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeAcceleration * a_fDeltaTime;
    TVector4 vPrev(m_vPosition);
    TMatrix44 oDirection;
    AProjectile::Update(a_fDeltaTime);

    TVector4 vDelta(m_vPosition);
    vDelta -= vPrev;
    TFLOAT fDistance = vDelta.Magnitude();
    vDelta.Multiply(1.0f / fDistance);

    oDirection.LookAtDirection(vDelta, TVector4::VEC_NEGY);
    oDirection.SetTranslation(m_vPosition);
    m_fModelScale += AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastSpin * a_fDeltaTime;
    if (g_fTwoPi <= m_fModelScale)
        m_fModelScale -= g_fTwoPi;
    oDirection.RotateZ2(m_fModelScale);
    m_refSphere->SetMatrix(oDirection);
    m_refGlow->SetPosition(m_vPosition);

    if (m_pEffect)
        ((AParticleSystemGeneric *)m_pEffect)->m_vPosition = m_vPosition;

    TFLOAT fScale = m_refSphere->GetOpacity();
    if (fScale > 0.0f) {
        fScale -= a_fDeltaTime * (1.0f / AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeScaleTime);
        m_refSphere->SetOpacity(fScale);
        m_refGlow->SetOpacity(fScale);
    }

    TINT iFlags = m_iAttackType == 100 ? 0x42 : 0xC1;
    ACollisionHitList oHits;

    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
        vPrev, vDelta, fDistance, &oHits, m_pThrower->m_pCollision, TNULL, 0x28, iFlags, g_uiProjectileHitMask);
    if (pHit != TNULL) {
        ACollisionHitListIterator oCur = oHits.Begin();
        if (oCur != oHits.End()) {
            TVector4 vHit = vPrev + vDelta * fDistance;
            TVector4 vNormal;
            if ((TUINT)(pHit->m_iOwnerKind - 1) <= 1U) {
                ANTCharEntity *pChar = static_cast<ANTCharEntity *>(GetHitEntity(pHit));
                if ((pChar->IsHostile() && pChar->GetPhasedOut()) || !pChar->IsHostile()) {
                    pChar->HandleMessage(static_cast<TObject *>(this), m_iAttackType, &vHit);
                    vNormal = TVector4::VEC_POSY;
                }
            } else {
                while (oCur != oHits.End() && oCur->m_iModelInstance == 0)
                    ++oCur;
                if (oCur == oHits.End())
                    vNormal = TVector4::VEC_NEGY;
                else
                    vNormal = GetHitNormal(&oCur.m_pHits->m_aHits[oCur.m_iIndex]);
            }

            if (TVector4::DotProduct3(vNormal, TVector4::VEC_NEGY) >= 0.5f || m_iAttackType == 100) {
                oDirection.LookAtDirection(vNormal, TVector4::VEC_POSX);
                oDirection.RotateZ2(m_fModelScale);
                oDirection.SetTranslation(vHit);
                m_refSphere->SetMatrix(oDirection);
                m_refGlow->SetPosition(vHit);
                m_iStage = 2;
                m_fCountdown = AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeHitTime;
                TVector4 vBurst(vHit);
                vBurst.y += AGameplayData::ms_pSingleton->m_pEffects->m_fShockwaveHeight;
                oDirection.SetTranslation(vBurst);
                m_oEffect.StartDelayed(oDirection);
                m_pVortex = (AProjectileAirBlastVortex *)AProjectileManager::ms_pSingleton->Fire(10, vHit, TVector4::VEC_ZERO);
                if (m_pVortex) {
                    oDirection.RotateX2(-g_fHalfPi);
                    oDirection.SetTranslation(vHit);
                    m_pVortex->StartAt(oDirection);
                }
                if (m_pEffect) {
                    ((AParticleSystemGeneric *)m_pEffect)->StopEmitting(0, 1);
                    m_pEffect = TNULL;
                }
            } else {
                Finish();
            }
        }
    }
}

void AProjectileAirBlastGrenade::UpdateExplosion(TFLOAT a_fDeltaTime)
{
    m_fCountdown -= a_fDeltaTime;
    if (m_fCountdown <= 0.0f) {
        Finish();
        return;
    }

    TFLOAT fScale = m_refSphere->GetOpacity();
    if (fScale > 0.0f) {
        fScale -= a_fDeltaTime * (1.0f / AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeScaleTime);
        m_refSphere->SetOpacity(fScale);
        m_refGlow->SetOpacity(fScale);
    }

    TFLOAT fSize = m_fCountdown / AGameplayData::ms_pSingleton->m_pEffects->m_fGrenadeHitTime;
    fSize = (m_fBlastRadius - 1.0f) * (1.0f - fSize) + 1.0f;
    m_refSphere->m_vScale.Set(fSize, fSize, fSize, 1.0f);
    m_refGlow->m_vScale.Set(fSize, fSize, fSize, 1.0f);
    TMatrix44 oMatrix;
    m_refSphere->GetMatrix(oMatrix);
    oMatrix.RotateZ2(-AGameplayData::ms_pSingleton->m_pEffects->m_fAirBlastSpin * a_fDeltaTime);
    if (m_pVortex) {
        TVector4 vPosition;
        GetVortexPosition(m_pVortex, vPosition);
        oMatrix.SetTranslation(vPosition);
        m_refGlow->SetPosition(vPosition);
    }
    m_refSphere->SetMatrix(oMatrix);
    m_oEffect.Update(a_fDeltaTime);

    TUINT32 uiCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, m_fBlastRadius, &uiCount,
                                                                          TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (TMath::Abs(aResults[i].m_pEntity->m_vTranslation.y - m_pThrower->m_vTranslation.y) >= m_fBlastRadius * 0.5f)
            continue;
        if (m_iAttackType == 100 && aResults[i].m_pEntity->IsA(&APlayerEntity::ms_oClass)) {
            APlayerEntity *pPlayer = static_cast<APlayerEntity *>(aResults[i].m_pEntity);
            if (!pPlayer->GetPhasedOut())
                pPlayer->HandleMessage(static_cast<TObject *>(m_pThrower), m_iAttackType, &m_vPosition);
        } else if (aResults[i].m_pEntity->IsA(&AEnemy::ms_oClass)) {
            ANTWorldEntity &rEntity = *aResults[i].m_pEntity;
            AEnemy &rEnemy = static_cast<AEnemy &>(rEntity);
            if (!rEnemy.GetPhasedOut())
                rEnemy.HandleMessage(static_cast<TObject *>(m_pThrower), m_iAttackType, &m_vPosition);
        } else if (aResults[i].m_pEntity->IsA(&AShield::ms_oClass)) {
            aResults[i].m_pEntity->HandleMessage(static_cast<TObject *>(m_pThrower), m_iAttackType, &m_vPosition);
        } else if (aResults[i].m_pEntity->IsA(&APropInteractable::ms_oClass)) {
            aResults[i].m_pEntity->HandleMessage(static_cast<TObject *>(m_pThrower), m_iAttackType, &m_vPosition);
        } else if (aResults[i].m_pEntity->IsA(&AIceCube::ms_oClass)) {
            aResults[i].m_pEntity->HandleMessage(static_cast<TObject *>(m_pThrower), m_iAttackType, &m_vPosition);
        }
    }
}

void AProjectileAirBlastGrenade::Finish()
{
    AProjectile::Finish();
    m_refSphere->SetVisible(0);
    m_refGlow->SetVisible(0);
    m_pThrower = TNULL;
    m_fCountdown = -1.0f;
    m_iStage = 0;
    m_pVortex = TNULL;
    if (m_pEffect) {
        ((AParticleSystemGeneric *)m_pEffect)->StopEmitting(0, 1);
        m_pEffect = TNULL;
    }
}

void AProjectileAirBlastGrenade::OnLifeTimeEnd()
{
    m_oEffect.Cancel();
    Finish();
}

void AProjectileAirBlastGrenade::UpdateBillboards()
{
    if (m_refGlow->m_iFlags & 1)
        m_refGlow->UpdateBillboard();
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AProjectileAirBlastGrenade_StrippedConstant()
{
    return -1.0f;
}

// Unit 0x7F183040-0x7F1841C4 (was game/AProjectileFreezeRayCharged.cpp):
// AProjectileFreezeRayCharged (include/game/AProjectileFreezeRayCharged.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's strings, floats, vtable and class name.
#include "toshi/TTextureFactory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AProjectileFreezeRayCharged.h"
#include "game/AProjectileFreezeRay.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/AModelManager.h"
#include "game/AEntityHash.h"
#include "game/AGameplayData.h"
#include "game/ANTEntityManager.h"
#include "game/AEntityHash.h"
#include "game/AProjectileManager.h"
#include "game/AIceCubeManager.h"
#include "game/AFreezableCallback.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TQuaternion.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"

// Pooled names filled in by TPString8Initialiser tables, and the debug
// globals the collision query takes.
extern TPString8 g_strGloveSnowflake __asm__("g_strGloveSnowflake");
extern TPString8 g_strIceRing __asm__("g_strIceRing");
extern TPString8 g_strAirPuffFreezeHit __asm__("g_strAirPuffFreezeHit");
extern const TFLOAT g_fDebrisLifeTime __asm__("g_fDebrisLifeTime");
extern TINT g_uiProjectileHitMask __asm__("g_uiProjectileHitMask");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

TDEFINE_CLASS(AProjectileFreezeRayCharged, AProjectile, 0x10000, 16);

AProjectileFreezeRayCharged::AProjectileFreezeRayCharged()
    : AProjectile(0x11),
      m_pCharger(TNULL),
      m_oPulse(1.0f, 0.1f, 30.0f),
      m_iChargeState(0),
      m_oChargeBurst(g_strIceRing, *(const TINT *)&AGameplayData::ms_pSingleton->m_pEffects->m_iDustRingCount, 0.0f),
      m_pChargeEffect(TNULL)
{
    for (TINT i = 0; i < 2; i++) {
        m_aSnowflakes[i] = g_pModelManager->CreateInstance(TString8("fx_snowflake", 0));
        m_aSnowflakes[i]->SetMatrix(TMatrix44::IDENTITY);
        m_aSnowflakes[i]->SetVisible(0);
        m_aSnowflakes[i]->SetBlendModeAlpha();
        m_aSnowflakes[i]->m_iFlags |= 0x10;
    }

    m_aSnowflakes[0]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f,
                                           TMath::Max(AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMaxScale1,
                                                      AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMaxScale2)));

    m_pCrystals = static_cast<ACrystalCentre *>(
        ANTEntityManager::ms_pSingleton->CreateEntity(&ACrystalCentre::ms_oClass));
    m_pCrystals->LoadModelWithTime(TString8("fx_icecrystal03", 0), AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeCrystalTime);
}

AProjectileFreezeRayCharged::~AProjectileFreezeRayCharged()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aSnowflakes[i]) {
            AModelInstance *pModel = m_aSnowflakes[i].Get();
            m_aSnowflakes[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
}

void AProjectileFreezeRayCharged::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();
}

void AProjectileFreezeRayCharged::StartCharging(ANTWorldEntity *a_pCharger)
{
    m_pCharger = a_pCharger;
    m_iChargeState = 1;
}

void AProjectileFreezeRayCharged::Update(TFLOAT a_fDeltaTime)
{
    if (m_iChargeState == 1)
        UpdateFlight(a_fDeltaTime);
    else
        UpdateCrystal(a_fDeltaTime);
}

void AProjectileFreezeRayCharged::UpdateCrystal(TFLOAT a_fDeltaTime)
{
    m_pCrystals->Tick(a_fDeltaTime);
    m_oChargeBurst.Update(a_fDeltaTime);
    if (m_pCrystals->m_iActive == 0)
        Finish();
}

void AProjectileFreezeRayCharged::Finish()
{
    AProjectile::Finish();
    m_pCharger = TNULL;
    m_iChargeState = 0;
}

void AProjectileFreezeRayCharged::OnLifeTimeEnd()
{
    Finish();
    if (m_pCrystals->m_iActive != 0)
        m_pCrystals->Hide();
    if (m_oChargeBurst.GetTimeLeft() != -1.0f)
        m_oChargeBurst.Cancel();
    m_aSnowflakes[0]->SetVisible(0);
    m_aSnowflakes[1]->SetVisible(0);
    if (m_pChargeEffect) {
        m_pChargeEffect->StopEmitting(0, 1);
        m_pChargeEffect = TNULL;
    }
}

void AProjectileFreezeRayCharged::UpdateFlight(TFLOAT a_fDeltaTime)
{
    if (g_fDebrisLifeTime == m_fLifeTime) {
        m_aSnowflakes[0]->SetVisible(1);
        m_aSnowflakes[1]->SetVisible(1);
        m_pChargeEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
            g_strGloveSnowflake, m_vPosition, TVector4::VEC_POSY, TTRUE);
    }

    m_vVelocity.y += AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeChargedAcceleration * a_fDeltaTime;
    TVector4 vStart(m_vPosition);
    AProjectile::Update(a_fDeltaTime);

    if (m_pChargeEffect)
        m_pChargeEffect->m_vPosition = m_vPosition;

    m_aSnowflakes[0]->SetPosition(m_vPosition);
    m_aSnowflakes[1]->SetPosition(m_vPosition);

    TFLOAT fSpin = AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeChargedSpin * a_fDeltaTime;
    m_aSnowflakes[0]->AddTurn(fSpin);
    m_aSnowflakes[1]->AddTurn(-fSpin);
    m_oPulse.Update(a_fDeltaTime);

    TFLOAT fHalf = 0.5f;
    TFLOAT fCharge = m_oPulse.GetValue() + 1.0f;
    TFLOAT fFirst = (AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMaxScale1 - AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMinScale1) * fHalf * fCharge +
                    AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMinScale1;
    m_aSnowflakes[0]->m_vScale.Set(fFirst, fFirst, fFirst, 1.0f);
    TFLOAT fSecond = (AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMaxScale2 - AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMinScale2) * (1.0f - fCharge * fHalf) +
                     AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeMinScale2;
    m_aSnowflakes[1]->m_vScale.Set(fSecond, fSecond, fSecond, 1.0f);

    TVector4 vDirection(m_vPosition);
    vDirection -= vStart;
    TFLOAT fDistance = vDirection.Magnitude();
    vDirection.Multiply(1.0f / fDistance);

    ACollisionHitList oHits;

    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
        vStart, vDirection, fDistance, &oHits, m_pCharger->m_pCollision, TNULL, 0x28, 0xC1, g_uiProjectileHitMask);
    if (pHit != TNULL) {
        ACollisionHitListIterator oCur = oHits.Begin();
        if (oCur != oHits.End()) {
            TVector4 vHit = vStart + vDirection * fDistance;
            TVector4 vNormal;
            if ((TUINT)(pHit->m_iOwnerKind - 1) <= 1U) {
                ANTWorldEntity *pEntity = GetHitEntity(pHit);
                if (pEntity->CanBeFrozen())
                    AIceCubeManager::ms_pSingleton->FreezeEntity(pEntity);
                vNormal = TVector4::VEC_POSY;
            } else {
                while (oCur != oHits.End() && oCur->m_iModelInstance == 0)
                    ++oCur;
                if (oCur == oHits.End())
                    vNormal = TVector4::VEC_NEGY;
                else
                    vNormal = GetHitNormal(&oCur.m_pHits->m_aHits[oCur.m_iIndex]);
            }

            if (TVector4::DotProduct3(vNormal, TVector4::VEC_NEGY) >= 0.5f) {
                AFreezableCallback oCallback;
                TUINT32 uiCount = 0;
                AEntityHashResult *aResults = AEntityHash::ms_pSingleton->FindInRadius(&vHit, AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeRadius,
                        &uiCount, &oCallback, 0, 0x1F4, 0);
                for (TUINT32 i = 0; i < uiCount; ++i) {
                    ANTWorldEntity *pEntity = aResults[i].m_pEntity;
                    if (pEntity->CanBeFrozen())
                        AIceCubeManager::ms_pSingleton->FreezeEntity(pEntity);
                }
                m_pCrystals->Spawn(vHit, vNormal);

                TQuaternion oRotation;
                oRotation.MatToQuat(TMatrix44::IDENTITY);
                TINT iShards = AGameplayData::ms_pSingleton->m_pEffects->m_iFreezeShards;
                TFLOAT fTwoPi = g_fTwoPi;
                TFLOAT fStep = fTwoPi / iShards;
                // A [0, 1) range: the folded 0.0f still takes its .rodata entry here.
        oRotation.RotateAroundAxis(TVector4::VEC_POSY, fStep * ARandom::GetSingleton()->m_oRandom.GetFloatRange(0.0f, 1.0f));

                TVector4 vShardStart(vHit);
                vShardStart.y += AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeShardHeight;
                for (TINT i = 0; i < iShards; ++i) {
                    oRotation.RotateAroundAxis(TVector4::VEC_POSY, fStep);
                    TVector4 vAxis(0.0f, 0.0f, 1.0f, 1.0f);
                    TQuaternion::RotateVector(vAxis, oRotation, vAxis);
                    TVector4 vShard(vShardStart);
                    vShard += vAxis * AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeShardSpread;
                    vAxis *= AGameplayData::ms_pSingleton->m_pEffects->m_fFreezeChargedSpeed;
                    AProjectileShotView *pShard = AProjectileManager::ms_pSingleton->Fire(0x10, vShard, vAxis);
                    if (pShard)
                        ((AProjectileFreezeRay *)pShard)->SetUp(m_pCharger, 1);
                }

                TVector4 vUp(TVector4::VEC_NEGY);
                TVector4 vPosition(vHit);
                vPosition.y += AGameplayData::ms_pSingleton->m_pEffects->m_fShockwaveHeight;
                TMatrix44 oMatrix;
                oMatrix.SetTranslation(vPosition);
                if (TMath::Abs(TVector4::DotProduct3(vUp, TVector4::VEC_NEGY)) > 0.9f)
                    oMatrix.LookAtDirection(vUp, TVector4::VEC_POSZ);
                else
                    oMatrix.LookAtDirection(vUp, TVector4::VEC_NEGY);
                m_oChargeBurst.StartDelayed(oMatrix);
                ASoundManager::ms_pSingleton->PlayCue3D(0x53, vHit.AsVector3(), -1.0f);
            } else {
                AParticleManager::ms_pSingleton->StartEffect(g_strAirPuffFreezeHit, vHit, vNormal, TTRUE);
            }

            m_aSnowflakes[0]->SetVisible(0);
            m_aSnowflakes[1]->SetVisible(0);
            m_iChargeState = 2;
            if (m_pChargeEffect) {
                m_pChargeEffect->StopEmitting(0, 1);
                m_pChargeEffect = TNULL;
            }
        }
    }
}

void AProjectileFreezeRayCharged::UpdateBillboards()
{
    if (m_iChargeState == 1) {
        m_aSnowflakes[0]->UpdateBillboard();
        m_aSnowflakes[1]->UpdateBillboard();
    }
}

// A function the linker removed: its -1.0f is the unit's last float
// constant (0x8008BBEC), after the charge update's.
TFLOAT AProjectileFreezeRayChargedStripped() TSTRIPPED;
TFLOAT AProjectileFreezeRayChargedStripped() { return -1.0f; }

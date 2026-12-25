// Unit 0x7F19C7C0-0x7F19D478 (was game/AWeaponWaterSpray.cpp): AWeaponWaterSpray
// (include/game/AWeaponWaterSpray.h), Jimmy's water spray.

#include <new>
// The original's .rodata has these strings after "bad_alloc", and no code
// here uses them.
#include "toshi/TTextureFactory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ARandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponWaterSpray.h"
#include "game/AProjectileWaterSpray.h"

// The linker removed a function that used this string, but left the string.
// What the function did is unknown.
static TSTRIPPED const TCHAR *AWeaponWaterSpray_StrippedString()
{
    return "ParticleSystemType";
}

extern TPString8 g_strMouthSpray __asm__("g_strMouthSpray");
extern TPString8 g_strWaterSpray __asm__("g_strWaterSpray");
extern const TFLOAT g_fWaterGravity __asm__("g_fWaterGravity");

TINT GetWeaponSlotOf(TINT a_iValue)
{
    switch (a_iValue) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 0;
    case 5: return 1;
    case 6: return 2;
    case 7: return 3;
    case 8: return 0;
    case 9: return 1;
    case 10: return 2;
    case 11: return 3;
    case 12: return 0;
    case 13: return 1;
    case 14: return 2;
    case 15: return 3;
    default:
        return 0;
    }
}

TINT GetWeaponByName(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 0x10; i++) {
        if (TStringManager::String8CompareNoCase(g_apszWeaponNames[i], a_szName, -1) == 0)
            return i;
    }
    return 0x11;
}

TDEFINE_CLASS(AWeaponWaterSpray, TObject, 0x10000, 16);

AWeaponWaterSpray::AWeaponWaterSpray() : m_pEmitter(TNULL)
{
    m_iState = 0;
    m_iNozzle = -1;
}

void AWeaponWaterSpray::SetModel(TRef<AModelInstance> a_refModel, TINT a_iJoint)
{
    m_pModel = a_refModel;
    if (a_iJoint > -1)
        m_iNozzle = a_iJoint;
    else
        m_iNozzle = a_refModel->GetBone(TString8("nozzle"));
}

void AWeaponWaterSpray::StartFiring(TBOOL a_bUnk)
{
    m_iState = 1;
    m_iCycle = -1;
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strWaterSpray, TVector4::VEC_ZERO,
                                                         TVector4::VEC_NEGY, 1);
    if (pEffect) {
        AParticleSystemGeneric *pObject = (AParticleSystemGeneric *)pEffect;
        m_pEmitter = pObject->GetEmitter(g_strWaterSpray);
    }
}

void AWeaponWaterSpray::StopFiring()
{
    if (m_iState) {
        AParticleEmitter *pEffect = m_pEmitter;
        m_iState = 0;
        if (pEffect) {
            pEffect->m_pData->m_pSystem->StopEmitting(0, 1);
            m_pEmitter = TNULL;
        }
    }
}

void AWeaponWaterSpray::Update(TFLOAT a_fDeltaTime)
{
    if (m_iState == 0)
        return;

    TMatrix44 oMatrix;
    if (m_iState == 1) {
        m_iState = 2;
        m_fTime = 0.0f;
        m_pModel->GetBoneMatrix(m_iNozzle, oMatrix);
        TVector4 vDirection = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * 4.0f;
        FireDrop(oMatrix, vDirection, 1, TVector4::VEC_ZERO);
        if (m_iCycle == 0) {
            AParticleManager::ms_pSingleton->StartEffect(g_strMouthSpray, oMatrix.GetTranslation(),
                                                     oMatrix.AsBasisVector4(BASISVECTOR_FORWARD), 1);
        }
        m_qRotation.MatToQuat(oMatrix);
        m_vPosition = oMatrix.GetTranslation();
        return;
    }

    m_fTime += a_fDeltaTime;
    m_pModel->GetBoneMatrix(m_iNozzle, oMatrix);
    TQuaternion qEnd;
    qEnd.MatToQuat(oMatrix);
    TINT iCount = TMath_FloorToInt(m_fTime * 59.999996f);
    for (TINT i = 1; i <= iCount; i++) {
        TFLOAT fElapsed = (TFLOAT)i * 0.016666668f;
        TFLOAT fRatio = fElapsed / m_fTime;
        TQuaternion qRotation(m_qRotation);
        qRotation.Slerp(qEnd, fRatio);
        TMatrix44 oRotation;
        oRotation.SetFromQuaternion(qRotation);
        oRotation.GetTranslation().Lerp4(m_vPosition, oMatrix.GetTranslation(), fRatio);
        if (iCount == i) {
            m_qRotation = qRotation;
            m_vPosition = oRotation.GetTranslation();
        }

        TFLOAT fRemaining = m_fTime - fElapsed;
        TVector4 vVelocity = oRotation.AsBasisVector4(BASISVECTOR_FORWARD) * 4.0f;
        vVelocity.y += g_fWaterGravity * fRemaining;

        TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
        TVector4 vSide;
        vSide.Set(0.0f, 0.0f, rRandom.GetFloatMinMax(-0.2f, 0.2f), 0.0f);
        oRotation.TransformVector(vSide);
        vVelocity += vSide;
        oRotation.GetTranslation() += vVelocity * fRemaining;

        TFLOAT fX = rRandom.GetFloatMinMax(-0.0375f, 0.0375f);
        TFLOAT fY = rRandom.GetFloatMinMax(-0.0375f, 0.0375f);
        TFLOAT fZ = rRandom.GetFloatMinMax(-0.0375f, 0.0375f);
        TVector4 vJitter;
        vJitter.Set(fX, fY, fZ, 0.0f);
        oRotation.GetTranslation() += vJitter;
        FireDrop(oRotation, vVelocity, i, vJitter * -6.67f);
        if (m_iCycle == 0) {
            AParticleManager::ms_pSingleton->StartEffect(g_strMouthSpray, oMatrix.GetTranslation(),
                                                     oMatrix.AsBasisVector4(BASISVECTOR_FORWARD), 1);
        }
    }
    m_fTime -= (TFLOAT)iCount * 0.016666668f;
}

void AWeaponWaterSpray::FireDrop(TMatrix44 &a_rMatrix, TVector4 &a_rVector, TINT a_iValue,
                                    const TVector4 &a_rDirection)
{
    if (m_pEmitter == TNULL)
        return;
    AProjectileShotView *pProjectile = AProjectileManager::ms_pSingleton->Fire(2,
        *(const TVector4 *)&a_rMatrix.m_f41, a_rVector);
    if (pProjectile == TNULL)
        return;
    AParticle *pParticle = m_pEmitter->EmitOne();
    if (pParticle != TNULL) {
        TINT iNext = m_iCycle + 1;
        m_iCycle = iNext % 20;
        void *pEntity = TNULL;
        if (m_pEntity)
            pEntity = m_pEntity;
        ((AProjectileWaterSpray *)pProjectile)->SetUp(
            pParticle, pEntity, a_iValue, m_iCycle == 0, a_rDirection, 0.2f);
    }
    else {
        AProjectileManager::ms_pSingleton->Finish((AProjectile *)pProjectile);
    }
}

inline AWeaponWaterSpray::~AWeaponWaterSpray()
{
}

inline TINT AWeaponWaterSpray::GetWeaponType()
{
    return 5;
}

inline TBOOL AWeaponWaterSpray::IsUnlocked()
{
    return 0;
}

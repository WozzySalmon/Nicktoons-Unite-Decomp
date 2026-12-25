// Unit 0x7F193344-0x7F193C9C (was game/AWeaponGhostFist.cpp): AWeaponGhostFist.

#include <new>
#include "game/AWeaponGhostFist.h"
#include "game/AGameplayData.h"

TDEFINE_CLASS(AWeaponGhostFist, TObject, 0x10000, 16);

// A 0.0f comes first in the original's constants, after "bad_alloc", and no
// code uses it: a constant of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h). This stand-in gives it; what the function was is
// unknown.
static TSTRIPPED TFLOAT AWeaponGhostFist_StrippedConstant()
{
    return 0.0f;
}

AWeaponGhostFist::AWeaponGhostFist() : AWeapon()
{
    m_iCollisionMask = 0xC1;
    m_fChargeTime = -1.0f;
    m_iStrike = 0;
    m_pHit = 0;
}

AWeaponGhostFist::~AWeaponGhostFist()
{
}

void AWeaponGhostFist::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = m_fChargeTime;
    if (fValue >= 0.0f) {
        TFLOAT fNew = a_fDeltaTime * 3.0f + fValue;
        m_fChargeTime = fNew;
        if (fNew > 1.0f) {
            m_iStrike = 0;
            m_fChargeTime = -1.0f;
        }
    }
}

void AWeaponGhostFist::StartFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1)
{
    m_oLeftFistEffect.Start(a_rVec);
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_oRightFistEffect.Start(a_rVec1);
}

void AWeaponGhostFist::StopCharge()
{
    m_oLeftFistEffect.Stop();
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_oRightFistEffect.Stop();
}

void AWeaponGhostFist::MoveFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1)
{
    m_oLeftFistEffect.SetPosition(a_rVec);
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_oRightFistEffect.SetPosition(a_rVec1);
}

void AWeaponGhostFist::MoveFistEffectsFrom(const TVector4 &a_rVec, const TVector4 &a_rVec1, const TVector4 &a_rVec2)
{
    m_vFistPosition = a_rVec;
    m_oLeftFistEffect.SetPosition(a_rVec1);
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_oRightFistEffect.SetPosition(a_rVec2);
}

void AWeaponGhostFist::FireFist(const TVector4 &a_rVec)
{
    m_fChargeTime = 0.0f;
    m_oLeftFistEffect.Stop();
    TINT iState = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0);
    if (iState == 2)
        m_oRightFistEffect.Stop();

    AMotorComponent *pMotor = ((ANTWorldEntity *)m_pEntity)->m_oComponents.m_pMotor;
    TFLOAT fSpeed = pMotor->GetCurrentSpeed();
    TINT iUnk58 = m_iStrikeKind;
    TFLOAT fAngle;
    TFLOAT fVec;

    if (iUnk58 == 0) {
        static TFLOAT s_fAngle = cosf(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle2 * 0.01745329424738884f);
        fAngle = s_fAngle;
        fVec = AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistReach2;
    }
    else if (iUnk58 == 1) {
        static TFLOAT s_fAngle = cosf(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle1 * 0.01745329424738884f);
        fAngle = s_fAngle;
        fVec = AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistReach1;
    }
    else if (iUnk58 == 2) {
        static TFLOAT s_fAngle = cosf(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle3 * 0.01745329424738884f);
        fAngle = s_fAngle;
        fVec = AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistReach3;
    }
    else if (iUnk58 == 3) {
        static TFLOAT s_fAngle = cosf(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle4 * 0.01745329424738884f);
        fAngle = s_fAngle;
        fVec = AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistReach4;
    }
    else {
        return;
    }

    TINT iAnim;
    if (iState == 2) {
        iAnim = m_iStrike ? 0x19 : 0x18;
        fVec *= 1.5f;
    }
    else {
        iAnim = m_iStrike ? 0x17 : 0x16;
    }
    HitEntitiesInFront(a_rVec, fVec, iAnim, fAngle);

    m_pHit = (AProjectileGhostFist *)AProjectileManager::ms_pSingleton->Fire(
        0xD, m_vFistPosition, a_rVec * (fSpeed + AGameplayData::ms_pSingleton->m_pEffects->m_fGhostFistShotSpeed));
    if (m_pHit != 0) {
        m_pHit->SetUp(m_pEntity, m_iCollisionMask, m_iStrike);
        if (m_iStrike == 1)
            Rumble(1, 2, 4);
    }

    TVector4 oColour;
    switch (m_iStrikeKind) {
    case 0: {
        oColour.Set(0.0f, 0.75f, 0.5f, 1.0f);
        m_pHit->SetHand(0);
        m_pHit->SetOffset(oColour);
        m_pHit->RollMatrix(g_fPi * 0.125f);
        m_pHit->SetSpiral(g_fPi * 0.25f, g_fPi * 1.75f);
        break;
    }
    case 1: {
        oColour.Set(0.0f, 0.74f, 0.5f, 1.0f);
        m_pHit->SetHand(1);
        m_pHit->SetOffset(oColour);
        m_pHit->RollMatrix(-g_fPi * 0.125f);
        m_pHit->SetSpiral(g_fPi * 0.25f, g_fPi * 1.75f);
        break;
    }
    case 2: {
        oColour.Set(0.0f, 0.7f, 0.5f, 1.0f);
        m_pHit->SetHand(1);
        m_pHit->SetOffset(oColour);
        m_pHit->SetSpiral(g_fPi * 1.75f, g_fPi * 4.0f);
        m_pHit->SetSpiralSpeed(g_fTwoPi + g_fTwoPi);
        break;
    }
    case 3: {
        oColour.Set(0.0f, 0.7f, 0.5f, 1.0f);
        m_pHit->SetHand(1);
        m_pHit->SetOffset(oColour);
        m_pHit->RollMatrix(-g_fHalfPi);
        m_pHit->SetSpiral(g_fPi * 0.25f, g_fPi * 1.75f);
        break;
    }
    }
    GetShotCost(m_iStrike, 1);
}

void AWeaponGhostFist::SetCollisionMask(TINT a_iUnk)
{
    m_iCollisionMask = a_iUnk == 1 ? 0x10 : 0xC1;
}

void AWeaponGhostFist::SetStrike(TINT a_iStrikeKind)
{
    m_iStrikeKind = a_iStrikeKind;
}

inline TINT AWeaponGhostFist::GetWeaponType()
{
    return 0;
}

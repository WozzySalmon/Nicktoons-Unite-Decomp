// Unit 0x7F193344-0x7F193C9C (was game/Unk7F193344.cpp): AWeaponGhostFist.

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
    m_iUnk50 = 0xC1;
    m_fUnk30 = -1.0f;
    m_iStrike = 0;
    m_pHit = 0;
}

AWeaponGhostFist::~AWeaponGhostFist()
{
}

void AWeaponGhostFist::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = m_fUnk30;
    if (fValue >= 0.0f) {
        TFLOAT fNew = a_fDeltaTime * 3.0f + fValue;
        m_fUnk30 = fNew;
        if (fNew > 1.0f) {
            m_iStrike = 0;
            m_fUnk30 = -1.0f;
        }
    }
}

void AWeaponGhostFist::StartFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1)
{
    m_unk10.Start(a_rVec);
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_unk20.Start(a_rVec1);
}

void AWeaponGhostFist::StopCharge()
{
    m_unk10.Stop();
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_unk20.Stop();
}

void AWeaponGhostFist::MoveFistEffects(const TVector4 &a_rVec, const TVector4 &a_rVec1)
{
    m_unk10.SetPosition(a_rVec);
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_unk20.SetPosition(a_rVec1);
}

void AWeaponGhostFist::MoveFistEffectsFrom(const TVector4 &a_rVec, const TVector4 &a_rVec1, const TVector4 &a_rVec2)
{
    m_vec40 = a_rVec;
    m_unk10.SetPosition(a_rVec1);
    if (AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0) == 2)
        m_unk20.SetPosition(a_rVec2);
}

void AWeaponGhostFist::FireFist(const TVector4 &a_rVec)
{
    m_fUnk30 = 0.0f;
    m_unk10.Stop();
    TINT iState = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0), 0);
    if (iState == 2)
        m_unk20.Stop();

    TUnk7F193680Part *pPart = *(TUnk7F193680Part **)((char *)m_pEntity + 0x9C);
    TFLOAT fDamage = pPart->Unk5C();
    TINT iUnk58 = m_iUnk58;
    TFLOAT fAngle;
    TFLOAT fVec;

    if (iUnk58 == 0) {
        static TFLOAT s_fAngle = Unk7F312390(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle2 * 0.01745329424738884f);
        fAngle = s_fAngle;
        fVec = AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistReach2;
    }
    else if (iUnk58 == 1) {
        static TFLOAT s_fAngle = Unk7F312390(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle1 * 0.01745329424738884f);
        fAngle = s_fAngle;
        fVec = AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistReach1;
    }
    else if (iUnk58 == 2) {
        static TFLOAT s_fAngle = Unk7F312390(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle3 * 0.01745329424738884f);
        fAngle = s_fAngle;
        fVec = AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistReach3;
    }
    else if (iUnk58 == 3) {
        static TFLOAT s_fAngle = Unk7F312390(AGameplayData::ms_pSingleton->m_pAiming->m_fGhostFistAngle4 * 0.01745329424738884f);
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
        0xD, m_vec40, a_rVec * (fDamage + AGameplayData::ms_pSingleton->m_pEffects->m_fGhostFistShotSpeed));
    if (m_pHit != 0) {
        m_pHit->SetUp(m_pEntity, m_iUnk50, m_iStrike);
        if (m_iStrike == 1)
            Rumble(1, 2, 4);
    }

    TVector4 oColour;
    switch (m_iUnk58) {
    case 0: {
        oColour.Set(0.0f, 0.75f, 0.5f, 1.0f);
        m_pHit->SetHand(0);
        m_pHit->SetOffset(oColour);
        m_pHit->RollMatrix(lbl_801984C8 * 0.125f);
        m_pHit->SetSpiral(lbl_801984C8 * 0.25f, lbl_801984C8 * 1.75f);
        break;
    }
    case 1: {
        oColour.Set(0.0f, 0.74f, 0.5f, 1.0f);
        m_pHit->SetHand(1);
        m_pHit->SetOffset(oColour);
        m_pHit->RollMatrix(-lbl_801984C8 * 0.125f);
        m_pHit->SetSpiral(lbl_801984C8 * 0.25f, lbl_801984C8 * 1.75f);
        break;
    }
    case 2: {
        oColour.Set(0.0f, 0.7f, 0.5f, 1.0f);
        m_pHit->SetHand(1);
        m_pHit->SetOffset(oColour);
        m_pHit->SetSpiral(lbl_801984C8 * 1.75f, lbl_801984C8 * 4.0f);
        m_pHit->Unk7F184CE4(lbl_801984D0 + lbl_801984D0);
        break;
    }
    case 3: {
        oColour.Set(0.0f, 0.7f, 0.5f, 1.0f);
        m_pHit->SetHand(1);
        m_pHit->SetOffset(oColour);
        m_pHit->RollMatrix(-lbl_801984CC);
        m_pHit->SetSpiral(lbl_801984C8 * 0.25f, lbl_801984C8 * 1.75f);
        break;
    }
    }
    GetShotCost(m_iStrike, 1);
}

void AWeaponGhostFist::SetCollisionMask(TINT a_iUnk)
{
    m_iUnk50 = a_iUnk == 1 ? 0x10 : 0xC1;
}

void AWeaponGhostFist::SetStrike(TINT a_iUnk)
{
    m_iUnk58 = a_iUnk;
}

inline TINT AWeaponGhostFist::GetWeaponType()
{
    return 0;
}

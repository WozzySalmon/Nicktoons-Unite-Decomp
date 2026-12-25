// Unit 0x7F19B2BC-0x7F19C7C0 (was game/AWeaponStarFlinger.cpp): AWeaponStarFlinger
// (include/game/AWeaponStarFlinger.h).

#include <new>
// The original's .rodata has TRenderName.h's message between "bad_alloc" and
// this unit's strings, so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "toshi/TQuaternion.h"
#include "game/AWeaponStarFlinger.h"
#include "game/AAnimatableObject.h"
#include "game/AProjectile.h"
#include "game/AProjectilePocketPoofer.h"
#include "game/AGameplayData.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AWeaponGhostFist.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/ACameraCollisionEdge.h"

TDEFINE_CLASS(AWeaponStarFlinger, ATimmyWeapon, 0x10000, 4);

// Pooled names, in the order the static initialiser builds them.
static TPString8Static s_strTimmy = "timmy";
static TPString8Static s_strTimmySFW = "Timmy_SF_W";
static TPString8Static s_strTimmySFC = "Timmy_SF_C";
static TPString8Static s_strWandaIdle = "wanda_idle";
static TPString8Static s_strWandaCharging = "wanda_charging";
static TPString8Static s_strWandaCharged = "wanda_charged";
static TPString8Static s_strCosmoIdle = "cosmo_idle";
static TPString8Static s_strCosmoFire = "cosmo_fire";
static TPString8Static s_strCosmoCharging = "cosmo_charging";
static TPString8Static s_strCosmoCharged = "cosmo_charged";

AWeaponStarFlinger::AWeaponStarFlinger()
    : m_iState(0), m_pHolder(TNULL), m_pWanda(TNULL), m_pCosmo(TNULL), m_iCosmoBone(-1),
      m_iHandBone(-1), m_iFlingerBone(-1), m_iSpineBone(-1), m_iNozzleBone(-1)
{
}

AWeaponStarFlinger::~AWeaponStarFlinger()
{
    DestroyModels();
}

void AWeaponStarFlinger::AttachTo(void *a_pEntity)
{
    m_pHolder = static_cast<ANTWorldEntityAnimated *>(a_pEntity)->m_pAnimatable;
    CreateModels();
    m_pEntity = a_pEntity;
}

void AWeaponStarFlinger::CreateModels()
{
    m_pWanda = CreateModel(&s_strTimmySFW.m_oString);
    AddNamedAnimation(m_pWanda, &s_strWandaIdle.m_oString, 1);
    AddNamedAnimation(m_pWanda, &s_strWandaCharging.m_oString, 0);
    AddNamedAnimation(m_pWanda, &s_strWandaCharged.m_oString, 1);
    m_pWanda->GetModelRef()->DisableMultiTexture();

    m_pCosmo = CreateModel(&s_strTimmySFC.m_oString);
    AddNamedAnimation(m_pCosmo, &s_strCosmoIdle.m_oString, 1);
    AddNamedAnimation(m_pCosmo, &s_strCosmoFire.m_oString, 0);
    AddNamedAnimation(m_pCosmo, &s_strCosmoCharging.m_oString, 0);
    AddNamedAnimation(m_pCosmo, &s_strCosmoCharged.m_oString, 1);
    m_pCosmo->GetModelRef()->DisableMultiTexture();

    m_iHandBone = m_pHolder->GetModelRef()->GetBone(TString8("ch_r_locator", 0));
    m_iFlingerBone = m_pHolder->GetModelRef()->GetBone(TString8("ch_flinger", 0));
    m_iSpineBone = m_pHolder->GetModelRef()->GetBone(TString8("c_spine", 0));
    m_iNozzleBone = m_pCosmo->GetModelRef()->GetBone(TString8("nozzle", 0));
}

void AWeaponStarFlinger::DestroyModels()
{
    DestroyModel(m_pCosmo);
    m_pCosmo = TNULL;
    DestroyModel(m_pWanda);
    m_pWanda = TNULL;
}

void AWeaponStarFlinger::Update(TFLOAT a_fDeltaTime)
{
    if (m_iState == 3) {
        if (m_pWanda->IsAnimationDone(s_strWandaCharging.m_oString) != 0)
            SetFlingerState(4);
    }
    else if (m_iState == 2) {
        if (m_pCosmo->IsAnimationDone(s_strCosmoFire.m_oString) != 0)
            m_pCosmo->PlayAnimation(s_strCosmoIdle.m_oString);
    }
}

void AWeaponStarFlinger::UpdateAttachments()
{
    if (m_iState != 0) {
        AttachToBone(m_pCosmo, m_iCosmoBone);
        AttachToBone(m_pWanda, m_iSpineBone);
    }
}

void AWeaponStarFlinger::SetFairyScale(TFLOAT a_fValue)
{
    m_pWanda->GetModelRef()->m_vScale.Set(a_fValue, a_fValue, a_fValue, 1.0f);
    m_pCosmo->GetModelRef()->m_vScale.Set(a_fValue, a_fValue, a_fValue, 1.0f);
}

void AWeaponStarFlinger::Fire(const TVector4 &a_rVec, TBOOL a_bCharged)
{
    m_pCosmo->PlayAnimation(s_strCosmoFire.m_oString);

    TVector4 oPos;
    TMatrix44 oMatrix;
    m_pCosmo->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
    oPos = oMatrix.GetTranslation();
    TFLOAT fSpeed = AGameplayData::ms_pSingleton->m_pEffects->m_fStarSpeed;
    TVector4 oDirection = a_rVec * fSpeed;
    oDirection.w = 1.0f;

    AProjectilePocketPoofer *pProjectile = (AProjectilePocketPoofer *)AProjectileManager::ms_pSingleton->Fire(6, oPos, oDirection);
    if (pProjectile != TNULL) {
        pProjectile->SetUp(static_cast<ANTWorldEntity *>(m_pEntity), a_bCharged);
        if (a_bCharged == 1)
            Rumble(1, 2, 4);
    }

    // The guard and the value are the unit's two words at 0x80197458.
    static TFLOAT s_fSin = cosf(
        AGameplayData::ms_pSingleton->m_pAiming->m_fStarAngle * 0.017453294f);

    TINT iType = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(0xC), 0xC);
    TINT iMode;
    if (iType == 2 && a_bCharged == 1)
        iMode = 0x10;
    else if ((iType == 1 && a_bCharged == 1) || iType == 2)
        iMode = 0xF;
    else
        iMode = 0xE;

    if (HitEntitiesInFront(a_rVec, AGameplayData::ms_pSingleton->m_pAiming->m_fStarReach, iMode, s_fSin) != 0) {
        pProjectile->Finish();
        SetFlingerState(2);
        GetShotCost(a_bCharged, 1);
        return;
    }

    if ((a_bCharged != 0 && iType == 1) || (iType == 2 && a_bCharged == 0)) {
        TFLOAT fAngle = AGameplayData::ms_pSingleton->m_pEffects->m_fStarAngle;
        fAngle *= 0.017453294f;
        TMatrix44 oMatrix2 = ((ANTWorldEntity *)m_pEntity)->GetTransform();
        oMatrix2.LookAtDirection(a_rVec, TVector4::VEC_NEGY);
        TQuaternion oQuat;
        TMatrix44::MatToQuat(oQuat, oMatrix2);
        oQuat.RotateAroundAxis(TVector4::VEC_POSY, fAngle * 0.5f);
        oDirection.Set(0.0f, 0.0f, fSpeed, 1.0f);
        TQuaternion::RotateVector(oDirection, oQuat, oDirection);

        pProjectile = (AProjectilePocketPoofer *)AProjectileManager::ms_pSingleton->Fire(6, oPos, oDirection);
        if (pProjectile != TNULL)
            pProjectile->SetUp(static_cast<ANTWorldEntity *>(m_pEntity), a_bCharged);

        oQuat.RotateAroundAxis(TVector4::VEC_POSY, -fAngle);
        oDirection.Set(0.0f, 0.0f, fSpeed, 1.0f);
        TQuaternion::RotateVector(oDirection, oQuat, oDirection);
        pProjectile = (AProjectilePocketPoofer *)AProjectileManager::ms_pSingleton->Fire(6, oPos, oDirection);
        if (pProjectile != TNULL)
            pProjectile->SetUp(static_cast<ANTWorldEntity *>(m_pEntity), a_bCharged);
    }
    GetShotCost(a_bCharged, 1);
    SetFlingerState(2);
}

void AWeaponStarFlinger::AttachToBone(AAnimatableObject *a_pData, TINT a_iIndex)
{
    TMatrix44 oMatrix;
    static_cast<ANTWorldEntityAnimated *>(GetEntity())->m_pAnimatable->GetModelRef()->GetBoneMatrix(a_iIndex, oMatrix);
    oMatrix.RotateX2(g_fPi);
    oMatrix.RotateZ2(g_fPi);
    a_pData->GetModelRef()->SetMatrix(oMatrix);
}

TVector4 AWeaponStarFlinger::GetMuzzlePosition()
{
    TMatrix44 oMatrix;
    m_pCosmo->GetModelRef()->GetBoneMatrix(m_iNozzleBone, oMatrix);
    TVector4 vResult = oMatrix.GetTranslation();
    return vResult;
}

void AWeaponStarFlinger::SetFlingerState(TINT a_iState)
{
    if (m_iState != a_iState) {
        switch (a_iState) {
        case 3:
            m_pCosmo->PlayAnimation(s_strCosmoCharging.m_oString);
            m_pWanda->PlayAnimation(s_strWandaCharging.m_oString);
            break;
        case 4:
            m_pCosmo->PlayAnimation(s_strCosmoCharged.m_oString);
            m_pWanda->PlayAnimation(s_strWandaCharged.m_oString);
            break;
        case 2:
            m_pCosmo->SetVisible(1);
            m_pWanda->SetVisible(1);
            m_pCosmo->PlayAnimation(s_strCosmoIdle.m_oString);
            m_pWanda->PlayAnimation(s_strWandaIdle.m_oString);
            m_iCosmoBone = m_iHandBone;
            break;
        case 1:
            m_pCosmo->PlayAnimation(s_strCosmoIdle.m_oString);
            m_pWanda->PlayAnimation(s_strWandaIdle.m_oString);
            m_iCosmoBone = m_iFlingerBone;
            break;
        case 0:
            m_pCosmo->SetVisible(0);
            m_pWanda->SetVisible(0);
            break;
        }
        m_iState = a_iState;
    }
}

void AWeaponStarFlinger::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible == 1) {
        SetFlingerState(2);
        return;
    }
    m_pCosmo->SetVisible(
        m_pHolder->GetModelInstance()->m_iFlags & 1);
    m_pWanda->SetVisible(
        m_pHolder->GetModelInstance()->m_iFlags & 1);
    SetFlingerState(1);
}

void AWeaponStarFlinger::SetFiring(TINT a_iFiring)
{
    if (a_iFiring == 1)
        SetFlingerState(2);
    else
        SetFlingerState(0);
}

void AWeaponStarFlinger::StartCharge()
{
    SetFlingerState(3);
}

void AWeaponStarFlinger::StopCharge()
{
    SetFlingerState(2);
}

// Copies emitted after the static initialiser: their functions use the class
// vtable, so GCC writes them out of line here.
inline TINT AWeaponStarFlinger::GetWeaponType() { return 0xC; }
inline void *AWeaponStarFlinger::GetWeaponModel() { return m_pHolder; }

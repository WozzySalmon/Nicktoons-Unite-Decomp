// Unit 0x7F19B2BC-0x7F19C7C0 (was game/Unk7F19B2BC.cpp): AWeaponStarFlinger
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
#include "game/TUnk8019599C.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C40.h"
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
    : m_iState(0), m_pUnk14(TNULL), m_pUnk18(TNULL), m_pUnk1C(TNULL), m_iUnk20(-1),
      m_iUnk24(-1), m_iUnk28(-1), m_iUnk2C(-1), m_iUnk30(-1)
{
}

AWeaponStarFlinger::~AWeaponStarFlinger()
{
    Unk7F19B98C();
}

void AWeaponStarFlinger::Unk64(void *a_pUnk)
{
    m_pUnk14 = static_cast<ANTWorldEntityAnimated *>(a_pUnk)->m_pAnimD0;
    Unk7F19B424();
    m_pEntity = a_pUnk;
}

void AWeaponStarFlinger::Unk7F19B424()
{
    m_pUnk18 = Unk7F18AF44(&s_strTimmySFW.m_oString);
    Unk7F18AFF0(m_pUnk18, &s_strWandaIdle.m_oString, 1);
    Unk7F18AFF0(m_pUnk18, &s_strWandaCharging.m_oString, 0);
    Unk7F18AFF0(m_pUnk18, &s_strWandaCharged.m_oString, 1);
    {
        TRef<AModelInstance> oRef(m_pUnk18->GetModelInstance());
        oRef->Unk7F05D0AC();
    }

    m_pUnk1C = Unk7F18AF44(&s_strTimmySFC.m_oString);
    Unk7F18AFF0(m_pUnk1C, &s_strCosmoIdle.m_oString, 1);
    Unk7F18AFF0(m_pUnk1C, &s_strCosmoFire.m_oString, 0);
    Unk7F18AFF0(m_pUnk1C, &s_strCosmoCharging.m_oString, 0);
    Unk7F18AFF0(m_pUnk1C, &s_strCosmoCharged.m_oString, 1);
    {
        TRef<AModelInstance> oRef(m_pUnk1C->GetModelInstance());
        oRef->Unk7F05D0AC();
    }

    {
        TRef<AModelInstance> oRef(m_pUnk18->GetModelInstance());
        TString8 oName("ch_r_locator", 0);
        m_iUnk24 = oRef->Unk7F05C1C0(oName);
    }
    {
        TRef<AModelInstance> oRef(m_pUnk18->GetModelInstance());
        TString8 oName("c_spine", 0);
        m_iUnk28 = oRef->Unk7F05C1C0(oName);
    }
    {
        TRef<AModelInstance> oRef(m_pUnk18->GetModelInstance());
        TString8 oName("ch_flinger", 0);
        m_iUnk2C = oRef->Unk7F05C1C0(oName);
    }
    {
        TRef<AModelInstance> oRef(m_pUnk1C->GetModelInstance());
        TString8 oName("nozzle", 0);
        m_iUnk30 = oRef->Unk7F05C1C0(oName);
    }
}

void AWeaponStarFlinger::Unk7F19B98C()
{
    Unk7F18AFC4(m_pUnk1C);
    m_pUnk1C = TNULL;
    Unk7F18AFC4(m_pUnk18);
    m_pUnk18 = TNULL;
}

void AWeaponStarFlinger::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (m_iState == 3) {
        if (m_pUnk18->Unk7F020ECC(s_strWandaCharging.m_oString) != 0)
            Unk7F19C320(4);
    }
    else if (m_iState == 2) {
        if (m_pUnk1C->Unk7F020ECC(s_strCosmoFire.m_oString) != 0)
            m_pUnk1C->PlayAnimation(s_strCosmoIdle.m_oString);
    }
}

void AWeaponStarFlinger::Unk70()
{
    if (m_iState != 0) {
        Unk7F19C074(m_pUnk1C, m_iUnk20);
        Unk7F19C074(m_pUnk18, m_iUnk2C);
    }
}

void AWeaponStarFlinger::Unk7F19BAB0(TFLOAT a_fValue)
{
    {
        TRef<AModelInstance> oRef(m_pUnk18->GetModelInstance());
        AModelInstance *pInstance = oRef.Get();
        pInstance->m_vUnk20.x = a_fValue;
        pInstance->m_vUnk20.w = 1.0f;
        pInstance->m_vUnk20.y = a_fValue;
        pInstance->m_vUnk20.z = a_fValue;
    }
    {
        TRef<AModelInstance> oRef(m_pUnk1C->GetModelInstance());
        AModelInstance *pInstance = oRef.Get();
        pInstance->m_vUnk20.x = a_fValue;
        pInstance->m_vUnk20.w = 1.0f;
        pInstance->m_vUnk20.y = a_fValue;
        pInstance->m_vUnk20.z = a_fValue;
    }
}

void AWeaponStarFlinger::Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk)
{
    m_pUnk1C->PlayAnimation(s_strCosmoFire.m_oString);

    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oRef(m_pUnk1C->GetModelInstance());
        oRef->Unk7F05C25C(m_iUnk30, oMatrix);
    }
    TVector4 oPos = oMatrix.GetTranslation();
    TVector4 oDirection = a_rVec * TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk6C;
    oDirection.w = 1.0f;

    TUnk7F16D7CC *pOwner = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(6, oPos, oDirection);
    if (pOwner != TNULL) {
        ((AProjectilePocketPoofer *)pOwner)->Unk7F186EC4(static_cast<TUnk7F16D5C4 *>(m_pEntity), a_bUnk);
        if (a_bUnk == 1)
            Unk7F18B8E0(1, 2, 4);
    }

    // The guard and the value are the unit's two words at 0x80197458.
    static TFLOAT s_fSin = Unk7F312390(
        TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk48 * 0.017453294f);

    TINT iType = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0xC), 0xC);
    TINT iMode;
    if (iType == 2 && a_bUnk == 1)
        iMode = 0x10;
    else if ((iType == 1 && a_bUnk == 1) || iType == 2)
        iMode = 0xF;
    else
        iMode = 0xE;

    if (Unk7F18B644(a_rVec, iMode, TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk44, s_fSin) != 0) {
        pOwner->m_pUnk08->Unk06();
        Unk7F19C320(2);
        Unk7F18B524(a_bUnk, 1);
        return;
    }

    if ((a_bUnk != 0 && iType == 1) || iType == 2) {
        TFLOAT fAngle = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk70 * 0.017453294f;
        TMatrix44 oMatrix2 = ((ANTWorldEntity *)m_pEntity)->Unk7F083F24();
        oMatrix2.Unk7F2933F8(a_rVec, TVector4::VEC_NEGY);
        TQuaternion oQuat;
        oQuat.Unk7F293890(oMatrix2);
        oQuat.Unk7F294BB0(TVector4::VEC_POSY, fAngle * 0.5f);
        TVector4 oAxis(0.0f, 0.0f, TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk6C, 1.0f);
        TVector4 oRotated;
        TQuaternion::RotateVector(oRotated, oQuat, oAxis);

        pOwner = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(6, oPos, oRotated);
        if (pOwner != TNULL)
            ((AProjectilePocketPoofer *)pOwner)->Unk7F186EC4(static_cast<TUnk7F16D5C4 *>(m_pEntity), a_bUnk);

        oQuat.Unk7F294BB0(TVector4::VEC_POSY, -fAngle);
        TQuaternion::RotateVector(oRotated, oQuat, oAxis);
        pOwner = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(6, oPos, oRotated);
        if (pOwner != TNULL)
            ((AProjectilePocketPoofer *)pOwner)->Unk7F186EC4(static_cast<TUnk7F16D5C4 *>(m_pEntity), a_bUnk);
    }
    Unk7F18B524(a_bUnk, 1);
    Unk7F19C320(2);
}

void AWeaponStarFlinger::Unk7F19C074(AAnimatableObject *a_pData, TINT a_iIndex)
{
    TMatrix44 oMatrix;
    {
        ANTWorldEntityAnimated *pEntity = static_cast<ANTWorldEntityAnimated *>(Unk60());
        TRef<AModelInstance> oRef(pEntity->m_pAnimD0->GetModelInstance());
        oRef->Unk7F05C25C(a_iIndex, oMatrix);
    }
    oMatrix.Unk7F293218(lbl_801984C8);
    oMatrix.Unk7F293358(lbl_801984C8);
    {
        TRef<AModelInstance> oRef(a_pData->GetModelInstance());
        oRef->Unk7F05BBDC(oMatrix);
    }
}

TVector4 AWeaponStarFlinger::Unk74()
{
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oRef(m_pUnk1C->GetModelInstance());
        oRef->Unk7F05C25C(m_iUnk30, oMatrix);
    }
    return oMatrix.GetTranslation();
}

void AWeaponStarFlinger::Unk7F19C320(TINT a_iState)
{
    if (m_iState != a_iState) {
        switch (a_iState) {
        case 3:
            m_pUnk1C->PlayAnimation(s_strCosmoCharging.m_oString);
            m_pUnk18->PlayAnimation(s_strWandaCharging.m_oString);
            break;
        case 4:
            m_pUnk1C->PlayAnimation(s_strCosmoCharged.m_oString);
            m_pUnk18->PlayAnimation(s_strWandaCharged.m_oString);
            break;
        case 2:
            m_pUnk1C->Unk7F021188(1);
            m_pUnk18->Unk7F021188(1);
            m_pUnk1C->PlayAnimation(s_strCosmoIdle.m_oString);
            m_pUnk18->PlayAnimation(s_strWandaIdle.m_oString);
            m_iUnk20 = m_iUnk24;
            break;
        case 1:
            m_pUnk1C->PlayAnimation(s_strCosmoIdle.m_oString);
            m_pUnk18->PlayAnimation(s_strWandaIdle.m_oString);
            m_iUnk20 = m_iUnk28;
            break;
        case 0:
            m_pUnk1C->Unk7F021188(0);
            m_pUnk18->Unk7F021188(0);
            break;
        }
        m_iState = a_iState;
    }
}

void AWeaponStarFlinger::Unk7F18B490(TBOOL a_bUnk)
{
    if (a_bUnk == 1) {
        Unk7F19C320(2);
        return;
    }
    m_pUnk1C->Unk7F021188(
        m_pUnk14->GetModelInstance()->m_uiUnk14 & 1);
    m_pUnk18->Unk7F021188(
        m_pUnk14->GetModelInstance()->m_uiUnk14 & 1);
    Unk7F19C320(1);
}

void AWeaponStarFlinger::Unk68(TINT a_iUnk)
{
    if (a_iUnk == 1)
        Unk7F19C320(2);
    else
        Unk7F19C320(0);
}

void AWeaponStarFlinger::Unk7F19C510()
{
    Unk7F19C320(3);
}

void AWeaponStarFlinger::Unk7F18BA1C()
{
    Unk7F19C320(2);
}

// Copies emitted after the static initialiser: their functions use the class
// vtable, so GCC writes them out of line here.
inline TINT AWeaponStarFlinger::Unk7F18BA04() { return 0xC; }
inline void *AWeaponStarFlinger::Unk6C() { return m_pUnk14; }

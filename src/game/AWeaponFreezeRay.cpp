// Unit 0x7F191D90-0x7F192F74 (was game/Unk7F191D90.cpp): AWeaponFreezeRay
// (include/game/AWeaponFreezeRay.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AWeaponFreezeRay.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk8019599C.h"
#include "game/AProjectileFreezeRayCharged.h"
#include "game/AProjectileFreezeRay.h"
#include "game/TUnk80195C20.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"

TDEFINE_CLASS(AWeaponFreezeRay, ATimmyWeapon, 0x10000, 4);

TPString8Static g_oAWeaponFreezeRayName = "timmyfreeze";

extern TPString8 lbl_80197068 __asm__("lbl_80197068");

AWeaponFreezeRay::AWeaponFreezeRay()
    : m_pEffect20(TNULL), m_iUnk24(0)
{
    m_pUnk18 = Unk7F18AF44(&g_oAWeaponFreezeRayName.m_oString);
    {
        TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
        ((AModelInstance *)oRef.Get())->Unk7F05D0AC();
    }
    {
        TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
        TString8 oName("nozzle", 0);
        m_iUnk1C = ((AModelInstance *)oRef.Get())->Unk7F05C1C0(oName);
    }
    {
        TString8 oName("fx_snowflake", 0);
        m_oUnk10 = lbl_801958A0->Unk7F05F25C(oName);
    }
    m_oUnk10->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oUnk10->Unk7F05C010(0);
    m_oUnk10->Unk7F05C808();
    m_oUnk10->m_uiUnk14 = (TUINT8)(m_oUnk10->m_uiUnk14 | 0x10);
    {
        AModelInstance *pModel = m_oUnk10;
        TFLOAT fValue = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk88;
        pModel->m_vUnk20.x = fValue;
        pModel->m_vUnk20.y = fValue;
        pModel->m_vUnk20.z = fValue;
        pModel->m_vUnk20.w = 1.0f;
    }
    {
        TString8 oName("fx_glowwhite", 0);
        m_oUnk14 = lbl_801958A0->Unk7F05F25C(oName);
    }
    m_oUnk14->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oUnk14->Unk7F05C010(0);
    m_oUnk14->Unk7F05C808();
    m_oUnk14->m_uiUnk14 = (TUINT8)(m_oUnk14->m_uiUnk14 | 0x10);
    m_oUnk14->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.0f, 1.0f));
    {
        AModelInstance *pModel = m_oUnk14;
        TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
        pModel->m_vUnk20.x = pInner->m_fUnk8C;
        pModel->m_vUnk20.y = pInner->m_fUnk90;
        pModel->m_vUnk20.z = pInner->m_fUnk8C;
        pModel->m_vUnk20.w = 1.0f;
    }
}

AWeaponFreezeRay::~AWeaponFreezeRay()
{
    if (m_oUnk14) {
        AModelInstance *pModel14 = m_oUnk14.Get();
        m_oUnk14 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel14);
    }
    if (m_oUnk10) {
        AModelInstance *pModel10 = m_oUnk10.Get();
        m_oUnk10 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel10);
    }
    Unk7F18AFC4(m_pUnk18);
    m_pUnk18 = TNULL;
}

void AWeaponFreezeRay::Unk64(void *a_pUnk)
{
    {
        TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
        ((AModelInstance *)oRef.Get())->Unk7F05D948(&ANTWorldEntity::Unk7F083E9C, a_pUnk);
    }
    m_pEntity = a_pUnk;
}

void AWeaponFreezeRay::Unk7F18B490(TBOOL a_bUnk)
{
    if (m_iUnk24 == a_bUnk)
        return;
    m_oUnk10->Unk7F05C010(0);
    m_oUnk14->Unk7F05C010(a_bUnk);
    m_iUnk24 = a_bUnk;
    if (a_bUnk) {
        TMatrix44 oMatrix;
        TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
        ((AModelInstance *)oRef.Get())->Unk7F05C25C(m_iUnk1C, oMatrix);
        m_pEffect20 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80197068, *(const TVector4 *)&oMatrix.m_f41, TVector4::VEC_POSY, 1);
        return;
    }
    if (m_pEffect20) {
        m_pEffect20->Unk7F22CF48(0, 1);
        m_pEffect20 = TNULL;
    }
}

void AWeaponFreezeRay::Unk70()
{
    TMatrix44 oMatrix;
    TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
    ((AModelInstance *)oRef.Get())->Unk7F05C25C(m_iUnk1C, oMatrix);
    TVector4 vPosition = *(const TVector4 *)&oMatrix.m_f41;
    if (m_pEffect20)
        m_pEffect20->m_vPosition = vPosition;
    m_oUnk14->Unk7F05BEC0(vPosition);
    m_oUnk14->Unk7F05D8B4();
    TMatrix44 oModelMatrix;
    m_oUnk14->Unk7F05BDBC(oModelMatrix);
    TVector4 vDiff = vPosition - (*(const TVector4 *)&oModelMatrix.m_f31
                                 * TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk90);
    m_oUnk10->Unk7F05BEC0(vDiff);
    m_oUnk10->Unk7F05D8B4();
}

void AWeaponFreezeRay::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    m_oUnk10->Unk7F05D520(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk84 * a_fDeltaTime);
}

void AWeaponFreezeRay::Unk7F19285C(TFLOAT a_fValue)
{
    TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
    {
        AModelInstance *pModel = m_oUnk14;
        TVector4 v(pInner->m_fUnk8C, pInner->m_fUnk90, pInner->m_fUnk8C, 1.0f);
        TVector4 vResult = v * pInner->m_fUnk90;
        pModel->m_vUnk20 = vResult;
    }
    {
        AModelInstance *pModel = m_oUnk10;
        TFLOAT fValue = pInner->m_fUnk88 * a_fValue;
        pModel->m_vUnk20.Set(fValue, fValue, fValue, 1.0f);
    }
    TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
    AModelInstance *pModel = (AModelInstance *)oRef.Get();
    pModel->m_vUnk20.Set(a_fValue, a_fValue, a_fValue, 1.0f);
}

void AWeaponFreezeRay::Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk)
{
    TVector4 vPosition;
    TMatrix44 oMatrix;
    TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
    ((AModelInstance *)oRef.Get())->Unk7F05C25C(m_iUnk1C, oMatrix);
    vPosition = *(const TVector4 *)&oMatrix.m_f41;
    ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(Unk60());
    // The motor is also the part whose slot 11 gives the damage value.
    TUnk7F193680Part *pPart = (TUnk7F193680Part *)pEntity->m_oComponents.m_pMotor;
    TFLOAT fDamage = pPart->Unk5C();

    if (a_bUnk) {
        TVector4 vDirection = a_rVec;
        vDirection.NormaliseXZ();
        TMatrix44 oDirectionMatrix;
        oDirectionMatrix.Unk7F2933F8(vDirection, TVector4::VEC_NEGY);
        oDirectionMatrix.Unk7F293218(TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk80 * 0.02f);
        TVector4 vForward = *(const TVector4 *)&oDirectionMatrix.m_f31;
        TVector4 vFireDirection = vForward * (fDamage * 0.5f);
        TVector4 vExtra = vForward * TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk7C;
        vFireDirection.Add(vExtra);
        vFireDirection.w = 0.0f;
        TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x11, vPosition, vFireDirection);
        if (pProjectile) {
            // Type 0x11 is the charged freeze-ray projectile.
            ((AProjectileFreezeRayCharged *)pProjectile)->Unk7F183518(static_cast<TUnk7F183518 *>(m_pEntity));
            Unk7F18B8E0(1, 2, 4);
        }
    }
    else {
        TVector4 vDirection;
        vDirection.Multiply(a_rVec, fDamage * 0.5f + TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk78);
        vDirection.w = 0.0f;
        TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x10, vPosition, vDirection);
        if (pProjectile)
            // Type 0x10 is the freeze-ray projectile.
            ((AProjectileFreezeRay *)pProjectile)->Unk7F182934(static_cast<TUnk7F1820F8Obj *>(m_pEntity), 0);
    }
    Unk7F18B524(a_bUnk, 1);
}

TVector4 AWeaponFreezeRay::Unk74()
{
    TMatrix44 oMatrix;
    TRef<AModelInstance> oRef = m_pUnk18->GetModelRef();
    ((AModelInstance *)oRef.Get())->Unk7F05C25C(m_iUnk1C, oMatrix);
    return *(const TVector4 *)&oMatrix.m_f41;
}

inline TINT AWeaponFreezeRay::Unk7F18BA04() { return 0xF; }
inline void *AWeaponFreezeRay::Unk6C() { return m_pUnk18; }
inline TBOOL AWeaponFreezeRay::Unk7F18B470() { return (TBOOL)m_iUnk24; }

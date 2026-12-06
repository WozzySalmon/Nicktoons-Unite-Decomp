// Unit 0x7F1974E8-0x7F198E30 (was game/Unk7F1974E8.cpp):
// AWeaponQuarterBackGear (include/game/AWeaponQuarterBackGear.h).

#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TTransformObject.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F2A7624.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponQuarterBackGear.h"
#include "game/AJimmy.h"
#include "game/AGndMotorComponent.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/TUnk80195960.h"
#include "game/TUnk80195C40.h"

extern TPString8 lbl_80196F44 __asm__("lbl_80196F44");
extern TPString8 lbl_801971D4 __asm__("lbl_801971D4");

TDEFINE_CLASS(AWeaponQuarterBackGear, AWeapon, 0x10000, 4);

AWeaponQuarterBackGear::AWeaponQuarterBackGear()
    : m_fUnk10(0.0f), m_bUnk14(TFALSE), m_fUnk18(0.0f), m_bUnk1C(TFALSE),
      m_fUnk20(0.0f), m_fUnk28(0.0f), m_pUnk30(TNULL), m_fUnk44(0.0f)
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("Jimmy_Helm", 0);
        m_pUnk30 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk30->Unk7F05C010(0);
    m_pUnk30->Unk7F05D0AC();

    pManager = lbl_801958A0;
    {
        TString8 oName("Jimmy_Pads", 0);
        m_pUnk04 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk04->Unk7F05C010(0);
    m_pUnk04->Unk7F05D0AC();
}

AWeaponQuarterBackGear::~AWeaponQuarterBackGear()
{
    AModelInstance *pModel = m_pUnk04;
    m_pUnk04 = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);
    pModel = m_pUnk30;
    m_pUnk30 = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);
}

void AWeaponQuarterBackGear::Unk7F18BA14(void *a_pEntity)
{
    APlayerEntity *pEntity = (APlayerEntity *)a_pEntity;
    {
        TRef<AModelInstance> ref = pEntity->m_pAnimD0->GetModelRef();
        TString8 oName("c_spine1", 0);
        m_iUnk38 = ref->Unk7F05C1C0(oName);
    }
    {
        TRef<AModelInstance> ref = pEntity->m_pAnimD0->GetModelRef();
        TString8 oName("c_head", 0);
        m_iUnk34 = ref->Unk7F05C1C0(oName);
    }
    m_pEntity = a_pEntity;
    m_fUnk2C = pEntity->m_fUnk15C;
}

void AWeaponQuarterBackGear::Unk7F18B490(TBOOL a_bUnk)
{
    if (Unk7F0D11F4(0, &m_pUnk04))
        m_pUnk04->Unk7F05C010(a_bUnk);
    if (Unk7F0D11F4(0, &m_pUnk30))
        m_pUnk30->Unk7F05C010(a_bUnk);
}

void AWeaponQuarterBackGear::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk24 == 1) {
        if (m_bUnk14 == 1) {
            if (!(m_fUnk18 <= 0.0f)) {
                m_fUnk18 -= a_fDeltaTime;
                AGndMotorComponent *pMotor = ((ANTWorldEntity *)m_pEntity)->FindComponent<AGndMotorComponent>();
                if (pMotor->m_iUnk16C != 0) {
                    TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.1f, 0.5f);
                    m_bUnk14 = TFALSE;
                    ((AJimmy *)m_pEntity)->Unk7F099AB4(1);

                    TVector4 vDirection = ((AJimmy *)m_pEntity)->Unk7F084050();
                    pMotor = ((ANTWorldEntity *)m_pEntity)->FindComponent<AGndMotorComponent>();
                    TVector4 vNormal = pMotor->m_vUnk170;
                    TVector4 vReflected = vNormal;
                    TFLOAT fDot = vDirection.Unk7F299154(vNormal);
                    vReflected.Multiply(fDot + fDot);
                    vDirection.x -= vReflected.x;
                    vDirection.y -= vReflected.y;
                    vDirection.z -= vReflected.z;
                    vDirection.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk20 * 0.6f);
                    vDirection.y = -4.0f;
                    ((AJimmy *)m_pEntity)->m_oComponents.m_pMotor->Unk7F0BB154(vDirection,
                        TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk48 * 0.5f, -15.0f);
                    Unk7F18B8E0(1, 2, 2);
                }
                else if (m_fUnk18 <= 0.0f) {
                    ((ANTWorldEntity *)m_pEntity)->Unk7F084810(0x88, -1.0f);
                    TVector4 vDirection = ((ANTWorldEntity *)m_pEntity)->Unk7F084050();
                    Unk7F198024(vDirection, TTRUE);
                    m_fUnk18 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk48;
                }
            }
        }

        if (m_bUnk1C == 1) {
            if (!(m_fUnk20 <= 0.0f)) {
                m_fUnk20 -= a_fDeltaTime;
                AGndMotorComponent *pMotor = ((ANTWorldEntity *)m_pEntity)->FindComponent<AGndMotorComponent>();
                if (pMotor->m_iUnk16C != 0) {
                    TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.1f, 0.5f);
                    m_bUnk1C = TFALSE;
                    m_fUnk20 = -1.0f;
                }
            }
            else {
                m_bUnk1C = TFALSE;
            }
        }
    }

    TINT iState = ((APlayerEntity *)m_pEntity)->Unk7F084624();
    if (iState == 0x87 || iState == 0x88) {
        if (!(m_fUnk28 > 0.0f)) {
            Unk7F19839C();
            m_fUnk28 = 1.0f / TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk20;
        }
        else {
            m_fUnk28 = 0.0f;
        }
        Unk7F198BD0(a_fDeltaTime);
    }
}

void AWeaponQuarterBackGear::Unk7F198024(const TVector4 &a_rDirection, TBOOL a_bUnk)
{
    m_bUnk1C = TTRUE;
    m_fUnk20 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk48;
    TVector4 vDirection = a_rDirection;
    vDirection.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk20);
    Unk7F18BA1C();
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk7F0BB154(vDirection,
        TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk48, -15.0f);
    ((APlayerEntity *)m_pEntity)->m_fUnk15C = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk20;
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk13(TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk40);
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk20(TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk44);

    if (a_bUnk == 1) {
        TUnk8019599CInner *pData = TUnk8019599C::ms_pSingleton->m_pUnk20;
        m_fUnk48 += pData->m_fUnk48 * (TFLOAT)TUnk80195C40::ms_pSingleton->Unk7F1965B0(Unk7F18BA04(), 1);
        if (!(m_fUnk48 < 1.0f)) {
            ((APlayerEntity *)m_pEntity)->Unk7F0A0190(-(TINT)m_fUnk48);
            m_fUnk48 = 0.0f;
        }
    }
    else {
        ((APlayerEntity *)m_pEntity)->Unk7F0A0190(-TUnk80195C40::ms_pSingleton->Unk7F1965B0(Unk7F18BA04(), 0));
    }
    Unk7F19839C();
}

void AWeaponQuarterBackGear::Unk7F198244()
{
    m_bUnk14 = TTRUE;
    if (m_fUnk18 == 0.0f)
        m_fUnk18 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk48;
}

void AWeaponQuarterBackGear::Unk7F198274()
{
    m_fUnk10 = 0.0f;
    m_fUnk18 = 0.0f;
    m_fUnk48 = 0.0f;
    Unk7F1982EC();
    Unk7F18BA1C();
    ((AGndMotorComponent *)((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor)->Unk7F0BABB4();
}

void AWeaponQuarterBackGear::Unk7F1982EC()
{
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk26();
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk20(TUnk8019599C::ms_pSingleton->m_pUnk30->m_fUnk04);
    ((APlayerEntity *)m_pEntity)->m_fUnk15C = m_fUnk2C;
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk43(1);
    m_bUnk14 = TFALSE;
    m_bUnk1C = TFALSE;
}

void AWeaponQuarterBackGear::Unk7F19839C()
{
    ANTWorldEntity *pTarget = ((APlayerEntity *)m_pEntity)->Unk7F0A0CE8(1, 0);
    if (pTarget != TNULL) {
        TFLOAT fLimit = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk1C;
        TVector4 vDelta;
        vDelta.x = pTarget->m_vTranslation.x - ((APlayerEntity *)m_pEntity)->m_vTranslation.x;
        vDelta.y = pTarget->m_vTranslation.y - ((APlayerEntity *)m_pEntity)->m_vTranslation.y;
        vDelta.z = pTarget->m_vTranslation.z - ((APlayerEntity *)m_pEntity)->m_vTranslation.z;
        vDelta.w = pTarget->m_vTranslation.w;
        TVector4 vDirection = vDelta;
        vDirection.NormaliseXZ();
        TVector4 vForward = ((APlayerEntity *)m_pEntity)->Unk7F084050();
        if (!(vForward.GetAngleBetweenVector(vDirection) > fLimit)) {
            TINT iType = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0xB), 0xB);
            if (m_bUnk14 == 1) {
                switch (iType) {
                case 1:
                    pTarget->Unk7F084650(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xC, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                case 2:
                    pTarget->Unk7F084650(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xD, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                default:
                    pTarget->Unk7F084650(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xB, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                }
            }
            else {
                switch (iType) {
                case 1:
                    pTarget->Unk7F084650(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         9, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                case 2:
                    pTarget->Unk7F084650(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         0xA, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                default:
                    pTarget->Unk7F084650(m_pEntity ? static_cast<TObject *>((APlayerEntity *)m_pEntity) : TNULL,
                                         8, &((APlayerEntity *)m_pEntity)->m_vTranslation);
                    break;
                }
            }
            Unk7F18B8E0(1, 2, 2);
        }
    }
}

void AWeaponQuarterBackGear::Unk7F198640(TINT a_iUnk)
{
    m_iUnk24 = a_iUnk;
    Unk7F18B490(a_iUnk);
    Unk7F1986A4(a_iUnk);
    if (a_iUnk == 0)
        Unk7F198274();
}

void AWeaponQuarterBackGear::Unk7F1986A4(TINT a_iUnk)
{
    AAnimatableObject *pAnim = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0;
    if (a_iUnk == 1) {
        pAnim->PlayAnimation(lbl_801971D4);
        return;
    }
    if (pAnim->Unk7F020E64(lbl_801971D4))
        pAnim->Unk7F020DF4(lbl_801971D4);
}

void AWeaponQuarterBackGear::Unk7F198708()
{
    TMatrix44 mBone, mLocal, mResult, mMiddle, mOut;

    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef();
        ref->Unk7F05C214(m_iUnk34, mBone);
    }
    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef();
        ref->m_pUnk04->GetLocalMatrixImp(mLocal);
    }
    mResult.Multiply(mLocal, mBone);
    mMiddle = mResult;
    mOut = mMiddle;
    m_pUnk30->Unk7F05BBDC(mOut);

    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef();
        ref->Unk7F05C214(m_iUnk38, mBone);
    }
    {
        TRef<AModelInstance> ref = ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelRef();
        ref->m_pUnk04->GetLocalMatrixImp(mLocal);
    }
    mResult.Multiply(mLocal, mBone);
    mMiddle = mResult;
    mOut = mMiddle;
    m_pUnk04->Unk7F05BBDC(mOut);
}

void AWeaponQuarterBackGear::Unk7F198BD0(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk44 < 0.0f)) {
        m_fUnk44 -= a_fDeltaTime;
    } else {
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F44,
            ((ANTWorldEntity *)m_pEntity)->m_vTranslation, TVector4::VEC_NEGY, TTRUE);
        m_fUnk44 = 0.1f;
    }
}

TBOOL AWeaponQuarterBackGear::Unk7F198C40()
{
    if (m_pEntity != TNULL && ((APlayerEntity *)m_pEntity)->m_iUnk174 == 2) {
        TBOOL bUnk = TFALSE;
        if (((APlayerEntity *)m_pEntity)->m_iUnk2F8 != 0 ||
            ((APlayerEntity *)m_pEntity)->m_iUnk2E8 != 0 || lbl_80195A0C != 0)
            bUnk = TTRUE;
        if (bUnk == TFALSE) {
            TBOOL bResult = ((APlayerEntity *)m_pEntity)->m_iUnk2E4 + ((APlayerEntity *)m_pEntity)->m_iUnk2F4 <= 0;
            return !bResult;
        }
    }
    return TTRUE;
}

void AWeaponQuarterBackGear::Unk7F198CB8()
{
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk37(1);
}

void AWeaponQuarterBackGear::Unk7F18BA1C()
{
    ((APlayerEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk37(0);
}

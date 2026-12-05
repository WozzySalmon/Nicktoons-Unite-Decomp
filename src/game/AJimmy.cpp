// Unit 0x7F0958F0-0x7F09A928: the four-entry holder embedded in the
// characters (include/game/TUnk7F0958F0.h) and AJimmy (include/game/AJimmy.h).
// The holder's seven functions are decompiled; AJimmy's functions and the
// static initialiser with its pooled animation names are still the original's
// code (the unit stays NonMatching, see notes.md).
#include <new>
#include "game/TUnk7F0958F0.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "game/AJimmy.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F02496C.h"
#include "game/AConsoleVar.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019599C.h"
#include "game/AWeaponQuarterBackGear.h"
#include "game/AWeapon.h"
#include "game/AShield.h"
#include "game/TUnk7F1E5D34.h"
#include "game/TUnk7F1E6BEC.h"
#include "toshi/TPString8Static.h"
#include "game/AWeaponAirBlaster.h"
#include "game/AWeaponShrinkGun.h"
#include "game/AWeaponFlareGun.h"
#include "game/AShieldJimmy.h"
#include "game/AJimmyBehaviour.h"
#include "game/AJimmySchedule.h"
#include "game/AModelInstance.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APlayerInputComponent.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F074AB4.h"
#include "game/AActorComponent.h"
#include "game/ASSeqController.h"
#include "game/TUnk80195718.h"
#include "game/TUnk7F02496C.h"
#include "game/TUnk7F1DDAA8.h"
#include "game/TUnk7F2A7624.h"

extern TINT lbl_80195920 __asm__("lbl_80195920");
extern TPString8 lbl_80196BC8 __asm__("lbl_80196BC8"); // "BlasterAttach"
extern TPString8 lbl_80196BCC __asm__("lbl_80196BCC"); // "BlasterDetach"
extern TPString8 lbl_80196C54 __asm__("lbl_80196C54"); // "FireBlaster"
extern TPString8 lbl_801970C0 __asm__("lbl_801970C0");
extern TPString8 lbl_801970C8 __asm__("lbl_801970C8");
extern TPString8 lbl_801970F8 __asm__("lbl_801970F8");
extern TPString8 lbl_80196F48 __asm__("lbl_80196F48");
extern TPString8 lbl_801970CC __asm__("lbl_801970CC"); // "jumpDown"
extern TPString8 lbl_801970D4 __asm__("lbl_801970D4"); // "jumpDown_STATIC"
extern TPString8 lbl_801970D8 __asm__("lbl_801970D8"); // "jumpEnd"
extern TPString8 lbl_801970E0 __asm__("lbl_801970E0"); // "jumpEnd_STATIC"
extern TPString8 lbl_801970E4 __asm__("lbl_801970E4"); // "jumpStart"
extern TPString8 lbl_801970E8 __asm__("lbl_801970E8"); // "jumpStart_STATIC"
extern TPString8 lbl_801970EC __asm__("lbl_801970EC"); // "jumpUp"
extern TPString8 lbl_801970F4 __asm__("lbl_801970F4"); // "jumpUp_STATIC"
TBOOL Unk7F074A60(TINT a_iIndex);

// ---------------------------------------------------------------------------
// The four-entry holder. Its vtable has one slot, a destructor.
// ---------------------------------------------------------------------------

TUnk7F0958F0::TUnk7F0958F0()
{
    Entry *pEntry = m_aEntries;
    for (TINT i = 0; i < 4; i++, pEntry++) {
        pEntry->m_vUnk00 = TVector4::VEC_ZERO;
        pEntry->m_fUnk10 = 0.0f;
        pEntry->m_iUnk14 = 0;
    }

    TVector4 vDirection = TVector4::VEC_POSX;
    TFLOAT fAngle = lbl_801984C8 * 0.33333334f;
    for (Entry *pSet = m_aEntries; pSet <= &m_aEntries[3]; pSet++) {
        TVector4 vOut;
        vOut.Multiply(vDirection, 1.0f);
        pSet->m_vUnk00 = vOut;
        vDirection.RotateY(fAngle);
        vDirection.Normalise();
    }
}

TUnk7F0958F0::~TUnk7F0958F0()
{
}

TINT TUnk7F0958F0::Unk7F095A74(TVector4 *a_pOut, TINT a_iIndex, TINT a_iState, TFLOAT a_fValue)
{
    Entry *pEntry = &m_aEntries[a_iIndex];
    TINT iResult;
    if (pEntry->m_fUnk10 <= 0.0f || a_iState == pEntry->m_iUnk14) {
        pEntry->m_fUnk10 = a_fValue;
        iResult = a_iIndex;
    } else {
        pEntry = m_aEntries;
        iResult = 0;
        for (TINT i = 4; i != 0; i--, pEntry++, iResult++) {
            if (pEntry->m_fUnk10 <= 0.0f)
                break;
        }
        if (iResult == 4)
            return -1;
        pEntry->m_fUnk10 = a_fValue;
    }
    pEntry->m_iUnk14 = a_iState;
    *a_pOut = pEntry->m_vUnk00;
    return iResult;
}

TUnk7F0958F0::Entry *TUnk7F0958F0::Unk7F095B20(TINT a_iIndex)
{
    return &m_aEntries[a_iIndex];
}

void TUnk7F0958F0::Unk7F095B2C(TFLOAT a_fValue)
{
    Entry *pEntry = m_aEntries;
    for (TINT i = 0; i < 4; i++, pEntry++) {
        if (pEntry->m_fUnk10 <= 0.0f)
            continue;
        TFLOAT fValue = pEntry->m_fUnk10 - a_fValue;
        pEntry->m_fUnk10 = fValue;
        if (fValue > 0.0f)
            continue;
        pEntry->m_iUnk14 = 0;
    }
}

TINT TUnk7F0958F0::Unk7F095B70()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        if (!(m_aEntries[i].m_fUnk10 <= 0.0f))
            iCount++;
    }
    return iCount;
}

void TUnk7F0958F0::Unk7F095BAC(TINT a_iState)
{
    Entry *pEntry = m_aEntries;
    for (TINT i = 0; i < 4; i++, pEntry++) {
        if (pEntry->m_iUnk14 != a_iState)
            continue;
        pEntry->m_iUnk14 = 0;
        pEntry->m_fUnk10 = 0.0f;
    }
}

TDEFINE_CLASS(AJimmy, APlayerEntity, 0x10000, 16);

TPString8Static g_strAirBlastCharging = "airBlast_CHARGING";
TPString8Static g_strAirBlastCharged = "airBlast_CHARGED";
TPString8Static g_strAirBlastFireCharged = "airBlast_FIRE_CHARGED";
TPString8Static g_strAirBlastFire = "airBlast_FIRE";
TPString8Static g_strQBackFire01 = "qBack_FIRE01";
TPString8Static g_strQBackFire02 = "qBack_FIRE02";
TPString8Static g_strQBackCharging = "qBack_CHARGING";
TPString8Static g_strAllowSmash = "allowSmash";
TPString8Static g_strShrinkerOverload = "shrinker_OVERLOAD";
TPString8Static g_strShrinkerCharging = "shrinker_CHARGING";
TPString8Static g_strShrinkerCharged = "shrinker_CHARGED";
TPString8Static g_strShrinkerFire = "shrinker_FIRE";
TPString8Static g_strShrinkerFireLp = "shrinker_FIRE_lp";
TPString8Static g_strJumpAttackApexJimmy = "jumpAttack_Apex";
TPString8Static g_strJumpAttackDownJimmy = "jumpAttack_Down";
TPString8Static g_strJumpAttackEndJimmy = "jumpAttack_End";
TPString8Static g_strFlareGunCharged = "flareGun_CHARGED";
TPString8Static g_strFlareGunCharging = "flareGun_CHARGING";
TPString8Static g_strFlareGunFire = "flareGun_FIRE";
TPString8Static g_strFlareFire = "FlareFire";
TPString8Static g_strEndAirBlower = "EndAirBlower";
TPString8Static g_strBlasterRun = "Blaster_Run";
TPString8Static g_strBlasterWalk = "Blaster_Walk";
TPString8Static g_strBlasterIdle = "Blaster_Idle";
TPString8Static g_strBlasterStatJumpUp = "Blaster_Stat_Jump_Up";
TPString8Static g_strBlasterStatJumpDown = "Blaster_Stat_Jump_Down";
TPString8Static g_strBlasterStatJumpLand = "Blaster_Stat_Jump_Land";
TPString8Static g_strBlasterRunJumpUp = "Blaster_Run_Jump_Up";
TPString8Static g_strBlasterRunJumpDown = "Blaster_Run_Jump_Down";
TPString8Static g_strBlasterRunJumpLand = "Blaster_Run_Jump_Land";
TPString8Static g_strBlasterSkid = "Blaster_Skid";
TPString8Static g_strBlasterSkidTurn = "Blaster_Skid_Turn";
TPString8Static g_strFlareGunRun = "FlareGun_Run";
TPString8Static g_strFlareGunWalk = "FlareGun_Walk";
TPString8Static g_strFlareGunIdle = "FlareGun_Idle";
TPString8Static g_strFlareGunRunJumpUp = "FlareGun_Run_Jump_Up";
TPString8Static g_strFlareGunStatJumpUp = "FlareGun_Stat_Jump_Up";
TPString8Static g_strFlareGunStatJumpDown = "FlareGun_Stat_Jump_Down";
TPString8Static g_strFlareGunStatJumpLand = "FlareGun_Stat_Jump_Land";
TPString8Static g_strFlareGunRunJumpDown = "FlareGun_Run_Jump_Down";
TPString8Static g_strFlareGunRunJumpLand = "FlareGun_Run_Jump_Land";
TPString8Static g_strFlareGunSkid = "FlareGun_Skid";
TPString8Static g_strFlareGunSkidTurn = "FlareGun_Skid_Turn";
TPString8Static g_strAmusingAb01 = "amusing_AB01";
TPString8Static g_strAmusingFg01 = "amusing_FG01";
TPString8Static g_strSkid = "skid";


// ---------------------------------------------------------------------------
// AJimmy
// ---------------------------------------------------------------------------

AJimmy::AJimmy()
    : APlayerEntity(0, lbl_80195920 ? lbl_801970C8 : lbl_801970C0)
    , m_iUnk540(-1)
    , m_iUnk544(-1)
    , m_pUnk550(TNULL)
    , m_fUnk55C(0.0f)
    , m_iUnk560(0)
    , m_fUnk564(0.0f)
{
    m_iUnk17C = TUnk8019599C::ms_pSingleton->m_pUnk00->m_iUnk00;
    m_iUnk180 = m_iUnk17C;
    Unk7F079494();
    Unk7F0794EC();
    Unk7F079564();
    Unk7F082720();
    AJimmy::Unk7F09FC4C(0);
    {
        TVector4 vColour(0.15f, 0.6f, 0.15f, 1.0f);
        ANTCharEntity::Unk7F082B04(vColour);
    }
    Unk7F0827A0();
    m_pUnk548 = new AWeaponAirBlaster;
    m_pUnk548->Unk7F18BA14(this);
    m_pUnk550 = new AWeaponShrinkGun;
    m_pUnk550->Unk7F18BA14(this);
    m_pUnk54C = new AWeaponFlareGun;
    m_pUnk54C->Unk7F18BA14(this);
    m_pUnk554 = new AWeaponQuarterBackGear;
    m_pUnk554->Unk7F18BA14(this);
    m_iUnk540 = m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8("ch_r_locator"));
    m_iUnk544 = m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8("c_head"));
    m_pUnk3B0 = new TUnk7F1E6BEC(this, 0x28, &lbl_801970F8, &lbl_80196F48, -0xB1, 1.0f);
    m_pUnk3B4 = new TUnk7F1E5D34(this, -0.6f);
    m_pUnk3A8 = new AShieldJimmy(this, 1.0f);
    AJimmy::Unk7F0803DC(0);
    TUnk80195C40::ms_pSingleton->Unk7F19526C(0);
    AJimmy::Unk7F08461C(1);
    m_pAnimD0->GetModelRef()->Unk7F05D948(ANTWorldEntity::Unk7F083E9C, this);
    m_strUnk8 = "jimmy";
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);
    m_iUnk3BC = -1;
    m_iUnk3CC = 0x82;
    m_iUnk3D0 = 0x8B;
}

void *AJimmy::Unk7F079730()
{
    AJimmyBehaviour *pBehaviour = (AJimmyBehaviour *)AJimmyBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(static_cast<TObject *>(pBehaviour));
    return pBehaviour;
}

void AJimmy::Unk7F0797A4()
{
    AJimmySchedule *pSchedule = (AJimmySchedule *)AJimmySchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(static_cast<TObject *>(pSchedule));
}

AJimmy::~AJimmy()
{
    if (m_pUnk3A8)
        delete m_pUnk3A8;
    if (m_pUnk3B4)
        delete m_pUnk3B4;
    if (m_pUnk3B0)
        delete m_pUnk3B0;
    if (m_pUnk548)
        delete m_pUnk548;
    if (m_pUnk550)
        delete m_pUnk550;
    if (m_pUnk54C)
        delete m_pUnk54C;
    if (m_pUnk554)
        delete m_pUnk554;
}

// Per-frame update (slot 11): updates the weapons and runs Jimmy's timers.
void AJimmy::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (Unk7F0803D4() && m_iUnk174 != 2)
        Unk7F07B1D0();
    APlayerEntity::Unk7F082B5C(a_fDeltaTime);
    m_pUnk548->Unk7F18BA0C(a_fDeltaTime);
    m_pUnk550->Unk7F18BA0C(a_fDeltaTime);
    m_pUnk54C->Unk7F18BA0C(a_fDeltaTime);
    m_pUnk554->Unk7F18BA0C(a_fDeltaTime);
    TUnk7F1DDAA8 &rAim = m_pUnk550->m_aUnk10[0];
    if (rAim.IsAiming() && rAim.m_pUnk40) {
        TVector4 vTarget;
        m_pUnk550->Unk7F19AFD8(vTarget);
        m_oComponents.m_pMotor->Unk25(vTarget);
    }
    if (!(m_fUnk55C <= 0.0f)) {
        m_fUnk55C -= a_fDeltaTime;
        if (!(m_fUnk55C > 0.0f)) {
            m_pUnk550->Unk7F19AF24();
            Unk7F084810(7, -1.0f);
            m_oComponents.m_pMotor->Unk26();
            m_oComponents.m_pMotor->Unk7F0BB174(0);
            m_oComponents.m_pMotor->Unk43(0);
        }
    }
    if (Unk7F084624() == 0x89)
        m_oComponents.m_pMotor->Unk37(1);
    if (m_pUnk554 && m_pUnk554->m_bUnk14 == TTRUE && !m_pUnk554->Unk7F198C40())
        Unk7F099AB4(0);
    if (!(m_fUnk564 <= 0.0f)) {
        m_fUnk564 -= a_fDeltaTime;
        if (!(m_fUnk564 > 0.0f)) {
            m_fUnk564 = 0.0f;
            Unk7F0803DC(m_iUnk558);
        }
    }
}

static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 oResult;
    oResult.Multiply(a_rcLeft, a_rcRight);
    return oResult;
}

// Moves the weapon in use to Jimmy's hand ("ch_r_locator"), and the flare
// gun's goggles to his head ("c_head").
void AJimmy::Unk7F0967D4()
{
    if (m_pUnk444 == TNULL)
        return;
    TMatrix44 oHand;
    TMatrix44 oLocal;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C214(m_iUnk540, oHand);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->m_pUnk04->GetLocalMatrixImp(oLocal);
    }
    oMatrix = Multiply(oLocal, oHand);
    m_pUnk444->Unk7F18B468()->Unk7F05BBDC(oMatrix);
    if (m_iUnk174 == 3) {
        AModelInstance *pGoggles = m_pUnk54C->m_pUnk18;
        TMatrix44 oHead;
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05C214(m_iUnk544, oHead);
        }
        oMatrix = Multiply(oLocal, oHead);
        pGoggles->Unk7F05BBDC(oMatrix);
    }
}

// Animation breakpoints (slot 138): attaching, detaching and firing the
// weapons.
void AJimmy::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    TBOOL bHandled = TFALSE;

    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == lbl_80196BC8) {
            Unk7F0967D4();
            bHandled = TTRUE;
        } else if (pFrame->m_strName == lbl_80196BCC) {
            bHandled = TTRUE;
            Unk7F0803DC(-1);
        } else if (pFrame->m_strName == lbl_80196C54) {
            if (m_pUnk548 == m_pUnk444) {
                TMatrix44 oMatrix;
                TVector4 vPos;
                {
                    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
                    oModel->Unk7F05C25C(m_iUnk540, oMatrix);
                }
                oMatrix.GetTranslation(vPos);
                TVector4 vDirection;
                Unk7F0A58D0(vDirection, this, vPos);
                bHandled = TTRUE;
                m_pUnk548->Unk7F18C500(&vDirection);
            }
        } else if (g_strFlareFire.m_oString == pFrame->m_strName) {
            if (m_pUnk54C == m_pUnk444) {
                TVector4 vPos;
                TMatrix44 oMatrix;
                TINT iNozzle = m_pUnk54C->Unk7F18B468()->Unk7F05C1C0(TString8("nozzle"));
                m_pUnk444->Unk7F18B468()->Unk7F05C25C(iNozzle, oMatrix);
                oMatrix.GetTranslation(vPos);
                TVector4 vDirection;
                Unk7F0A58D0(vDirection, this, vPos);
                if (m_pUnk16C == TNULL) {
                    m_pUnk54C->Unk7F18F8D0(vDirection, TNULL);
                } else {
                    TVector4 vTarget = m_pUnk16C->m_vTranslation;
                    m_pUnk54C->Unk7F18F8D0(vDirection, &vTarget);
                }
                m_pUnk54C->m_iUnk10 = 0;
                bHandled = TTRUE;
            }
        } else if (g_strEndAirBlower.m_oString == pFrame->m_strName) {
            m_iUnk31C = 0;
            bHandled = TTRUE;
            m_oComponents.m_pMotor->Unk13(m_fUnk15C * m_fUnk160 + m_fUnk15C);
            Unk7F09C758();
        }
    }

    if (!bHandled)
        APlayerEntity::Unk7F080534(a_pBreakpoint, a_pUnk);
}

// Animation ends (slot 140): the jump landings and the weapons' charge and
// fire animations. a_pBreakpoint is the animated object.
void AJimmy::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TBOOL bHandled = TTRUE;

    if (Unk7F084624() == 0x17) {
        if (pFrame->m_strName == lbl_801970E0) {
            Unk7F079918(1);
            TUnk7F02496C *pAnim = m_pAnimD0->m_oUnk18.Unk7F024BC8();
            if (pAnim != TNULL) {
                pAnim->Unk7F024750(1.0f);
                Unk7F098798(2, 1.0f);
                pAnim->m_pSkeleton->UpdateState();
            }
        } else if (pFrame->m_strName == lbl_801970D8) {
            Unk7F084810(1, -1.0f);
            TUnk7F02496C *pAnim = m_pAnimD0->m_oUnk18.Unk7F024BC8();
            if (pAnim != TNULL) {
                pAnim->Unk7F024750(1.0f);
                Unk7F098798(1, 1.0f);
                pAnim->m_pSkeleton->UpdateState();
            }
        }
    } else {
        bHandled = TFALSE;
    }

    if (pFrame->m_strName == g_strAirBlastCharging.m_oString) {
        if (m_iUnk380 == 0) {
            m_iUnk31C = 1;
            m_pAnimD0->PlayAnimation(g_strAirBlastFire.m_oString);
        } else {
            Unk7F097B4C();
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strAirBlastFire.m_oString) {
        TINT iState = Unk7F084624();
        if (iState == 2)
            Unk7F098798(2, 1.0f);
        else
            Unk7F098798(iState, -1.0f);
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strAirBlastFireCharged.m_oString) {
        bHandled = TTRUE;
        Unk7F098798(Unk7F084624(), -1.0f);
    } else if (pFrame->m_strName == g_strQBackFire01.m_oString || pFrame->m_strName == g_strQBackFire02.m_oString) {
        if (m_pUnk554->m_bUnk14 == TTRUE) {
            bHandled = TTRUE;
            m_pAnimD0->PlayAnimation(g_strQBackFire02.m_oString);
        } else {
            Unk7F099AB4(0);
            bHandled = TTRUE;
        }
    } else if (pFrame->m_strName == g_strQBackCharging.m_oString) {
        if (m_iUnk380 == 0) {
            if (m_iUnk560 == 0) {
                m_iUnk31C = 1;
                m_pUnk554->Unk7F18BA1C();
                m_pAnimD0->PlayAnimation(g_strQBackFire01.m_oString);
                Unk7F084810(0x87, -1.0f);
                m_oComponents.m_pMotor->Unk43(0);
                m_pUnk16C = Unk7F0A0CE8(1, 0);
                TVector4 vDirection;
                Unk7F0A58D0(vDirection, this, m_vTranslation);
                vDirection.NormaliseXZ();
                m_pUnk554->Unk7F198024(vDirection, TFALSE);
                Unk7F085164(vDirection);
                Unk7F0804B0(0);
                m_iUnk560 = 1;
            }
        } else {
            Unk7F097B4C();
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strShrinkerFire.m_oString) {
        if (m_pUnk16C != TNULL) {
            // The shrink gun ignores the vector.
            m_pUnk550->Unk7F18BA10(*(const TVector4 *)TNULL, TFALSE);
            m_iUnk388 = 0;
            m_pUnk16C = TNULL;
        }
        bHandled = TTRUE;
        m_pAnimD0->PlayAnimation(g_strShrinkerFireLp.m_oString);
    } else if (pFrame->m_strName == g_strShrinkerFireLp.m_oString) {
        m_iUnk31C = 0;
        bHandled = TTRUE;
        m_oComponents.m_pMotor->Unk13(m_fUnk15C * m_fUnk160 + m_fUnk15C);
        Unk7F0803DC(m_iUnk558);
        Unk7F0A3240();
        Unk7F09C758();
    } else if (pFrame->m_strName == g_strShrinkerOverload.m_oString) {
        bHandled = TTRUE;
        m_oComponents.m_pMotor->Unk7F0BB174(1);
        m_oComponents.m_pMotor->Unk43(1);
        m_iUnk31C = 0;
        Unk7F079918(1);
        Unk7F0803DC(m_iUnk558);
    } else if (pFrame->m_strName == g_strShrinkerCharging.m_oString) {
        if (m_iUnk380 == 0 && m_pUnk16C != TNULL) {
            m_iUnk31C = 1;
            m_pAnimD0->PlayAnimation(g_strShrinkerFire.m_oString);
            m_iUnk388 = 1;
            Unk7F084810(0x84, -1.0f);
            m_oComponents.m_pMotor->Unk26();
            m_oComponents.m_pMotor->Unk7F0BB174(0);
            m_oComponents.m_pMotor->Unk43(0);
        } else if (FindComponent<APlayerInputComponent>()->m_iUnk4C == 1) {
            Unk7F097B4C();
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strShrinkerCharged.m_oString) {
        if (!((AAnimatableObject *)a_pBreakpoint)->Unk7F020E64(g_strShrinkerOverload.m_oString) && m_pUnk16C != TNULL) {
            m_iUnk31C = 1;
            m_pAnimD0->PlayAnimation(g_strShrinkerFire.m_oString);
            m_iUnk388 = 1;
            m_fUnk55C = 0.0f;
            Unk7F084810(0x84, -1.0f);
            m_oComponents.m_pMotor->Unk26();
            m_oComponents.m_pMotor->Unk7F0BB174(0);
            m_oComponents.m_pMotor->Unk43(0);
        }
        bHandled = TTRUE;
    } else if (pFrame->m_strName == g_strAirBlastCharged.m_oString) {
        if (m_iUnk31C == 2) {
            m_iUnk31C = 1;
            m_pAnimD0->PlayAnimation(g_strAirBlastFireCharged.m_oString);
        }
    } else if (g_strFlareGunCharged.m_oString == pFrame->m_strName) {
        if (m_iUnk31C == 2) {
            m_iUnk31C = 1;
            m_pAnimD0->PlayAnimation(g_strFlareGunFire.m_oString);
        }
        bHandled = TTRUE;
    } else if (g_strFlareGunCharging.m_oString == pFrame->m_strName) {
        if (m_iUnk380 == 0) {
            m_iUnk31C = 1;
            m_pAnimD0->PlayAnimation(g_strFlareGunFire.m_oString);
        } else {
            Unk7F097B4C();
        }
        bHandled = TTRUE;
    } else if (g_strFlareGunFire.m_oString == pFrame->m_strName) {
        m_iUnk31C = 0;
        Unk7F084810(2, -1.0f);
        bHandled = TTRUE;
        Unk7F09C758();
        Unk7F098798(Unk7F084624(), -1.0f);
    } else if (g_strAmusingAb01.m_oString == pFrame->m_strName) {
        m_iUnk524 = 0;
        bHandled = TTRUE;
        Unk7F098798(Unk7F084624(), 1.0f);
    } else if (g_strAmusingFg01.m_oString == pFrame->m_strName) {
        m_iUnk524 = 0;
        bHandled = TTRUE;
        Unk7F098798(Unk7F084624(), 1.0f);
    }

    if (!bHandled)
        APlayerEntity::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}

void AJimmy::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    APlayerEntity::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
}

TFLOAT AJimmy::Unk7F082CE0()
{
    return 0.7f;
}

void AJimmy::Unk7F079990(TFLOAT a_fDeltaTime)
{
    if (m_iUnk31C != 2) {
        ANTCharEntity::Unk7F079990(a_fDeltaTime);
    }
}

TFLOAT AJimmy::Unk158()
{
    return TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk170;
}

void AJimmy::Unk7F0A7654()
{
    ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iUnk3C8);
}

const TCHAR *AJimmy::Unk195()
{
    return "Jimmy";
}

void AJimmy::Unk7F098768()
{
    if (m_pUnk554 != TNULL) {
        m_pUnk554->Unk7F1986A4(1);
    }
}

AConsoleVar cvJimmyRunspeed("jimmy_runspeed", 3.0f) __asm__("lbl_801273A4");

TINT AJimmy::Unk7F07EB70(TINT a_iState)
{
    switch (a_iState) {
    case 0x85:
    case 0x86:
        return 0x28;
    default:
        return -1;
    }
}

TBOOL AJimmy::Unk7F09C768(TINT a_iUnk)
{
    if (m_iUnk174 == 1) {
        ANTWorldEntity *pOther = (ANTWorldEntity *)a_iUnk;
        if (pOther == TNULL)
            return TFALSE;
        return pOther->Unk7F084664();
    }
    return APlayerEntity::Unk7F09C768(a_iUnk);
}

void AJimmy::Unk7F08461C(TINT a_iUnk)
{
    APlayerEntity::Unk7F08461C(a_iUnk);
    if (m_oComponents.m_pUnk14->m_iUnk10 == 0)
        Unk7F0A76EC(a_iUnk);
}

void AJimmy::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    APlayerEntity::Unk7F083414(a_pUnk, a_iCount);
    m_pUnk548->Unk7F18CCB4();
    m_pUnk550->Unk7F19B168();
}

TBOOL AJimmy::Unk7F07EA70()
{
    if (m_iUnk174 == 2)
        return TFALSE;
    return ANTCharEntity::Unk7F07EA70();
}

TBOOL AJimmy::Unk7F0804A0()
{
    if (Unk7F084624() != 0x87)
        return TTRUE;
    return TFALSE;
}

TINT AJimmy::Unk7F0A771C()
{
    if (m_iUnk174 == 0 || m_iUnk174 == 3)
        return 1;
    return 0;
}

TBOOL AJimmy::Unk7F0A56A8()
{
    TBOOL bResult = TFALSE;
    if (m_iUnk174 != 1 && APlayerEntity::Unk7F0A56A8())
        bResult = TTRUE;
    return bResult;
}

void AJimmy::Unk7F0A7704()
{
    ASoundManager::ms_pSingleton->Unk7F03CE84(0xAE, m_vTranslation.AsVector3(), -1.0f);
}

TFLOAT AJimmy::Unk7F0804F8()
{
    if (m_iUnk174 == 2 && Unk7F084624() == 0x88 && m_pUnk554->m_bUnk14)
        return 3.12f;
    return 0.05f;
}

TINT AJimmy::Unk7F099D9C()
{
    TUnk80195C40 *pCounters = TUnk80195C40::ms_pSingleton;
    return pCounters->Unk7F19620C(TUnk80195C40::Unk7F196500(9), 9);
}

void AJimmy::Unk7F0A76EC(TINT a_iUnk)
{
    if (m_pUnk444 != TNULL) {
        if (m_iUnk174 == 2)
            m_pUnk444->Unk7F18B490(m_pAnimD0->GetModelInstance()->m_uiUnk14 & 1);
        else
            m_pUnk444->Unk7F18B490(a_iUnk);
    }
}

TINT AJimmy::Unk7F0A76FC(ANTWorldEntity *a_pOther)
{
    if (a_pOther != TNULL && m_iUnk174 == 1) {
        TINT iResult = 0;
        if (a_pOther->Unk7F084664())
            iResult = a_pOther->Unk7F084674() == 0;
        return iResult;
    }
    return 0;
}

TBOOL AJimmy::Unk7F09C7FC()
{
    TBOOL bReady = TTRUE;
    if (m_pUnk554 != TNULL && m_iUnk174 == 2)
        bReady = m_pUnk554->Unk7F198C40();
    TBOOL bResult = TFALSE;
    if (bReady && APlayerEntity::Unk7F09C7FC())
        bResult = TTRUE;
    return bResult;
}

void AJimmy::Unk7F084690()
{
    m_pAnimD0->KillAllAnimations();
    Unk7F098798(Unk7F084624(), -1.0f);
    m_iUnk31C = 0;
    m_iUnk380 = 0;
    m_fUnk384 = 0.0f;
    m_fUnk55C = 0.0f;
    if (m_iUnk174 == 1)
        Unk7F0803DC(m_iUnk558);
    APlayerEntity::Unk7F084690();
}

void AJimmy::Unk7F084708()
{
    Unk7F0967D4();
    if (m_iUnk174 == 2 || m_iUnk558 == 2)
        m_pUnk554->Unk7F198708();
    APlayerEntity::Unk7F084708();
}

TBOOL AJimmy::Unk7F0A3BDC()
{
    TBOOL bBusy = TFALSE;
    if (m_pUnk554->m_bUnk1C || m_pUnk554->m_bUnk14)
        bBusy = TTRUE;
    TBOOL bResult = TFALSE;
    TBOOL bShrinkGun = m_iUnk174 == 1;
    if (APlayerEntity::Unk7F0A3BDC() && !bBusy)
        bResult = !bShrinkGun;
    return bResult;
}

TINT AJimmy::Unk7F0A7724(TINT a_iUnk)
{
    switch (m_iUnk174) {
    case 0:
        if (a_iUnk == 0) {
            m_pAnimD0->PlayAnimation(g_strAmusingAb01.m_oString);
            Unk7F098320();
            return 1;
        }
        break;
    case 3:
        if (a_iUnk == 0) {
            m_pAnimD0->PlayAnimation(g_strAmusingFg01.m_oString);
            Unk7F098690();
            return 1;
        }
        break;
    }
    return 0;
}

void AJimmy::Unk7F098798(TINT a_iState, TFLOAT a_fTime)
{
    if (ASSeqController::ms_pSingleton->Unk7F23AC40() == 1)
        return;
    switch (m_iUnk174) {
    case 0:
        Unk7F098020(a_iState, a_fTime);
        return;
    case 3:
        Unk7F0983E8(a_iState, a_fTime);
        return;
    case 2:
        Unk7F098768();
        break;
    }
}

void AJimmy::Unk7F098838()
{
    switch (m_iUnk174) {
    case 0:
        Unk7F098320();
        return;
    case 3:
        Unk7F098690();
        return;
    }
}

// Fires the weapon in hand (slot 162): unless it is charged and a_iUnk is
// set, starts its fire animation.
void AJimmy::Unk7F0A76E4(TINT a_iUnk)
{
    switch (m_iUnk174) {
    case 0:
        m_pAnimD0->Unk7F020DF4(g_strAirBlastCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strAirBlastCharged.m_oString);
        if (!Unk7F080388() || a_iUnk == 0) {
            m_iUnk31C = 1;
            Unk7F098320();
            m_pAnimD0->PlayAnimation(g_strAirBlastFire.m_oString);
        }
        break;
    case 1:
        m_pAnimD0->Unk7F020DF4(g_strShrinkerCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strShrinkerCharged.m_oString);
        if (!Unk7F080388() || a_iUnk == 0) {
            m_iUnk31C = 1;
            m_pAnimD0->PlayAnimation(g_strShrinkerFire.m_oString);
            m_iUnk388 = 1;
            Unk7F084810(0x84, -1.0f);
            m_oComponents.m_pMotor->Unk26();
            m_oComponents.m_pMotor->Unk7F0BB174(0);
            m_oComponents.m_pMotor->Unk43(0);
        }
        break;
    case 3:
        m_pAnimD0->Unk7F020DF4(g_strFlareGunCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strFlareGunCharged.m_oString);
        if (!Unk7F080388() || a_iUnk == 0) {
            m_iUnk31C = 1;
            Unk7F098690();
            m_pAnimD0->PlayAnimation(g_strFlareGunFire.m_oString);
        }
        break;
    case 2:
        if (IsEmpty() == TTRUE)
            break;
        m_pAnimD0->Unk7F020DF4(g_strQBackCharging.m_oString);
        if (!Unk7F080388() || a_iUnk == 0) {
            m_iUnk31C = 1;
            m_pUnk554->Unk7F18BA1C();
            m_pAnimD0->PlayAnimation(g_strQBackFire01.m_oString);
            Unk7F084810(0x87, -1.0f);
            m_oComponents.m_pMotor->Unk43(0);
            m_pUnk16C = Unk7F0A0CE8(1, 0);
            TVector4 vDirection;
            Unk7F0A58D0(vDirection, this, m_vTranslation);
            vDirection.NormaliseXZ();
            m_pUnk554->Unk7F198024(vDirection, TFALSE);
            Unk7F085164(vDirection);
            Unk7F0804B0(0);
        }
        break;
    }
}

// The air blaster's move for the state a_iState (unless it fires or
// charges); a_fTime > 0 sets the move's time.
void AJimmy::Unk7F098020(TINT a_iState, TFLOAT a_fTime)
{
    if (m_pAnimD0->Unk7F020E64(g_strAirBlastCharged.m_oString) ||
        m_pAnimD0->Unk7F020E64(g_strAirBlastCharging.m_oString) ||
        m_pAnimD0->Unk7F020E64(g_strAirBlastFire.m_oString) ||
        m_pAnimD0->Unk7F020E64(g_strAirBlastFireCharged.m_oString))
        return;
    TUnk7F02496C *pRef = TNULL;
    TFLOAT fSpeed = m_oComponents.m_pMotor->Unk11();
    switch (a_iState) {
    case 1:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterRun.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strBlasterRun.m_oString);
        break;
    case 0:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterWalk.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strBlasterWalk.m_oString);
        break;
    case 2:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterIdle.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strBlasterIdle.m_oString);
        break;
    case 0x14:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterStatJumpUp.m_oString);
        if (fSpeed >= 0.1f || pRef) {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterRunJumpUp.m_oString);
            if (!pRef)
                pRef = m_pAnimD0->PlayAnimation(g_strBlasterRunJumpUp.m_oString);
        } else {
            pRef = m_pAnimD0->PlayAnimation(g_strBlasterStatJumpUp.m_oString);
        }
        break;
    case 0x16:
        if (!(fSpeed >= 0.1f)) {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterStatJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimD0->PlayAnimation(g_strBlasterStatJumpDown.m_oString);
                if (pRef)
                    pRef->Unk7F0246C8(1.3f);
            }
        } else {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterRunJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimD0->PlayAnimation(g_strBlasterRunJumpDown.m_oString);
                if (pRef)
                    pRef->Unk7F0246C8(1.3f);
            }
        }
        break;
    case 0x17:
        if (!(fSpeed >= 0.1f)) {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterStatJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimD0->PlayAnimation(g_strBlasterStatJumpLand.m_oString);
        } else {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterRunJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimD0->PlayAnimation(g_strBlasterRunJumpLand.m_oString);
        }
        break;
    case 0xF:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterSkid.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strBlasterSkid.m_oString);
        break;
    case 0x10:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strBlasterSkidTurn.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strBlasterSkidTurn.m_oString);
        break;
    }
    if (!(a_fTime <= 0.0f) && pRef)
        pRef->Unk7F024750(a_fTime);
}

void AJimmy::Unk7F098320()
{
    m_pAnimD0->Unk7F020DF4(g_strBlasterRun.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterWalk.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterIdle.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterSkid.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterSkidTurn.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterRunJumpDown.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterRunJumpLand.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterStatJumpUp.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterStatJumpDown.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strBlasterStatJumpLand.m_oString);
}

// The flare gun's move for the state a_iState (unless it fires or charges);
// a_fTime > 0 sets the move's time.
void AJimmy::Unk7F0983E8(TINT a_iState, TFLOAT a_fTime)
{
    if (m_pAnimD0->Unk7F020E64(g_strFlareGunCharged.m_oString) ||
        m_pAnimD0->Unk7F020E64(g_strFlareGunCharging.m_oString) ||
        m_pAnimD0->Unk7F020E64(g_strFlareGunFire.m_oString))
        return;
    TUnk7F02496C *pRef = TNULL;
    TFLOAT fSpeed = m_oComponents.m_pMotor->Unk11();
    switch (a_iState) {
    case 1:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunRun.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strFlareGunRun.m_oString);
        break;
    case 0:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunWalk.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strFlareGunWalk.m_oString);
        break;
    case 2:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunIdle.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strFlareGunIdle.m_oString);
        break;
    case 0x14:
        if (!(fSpeed >= 0.1f)) {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunStatJumpUp.m_oString);
            if (!pRef)
                pRef = m_pAnimD0->PlayAnimation(g_strFlareGunStatJumpUp.m_oString);
        } else {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunRunJumpUp.m_oString);
            if (!pRef)
                pRef = m_pAnimD0->PlayAnimation(g_strFlareGunRunJumpUp.m_oString);
        }
        break;
    case 0x16:
        if (!(fSpeed >= 0.1f)) {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunStatJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimD0->PlayAnimation(g_strFlareGunStatJumpDown.m_oString);
                if (pRef)
                    pRef->Unk7F0246C8(1.3f);
            }
        } else {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunRunJumpDown.m_oString);
            if (!pRef) {
                pRef = m_pAnimD0->PlayAnimation(g_strFlareGunRunJumpDown.m_oString);
                if (pRef)
                    pRef->Unk7F0246C8(1.3f);
            }
        }
        break;
    case 0x17:
        if (!(fSpeed >= 0.1f)) {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunStatJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimD0->PlayAnimation(g_strFlareGunStatJumpLand.m_oString);
        } else {
            pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunRunJumpLand.m_oString);
            if (!pRef)
                pRef = m_pAnimD0->PlayAnimation(g_strFlareGunRunJumpLand.m_oString);
        }
        break;
    case 0xF:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunSkid.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strFlareGunSkid.m_oString);
        break;
    case 0x10:
        pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(g_strFlareGunSkidTurn.m_oString);
        if (!pRef)
            pRef = m_pAnimD0->PlayAnimation(g_strFlareGunSkidTurn.m_oString);
        break;
    }
    if (!(a_fTime <= 0.0f) && pRef)
        pRef->Unk7F024750(a_fTime);
}

void AJimmy::Unk7F098690()
{
    m_pAnimD0->Unk7F020DF4(g_strFlareGunRun.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunWalk.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunIdle.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunSkid.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunSkidTurn.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunRunJumpUp.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunRunJumpDown.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunRunJumpLand.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunStatJumpUp.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunStatJumpDown.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strFlareGunStatJumpLand.m_oString);
}

void AJimmy::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    TINT iState = Unk7F084624();
    if (m_pUnk320 == TNULL && m_iUnk524 == 0 && iState != 0x16 && iState != 0x14 &&
        m_oComponents.m_pUnk14->m_iUnk10 == 0)
        Unk7F098798(iState, -1.0f);
    if (m_iUnk174 == 2)
        Unk7F098798(iState, -1.0f);
    APlayerEntity::Unk7F07C86C(a_fDeltaTime);
}

void AJimmy::Unk7F07C2F0(TINT a_iUnk)
{
    TBOOL bGear = TFALSE;
    if (m_iUnk174 == 2 || (m_iUnk174 == 1 && m_iUnk558 == 2))
        bGear = TTRUE;
    if (a_iUnk == 7) {
        m_pAnimD0->Unk7F020DF4(g_strShrinkerCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strShrinkerCharged.m_oString);
        if (bGear == TTRUE)
            Unk7F098768();
        m_pAnimD0->PlayAnimation(g_strShrinkerOverload.m_oString);
        return;
    }
    Unk7F098838();
    if (m_pUnk320 == TNULL)
        Unk7F098798(a_iUnk, -1.0f);
    APlayerEntity::Unk7F07C2F0(a_iUnk);
}

void AJimmy::Unk7F099414()
{
    m_pAnimD0->Unk7F020DF4(g_strShrinkerFireLp.m_oString);
    m_oComponents.m_pMotor->Unk7F0BB174(1);
    m_oComponents.m_pMotor->Unk43(1);
    Unk7F0803DC(m_iUnk558);
    Unk7F079918(1);
}

void AJimmy::Unk7F09D298(TINT a_iUnk)
{
    if (m_iUnk174 == 1) {
        if (Unk7F0A7714() == TNULL || Unk7F0A0C94(Unk7F0A7714()->Unk7F18B524(a_iUnk, 0))) {
            m_pUnk16C = Unk7F0A0CE8(7, 0);
            Unk7F09C650(a_iUnk, m_pUnk16C);
        }
    } else {
        APlayerEntity::Unk7F09D298(a_iUnk);
    }
}

void AJimmy::Unk7F0A76E8()
{
    m_iUnk31C = 2;
    switch (m_iUnk174) {
    case 0:
        m_pUnk548->Unk7F18C154();
        Unk7F098320();
        m_pAnimD0->PlayAnimation(g_strAirBlastCharging.m_oString);
        return;
    case 3:
        Unk7F098690();
        m_pAnimD0->PlayAnimation(g_strFlareGunCharging.m_oString);
        return;
    case 1:
        m_pAnimD0->PlayAnimation(g_strShrinkerCharging.m_oString);
        return;
    case 2:
        Unk7F084810(0x89, -1.0f);
        m_pUnk554->Unk7F198CB8();
        m_pAnimD0->PlayAnimation(g_strQBackCharging.m_oString);
        return;
    }
}

void AJimmy::Unk7F0A7710(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        Unk7F0803DC(1);
        Unk7F09C968(0);
        return;
    }
    if (m_iUnk174 == 1) {
        Unk7F09C968(a_iUnk);
        if (m_pUnk16C == TNULL)
            Unk7F0803DC(m_iUnk558);
    }
}

// The gear's charged colour (Jimmy's own colour table entry).
struct TJimmyColour {
    TFLOAT x, y, z, w;
};

void AJimmy::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    if (m_iUnk174 == 2 && a_iUnk == 0x88 && m_pUnk554->m_bUnk14) {
        TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk20;
        TFLOAT fX = pInner->m_fUnk4C;
        TFLOAT fY = pInner->m_fUnk50;
        TFLOAT fZ = pInner->m_afUnk54[0];
        TFLOAT fW = pInner->m_afUnk54[1];
        static TJimmyColour s_oColour = { fX, fY, fZ, fW };
        a_rOut = *(const TVector4 *)&s_oColour;
        return;
    }
    APlayerEntity::Unk7F07BE88(a_iUnk, a_rOut);
}

void AJimmy::Unk7F07A364(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::Unk7F07A364(a_fDeltaTime);
    m_pUnk548->Unk7F18B468()->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    m_pUnk54C->Unk7F18B468()->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    m_pUnk54C->m_pUnk18->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    m_pUnk550->Unk7F18B468()->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    m_pUnk554->m_pUnk30->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    m_pUnk554->Unk7F18B468()->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
}

void AJimmy::Unk7F084798(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    if (Unk7F084688() == 0 && Unk7F08045C() == 0) {
        if (m_iUnk380 != 0) {
            if (m_iUnk174 == 0 || m_iUnk174 == 2) {
                m_pUnk548->Unk7F18BA1C();
                m_pUnk554->Unk7F198274();
                m_fUnk15C = 3.0f;
                m_oComponents.m_pMotor->Unk13(3.0f);
            }
            m_iUnk380 = 0;
        }
        if (m_pUnk554->m_bUnk1C == TTRUE)
            Unk7F099AB4(0);
        m_fUnk384 = 0.0f;
        m_iUnk31C = 0;
        m_pAnimD0->Unk7F020DF4(g_strAirBlastCharged.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strAirBlastCharging.m_oString);
        APlayerEntity::Unk7F084798(a_iUnk1, a_iUnk2, a_iUnk3);
    }
}


void AJimmy::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    if (Unk7F0A6934(a_iState, a_fTime))
        return;
    if (Unk7F084624() == 7 && m_oComponents.m_pMotor->Unk7F0BB178() == 0)
        return;
    TINT iUnk = m_oComponents.m_pMotor->Unk7F0BB178();
    APlayerEntity::Unk7F084810(a_iState, a_fTime);
    if (a_iState == 3 || a_iState == 0x81 || a_iState == 0xB)
        return;
    if (m_pUnk550 == TNULL || !m_pUnk550->IsAiming())
        m_oComponents.m_pMotor->Unk7F0BB174(1);
    else if (iUnk == 0 && m_oComponents.m_pMotor->Unk7F0BB178() == 1)
        m_oComponents.m_pMotor->Unk7F0BB174(0);
}

void AJimmy::Unk7F097B4C()
{
    switch (m_iUnk174) {
    case 0: {
        TUnk7F02496C *pAnim = m_pAnimD0->PlayAnimation(g_strAirBlastCharged.m_oString);
        if (pAnim != TNULL)
            pAnim->Unk7F024750(1.0f);
        break;
    }
    case 3:
        m_pAnimD0->PlayAnimation(g_strFlareGunCharged.m_oString);
        m_pUnk54C->m_iUnk10 = 1;
        break;
    case 1:
        m_fUnk55C = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk8C;
        m_pAnimD0->PlayAnimation(g_strShrinkerCharged.m_oString);
        if (m_iUnk558 == 2)
            Unk7F098768();
        break;
    case 2:
        m_oComponents.m_pMotor->Unk7F0BABF8(1);
        m_pUnk554->Unk7F198244();
        m_pAnimD0->KillAllAnimations();
        Unk7F098768();
        m_pUnk554->Unk7F198CB8();
        m_pAnimD0->PlayAnimation(g_strQBackFire02.m_oString);
        break;
    }
    Unk7F084810(2, -1.0f);
}

void AJimmy::Unk7F0A76F8()
{
    if (m_iUnk31C == 2) {
        switch (m_iUnk174) {
        case 0:
            if (!m_pAnimD0->Unk7F020E64(g_strAirBlastCharged.m_oString) &&
                !m_pAnimD0->Unk7F020E64(g_strAirBlastCharging.m_oString))
                m_iUnk31C = 0;
            break;
        case 3:
            if (!m_pAnimD0->Unk7F020E64(g_strFlareGunCharged.m_oString) &&
                !m_pAnimD0->Unk7F020E64(g_strFlareGunCharging.m_oString))
                m_iUnk31C = 0;
            break;
        case 2:
            if (!m_pAnimD0->Unk7F020E64(g_strQBackCharging.m_oString))
                m_iUnk31C = 0;
            break;
        }
    } else if (m_iUnk31C == 1) {
        switch (m_iUnk174) {
        case 0:
            if (!m_pAnimD0->Unk7F020E64(g_strAirBlastFire.m_oString) &&
                !m_pAnimD0->Unk7F020E64(g_strAirBlastFireCharged.m_oString))
                m_iUnk31C = 0;
            break;
        case 3:
            if (!m_pAnimD0->Unk7F020E64(g_strFlareGunFire.m_oString))
                m_iUnk31C = 0;
            break;
        case 2:
            if (!m_pAnimD0->Unk7F020E64(g_strQBackFire01.m_oString) &&
                !m_pAnimD0->Unk7F020E64(g_strQBackFire02.m_oString))
                m_iUnk31C = 0;
            break;
        }
    }
}

void AJimmy::Unk7F0A3240()
{
    switch (m_iUnk174) {
    case 0:
        m_pAnimD0->Unk7F020DF4(g_strAirBlastCharged.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strAirBlastCharging.m_oString);
        m_pUnk548->Unk7F18BA1C();
        break;
    case 3:
        m_pAnimD0->Unk7F020DF4(g_strFlareGunCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strFlareGunCharged.m_oString);
        m_pUnk54C->Unk7F18BA1C();
        break;
    case 1:
        m_pAnimD0->Unk7F020DF4(g_strShrinkerCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(g_strShrinkerCharged.m_oString);
        m_pUnk550->Unk7F18BA1C();
        Unk7F0803DC(m_iUnk558);
        m_fUnk55C = 0.0f;
        break;
    case 2:
        m_pAnimD0->Unk7F020DF4(g_strQBackCharging.m_oString);
        m_pUnk554->Unk7F18BA1C();
        break;
    }
    APlayerEntity::Unk7F0A3240();
}

void AJimmy::Unk7F079A08()
{
    TVector4 vVelocity;
    switch (Unk7F084624()) {
    case 0x14:
    case 0x16:
        m_oComponents.m_pMotor->Unk17(vVelocity);
        if (m_oComponents.m_pMotor->Unk14(0.2f, TNULL) != 0 || m_oComponents.m_pMotor->Unk15() != 0) {
            if (!(vVelocity.y < 0.0f)) {
                m_pAnimD0->Unk7F020DF4(lbl_801970E4);
                m_pAnimD0->Unk7F020DF4(lbl_801970EC);
                m_pAnimD0->Unk7F020DF4(lbl_801970CC);
                m_pAnimD0->Unk7F020DF4(lbl_801970D8);
                m_pAnimD0->Unk7F020DF4(lbl_801970E8);
                m_pAnimD0->Unk7F020DF4(lbl_801970F4);
                m_pAnimD0->Unk7F020DF4(lbl_801970D4);
                m_pAnimD0->Unk7F020DF4(lbl_801970E0);
                Unk7F084810(0x17, -1.0f);
            }
        }
        break;
    case 0x17:
        break;
    }
}

TBOOL AJimmy::Unk7F0A7708()
{
    if (Unk7F099D9C() && m_iUnk31C == 0 && (Unk7F084624() == 2 || Unk7F074A60(Unk7F084624()))) {
        if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(9), 9) > 0) {
            TINT iEnergy = m_iUnk2E4;
            if (iEnergy >= TUnk80195C40::ms_pSingleton->Unk7F1965B0(m_pUnk550->Unk7F18BA04(), 2))
                return TTRUE;
        } else {
            TINT iEnergy = m_iUnk2E4;
            if (iEnergy >= TUnk80195C40::ms_pSingleton->Unk7F1965B0(m_pUnk550->Unk7F18BA04(), 0))
                return Unk7F0A0CE8(7, 0) != TNULL;
        }
        Unk7F0A41E4();
    }
    return TFALSE;
}

void AJimmy::Unk7F099AB4(TINT a_iUnk)
{
    m_iUnk31C = 0;
    m_pAnimD0->Unk7F020DF4(g_strQBackFire01.m_oString);
    m_pAnimD0->Unk7F020DF4(g_strQBackFire02.m_oString);
    m_oComponents.m_pMotor->Unk43(1);
    TVector4 vForward = Unk7F083F24().AsBasisVector4(BASISVECTOR_FORWARD);
    m_oComponents.m_pMotor->Unk25(vForward);
    m_oComponents.m_pMotor->Unk7F0BABF8(0);
    Unk7F084810(0xF, -1.0f);
    if (a_iUnk == 1) {
        m_iUnk390 = 0;
        m_pUnk554->Unk7F198274();
    } else {
        m_pUnk554->Unk7F1982EC();
    }
    m_fUnk15C = 3.0f;
    m_oComponents.m_pMotor->Unk13(3.0f);
    Unk7F09C758();
}

void AJimmy::Unk7F09C968(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        if (m_iUnk174 == 2) {
            if (m_pUnk554->m_bUnk14 == TTRUE)
                Unk7F099AB4(1);
            if (Unk7F084624() == 0x89) {
                m_iUnk390 = 0;
                m_pAnimD0->Unk7F020DF4(g_strQBackCharging.m_oString);
                m_iUnk380 = 0;
                m_fUnk384 = 0.0f;
                m_iUnk31C = a_iUnk;
                m_pUnk554->Unk7F18BA1C();
                m_pAnimD0->PlayAnimation(g_strQBackFire01.m_oString);
                Unk7F084810(0x87, -1.0f);
                m_oComponents.m_pMotor->Unk43(0);
                m_pUnk16C = Unk7F0A0CE8(1, 0);
                TVector4 vDirection;
                APlayerEntity::Unk7F0A58D0(vDirection, this, m_vTranslation);
                vDirection.NormaliseXZ();
                m_pUnk554->Unk7F198024(vDirection, 0);
                Unk7F085164(vDirection);
                Unk7F0804B0(0);
                m_iUnk560 = a_iUnk;
            }
        }
    } else if (!(m_fUnk55C <= 0.0f)) {
        Unk7F0803DC(m_iUnk558);
    }
    APlayerEntity::Unk7F09C968(a_iUnk);
}

TBOOL AJimmy::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (APlayerEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3) == 1) {
        if (a_iUnk1 != 0) {
            switch (m_iUnk174) {
            case 0:
                m_pUnk548->Unk7F18B490(0);
                break;
            case 3:
                m_pUnk54C->Unk7F18B490(0);
                break;
            case 1:
                m_pUnk550->Unk7F18B490(0);
                break;
            case 2:
                m_pUnk554->Unk7F18B490(0);
                m_pUnk554->Unk7F1986A4(0);
                break;
            }
            if (m_pUnk554->m_bUnk14 || m_pUnk554->m_bUnk1C) {
                Unk7F099AB4(0);
                m_pUnk554->Unk7F198274();
            }
        } else {
            switch (m_iUnk174) {
            case 0:
                m_pUnk548->Unk7F18B490(1);
                break;
            case 3:
                m_pUnk54C->Unk7F18B490(1);
                break;
            case 1:
                m_pUnk550->Unk7F18B490(1);
                break;
            case 2:
                m_pUnk554->Unk7F18B490(1);
                m_pUnk554->Unk7F1986A4(1);
                break;
            }
        }
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AJimmy::Unk7F0803DC(TINT a_iState)
{
    if (a_iState == 1)
        m_fUnk564 = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk8C + 5.0f;
    else
        m_fUnk564 = 0.0f;
    Unk7F0A43A4();
    if (m_pUnk44C != TNULL)
        Unk7F0A5E1C();
    if (m_pUnk444 != TNULL) {
        if (m_pUnk554->m_iUnk24 == 1 && (a_iState == 1 || a_iState == 2)) {
            if (m_pUnk444 == m_pUnk550)
                m_pUnk444->Unk7F18B490(0);
        } else {
            m_pUnk444->Unk7F18B490(0);
            m_pUnk554->Unk7F198640(0);
        }
        m_pUnk444 = TNULL;
    }
    if (m_iUnk174 != a_iState) {
        Unk7F098838();
        if (m_iUnk174 == 1 && m_pAnimD0->Unk7F020E64(g_strShrinkerCharged.m_oString)) {
            m_pAnimD0->Unk7F020DF4(g_strShrinkerCharged.m_oString);
            m_fUnk55C = 0.0f;
        }
    }
    switch (a_iState) {
    case -1:
        break;
    case 0:
        m_pUnk444 = m_pUnk548;
        Unk7F0967D4();
        m_iUnk558 = a_iState;
        Unk7F098020(Unk7F084624(), -1.0f);
        break;
    case 1:
        m_pUnk444 = m_pUnk550;
        Unk7F0967D4();
        Unk7F0A433C(0x87, TUnk80195718::ms_pSingleton->m_pUnk0->m_fUnk10);
        break;
    case 3:
        m_pUnk444 = m_pUnk54C;
        Unk7F0967D4();
        m_iUnk558 = a_iState;
        Unk7F0983E8(Unk7F084624(), -1.0f);
        break;
    case 2:
        m_iUnk558 = a_iState;
        m_pUnk444 = m_pUnk554;
        m_pUnk554->Unk7F198640(1);
        break;
    }
    m_pUnk444->Unk7F18B490(1);
    return APlayerEntity::Unk7F0803DC(a_iState);
}

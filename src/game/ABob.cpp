// Unit 0x7F08B5CC-0x7F090440 (was game/Unk7F08B5CC.cpp): ABob.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AShieldBob.h"
#include "game/TUnk801956B8.h"
#include "game/AModelInstance.h"
#include "toshi/TPString8Static.h"
#include "game/ABob.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/ARandom.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileDrip.h"
#include "game/TUnk7F1E5D34.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F08FDEC.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F1E6BEC.h"
#include "game/TUnk7F1F53C4.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195718.h"
#include "game/TUnk7F074AB4.h"
#include "game/APropWater.h"
#include "game/AWeaponBubbleWand.h"
#include "toshi/TRef.h"
#include "game/AWeaponFoamGloves.h"
#include "game/AWeaponDoodleBob.h"
#include "game/AWeaponWaterSpray.h"
#include "game/ABobBehaviour.h"
#include "game/APlayerSchedule.h"
#include "toshi/TVector4.h"
#include "toshi/TRandom.h"
#include "toshi/TEvent.h"
#include "toshi/TPString8.h"
#include "game/ASSeqController.h"
#include "game/TUnk7F2A7624.h"
#include "game/AAIMoveProbe.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk80195960.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APlayerInputComponent.h"

// The pooled names of the two Bob models (normal and costume).
extern TPString8 lbl_80196E84 __asm__("lbl_80196E84");

extern TPString8 lbl_80196E8C __asm__("lbl_80196E8C");

// The two ribbon-effect names the karate trail is built with.
extern TPString8 lbl_801970F8 __asm__("lbl_801970F8");

extern TINT lbl_80195920;

extern TINT lbl_801959E8;

extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");

extern const TFLOAT g_fPi __asm__("lbl_801984C8");

// The pooled "drip_water" (game/Unk7F045B60.cpp).
extern TPString8 lbl_80196F3C;

// The pooled "FireBubbles" (game/Unk7F045B60.cpp).
extern TPString8 lbl_80196C58;

// The motor speed below which Bob's karate idles and turns play.
extern TFLOAT lbl_801959EC;

// The pooled names of the shared turn and step animations.
extern TPString8 lbl_801970D0 __asm__("lbl_801970D0");

extern TPString8 lbl_801970DC __asm__("lbl_801970DC");

extern TPString8 lbl_801970F0 __asm__("lbl_801970F0");

extern TPString8 lbl_801971EC __asm__("lbl_801971EC");

extern TPString8 lbl_801972C4 __asm__("lbl_801972C4");

TDEFINE_CLASS(ABob, APlayerEntity, 0x10000, 16);

static TPString8Static s_strAmusing01 = "amusing_01";

static TPString8Static s_strAmusing02 = "amusing_02";

static TPString8Static s_strWandCharging = "wand_CHARGING";

static TPString8Static s_strWandCharged = "wand_CHARGED";

static TPString8Static s_strWandFire01 = "wand_FIRE_01";

static TPString8Static s_strSpatulaFire = "spatula_FIRE";

static TPString8Static s_strSpatulaCharging = "spatula_CHARGING";

static TPString8Static s_strSpatulaCharged = "spatula_CHARGED";

static TPString8Static s_strBobSquirt = "bob_squirt";

static TPString8Static s_strBobSquirtcs = "bob_squirtcs";

static TPString8Static s_strSwappose = "swapPose";

static TPString8Static s_strMouthwipe = "mouthWipe";

static TPString8Static s_strSoak = "soak";

static TPString8Static s_strSquirt = "squirt";

static TPString8Static s_strIdleSoaked = "idle_soaked";

static TPString8Static s_strWalkSoaked = "walk_soaked";

static TPString8Static s_strWaterbomb = "waterbomb";

static TPString8Static s_strJumpSoaked = "jump_soaked";

static TPString8Static s_strFall = "fall";

static TPString8Static s_strBombhit = "bombHit";

static TPString8Static s_strBombstop = "bombStop";

static TPString8Static s_strWaterbombGetup = "waterbomb_GetUp";

static TPString8Static s_strWaterbombSwappose = "waterbomb_swapPose";

static TPString8Static s_strAllowbomb = "AllowBomb";

static TPString8Static s_strStopbomb = "StopBomb";

static TPString8Static s_strIdleKarate = "idle_karate";

static TPString8Static s_strKarate01 = "karate_01";

static TPString8Static s_strKarateFire01 = "karate_FIRE_01";

static TPString8Static s_strKarateFire02 = "karate_FIRE_02";

static TPString8Static s_strKarateFire03 = "karate_FIRE_03";

static TPString8Static s_strKarateKick = "karate_KICK";

static TPString8Static s_strKarateend = "karateEnd";

static TPString8Static s_strKarateCharging = "karate_CHARGING";

static TPString8Static s_strKarateCharged = "karate_CHARGED";

static TPString8Static s_strKaratebothtrailstart = "karateBothTrailStart";

static TPString8Static s_strKaraterighttrailstart = "karateRightTrailStart";

static TPString8Static s_strDoodlebobfire = "DoodleBobFire";

static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 oResult;
    oResult.Multiply(a_rcLeft, a_rcRight);
    return oResult;
}

// The projectile unit at 0x7F1D9410 calls this helper on an object with a
// counter at +0x8 (a busy wait, then the counter is cleared). Its name is
// unknown, so it keeps the original's.
void Unk7F08FDEC(TUnk7F08FDEC *a_pObject) __asm__("fn_7F08FDEC");

ABob::ABob()
    : APlayerEntity(2, lbl_80195920 != 0 ? lbl_80196E8C : lbl_80196E84)
    , m_iUnk540(-1)
    , m_iUnk544(-1)
    , m_iUnk55C(0)
    , m_pUnk560(TNULL)
    , m_iUnk564(0)
    , m_iUnk568(0)
    , m_iUnk56C(0)
    , m_fUnk590(-1.0f)
    , m_pUnk594(TNULL)
    , m_iUnk598(0)
    , m_fUnk59C(0.0f)
    , m_iUnk5A0(-1)
    , m_iUnk5A4(0)
    , m_iUnk5A8(0)
    , m_iUnk5AC(0)
    , m_iUnk5B0(-1)
{
    m_iUnk17C = TUnk8019599C::ms_pSingleton->m_pUnk00->m_iUnk0C;
    m_iUnk180 = m_iUnk17C;
    m_pUnk548 = TNULL;
    Unk7F08E154();
    Unk7F079494();
    Unk7F0794EC();
    Unk7F079564();
    Unk7F082720();
    APlayerEntity::Unk7F09FC4C(0);
    m_fUnk158 = 2.0f;
    m_fUnk15C = 3.0f;
    m_oComponents.m_pMotor->Unk13(m_fUnk160 * m_fUnk15C + m_fUnk15C);
    {
        m_fUnk80 = 0.4f;
        TVector4 vColour(0.15f, 0.6f, 0.15f, 1.0f);
        ANTCharEntity::Unk7F082B04(vColour);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk540 = oModel->Unk7F05C1C0("ch_r_locator");
    }
    m_pUnk548 = new AWeaponBubbleWand;
    ((AWeapon *)m_pUnk548)->Unk7F18BA14(this);
    m_pUnk54C = new AWeaponWaterSpray;
    ((AWeapon *)m_pUnk54C)->Unk7F18BA14(this);
    ((AWeaponWaterSpray *)m_pUnk54C)->Unk7F19C988(m_pUnk560->GetModelRef(), -1);
    m_pUnk554 = new AWeaponDoodleBob;
    ((AWeapon *)m_pUnk554)->Unk7F18BA14(this);
    m_pUnk550 = new AWeaponFoamGloves;
    ((AWeapon *)m_pUnk550)->Unk7F18BA14(this);
    m_pUnk558 = new TUnk7F1F53C4(this);
    m_pUnk3B0 = new TUnk7F1E6BEC(this, 0x2B, &lbl_801970F8, &lbl_80196F48, -0xB1, 1.0f);
    m_pUnk3B4 = new TUnk7F1E5D34(this, -0.3f);
    m_pUnk3A8 = new AShieldBob(this);
    ABob::Unk7F0803DC(0);
    TUnk80195C40::ms_pSingleton->Unk7F19526C(2);
    ABob::Unk7F08461C(1);
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05D948(ANTWorldEntity::Unk7F083E9C, this);
    }
    m_strUnk8 = "bob";
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);
    m_iUnk3BC = -1;
    m_iUnk3CC = 0x85;
    m_iUnk3D0 = 0x8E;
}

ABob::~ABob()
{
    delete m_pUnk3A8;
    if (m_pUnk3B4 != TNULL)
        delete m_pUnk3B4;
    delete m_pUnk3B0;
    if (m_pUnk558 != TNULL)
        delete m_pUnk558;
    delete (AWeapon *)m_pUnk54C;
    delete (AWeapon *)m_pUnk548;
    delete (AWeapon *)m_pUnk554;
    delete (AWeapon *)m_pUnk550;
    if (m_pUnk560 != TNULL) {
        if (m_iUnk55C == 1)
            m_oListenerD4.Disconnect();
        TUnk7F02132C::ms_pSingleton->Unk7F0218E8(m_pUnk560);
    }
}

void *ABob::Unk7F079730()
{
    ABobBehaviour *pBehaviour = (ABobBehaviour *)ABobBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ABob::Unk7F0797A4()
{
    APlayerSchedule *pSchedule = (APlayerSchedule *)APlayerSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void ABob::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk564 == 1)
        m_oComponents.m_pMotor->Unk37(1);
    if (Unk7F0803D4() != 0)
        Unk7F07B1D0();
    APlayerEntity::Unk7F082B5C(a_fDeltaTime);

    if (!(m_fUnk59C <= 0.25f) && m_iUnk55C == 1)
        Unk7F084810(0x90, -1.0f);

    if (Unk7F084624() != 0x85 && Unk7F084624() != 0x86 && Unk7F084624() != 0x90 &&
        Unk7F084624() != 0x91 && m_iUnk564 == 0 && m_iUnk568 == 0 &&
        m_oComponents.m_pMotor->Unk15() == 0)
        m_fUnk59C += a_fDeltaTime;
    else
        m_fUnk59C = 0.0f;

    if (Unk7F084624() == 0x90 && m_oComponents.m_pMotor->Unk15() == 1)
        Unk7F084810(0x91, -1.0f);

    ((AWeapon *)m_pUnk548)->Unk7F18BA0C(a_fDeltaTime);
    ((AWeapon *)m_pUnk54C)->Unk7F18BA0C(a_fDeltaTime);
    ((AWeapon *)m_pUnk550)->Unk7F18BA0C(a_fDeltaTime);
    m_pUnk558->Update(a_fDeltaTime);
    ((AWeapon *)m_pUnk554)->Unk7F18BA0C(a_fDeltaTime);

    TMatrix44 oTransform;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05BDBC(oTransform);
    }
    {
        TRef<AModelInstance> oModel(m_pUnk560->GetModelRef());
        oModel->Unk7F05BBDC(oTransform);
    }
    m_pUnk560->Update(a_fDeltaTime);
}

void ABob::Unk7F079990(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::Unk7F079990(a_fDeltaTime);
}

void ABob::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    TBOOL bHandled = TFALSE;

    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == lbl_80196C58) {
            if (IsEmpty() == TTRUE)
                return;
            ((AWeaponBubbleWand *)m_pUnk548)->Unk7F18D078(0);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strBombstop.m_oString) {
            m_oComponents.m_pMotor->Unk37(1);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strBombhit.m_oString) {
            TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.15f, 0.4f);
            TMatrix44 oEmitter;
            {
                TRef<AModelInstance> oModel(m_pUnk560->GetModelRef());
                oModel->Unk7F05C25C(m_iUnk544, oEmitter);
            }
            TVector4 vPosition = oEmitter.GetTranslation();
            vPosition.y = m_vTranslation.y;
            TFLOAT fScale = 3.0f;
            if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(5), 5) == 2)
                fScale = 5.0f;
            bHandled = TTRUE;
            m_pUnk558->Start(vPosition, fScale);
            ((AWeapon *)m_pUnk54C)->Unk7F18B524(TTRUE, TTRUE);
        } else if (pFrame->m_strName == s_strKaratebothtrailstart.m_oString) {
            if (m_iUnk5A8 != 0)
                ((AWeaponFoamGloves *)m_pUnk550)->Unk7F1913E0(TTRUE, TTRUE, 20.0f);
            else
                ((AWeaponFoamGloves *)m_pUnk550)->Unk7F1913E0(TTRUE, TTRUE, 40.0f);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strKaraterighttrailstart.m_oString) {
            ((AWeaponFoamGloves *)m_pUnk550)->Unk7F1913E0(TFALSE, TTRUE, 20.0f);
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strKarateend.m_oString) {
            m_fUnk15C = 3.0f;
            bHandled = TTRUE;
            TVector4 vDirection = Unk7F084050();
            vDirection.w = 1.0f;
            vDirection.NormaliseXZ();
            ((AWeapon *)m_pUnk550)->Unk7F18BA10(vDirection, TFALSE);
            m_iUnk5A4 = bHandled;
        } else if (pFrame->m_strName == s_strDoodlebobfire.m_oString) {
            TVector4 vDirection = Unk7F084050();
            ((AWeapon *)m_pUnk554)->Unk7F18BA10(vDirection, m_iUnk5A8);
            m_iUnk5A8 = bHandled;
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strAllowbomb.m_oString) {
            m_iUnk598 = 1;
            bHandled = TTRUE;
        } else if (pFrame->m_strName == s_strStopbomb.m_oString) {
            m_iUnk598 = bHandled;
            bHandled = TTRUE;
        }
    }

    if (!bHandled)
        APlayerEntity::Unk7F080534(a_pBreakpoint, a_pUnk);
}

void ABob::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    TBOOL bHandled = TFALSE;

    if (m_iUnk55C == 0) {
        if (s_strWandCharging.m_oString == pFrame->m_strName) {
            if (m_iUnk380 == 0) {
                Unk7F084810(0x84, -1.0f);
                m_iUnk31C = 1;
            } else {
                Unk7F08CED4();
            }
            bHandled = TTRUE;
        } else if (s_strWandFire01.m_oString == pFrame->m_strName || s_strWandCharged.m_oString == pFrame->m_strName) {
            m_iUnk31C = 0;
            m_fUnk15C = 3.0f;
            bHandled = TTRUE;
            Unk7F084810(2, -1.0f);
            Unk7F079918(1);
            Unk7F09C758();
        } else if (s_strSwappose.m_oString == pFrame->m_strName) {
            Unk7F08E640(1);
            m_iUnk564 = 1;
            m_pUnk560->PlayAnimation(s_strSoak.m_oString);
            bHandled = TTRUE;
            if (m_iUnk5B0 == -1)
                m_iUnk5B0 = TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, 1, 2, 2, 1);
        } else if (s_strSpatulaCharging.m_oString == pFrame->m_strName) {
            if (m_iUnk380 == 0) {
                Unk7F084810(0x84, -1.0f);
                m_iUnk31C = 1;
                m_pAnimD0->KillAllAnimations();
                m_pAnimD0->PlayAnimation(s_strSpatulaFire.m_oString);
            } else {
                Unk7F08CED4();
            }
            bHandled = TTRUE;
        } else if (s_strSpatulaCharged.m_oString == pFrame->m_strName) {
            if (m_iUnk31C == 2) {
                Unk7F084810(0x84, -1.0f);
                m_iUnk31C = 1;
                m_pAnimD0->PlayAnimation(s_strSpatulaFire.m_oString);
            }
            bHandled = TTRUE;
        } else if (s_strSpatulaFire.m_oString == pFrame->m_strName) {
            m_iUnk31C = 0;
            bHandled = TTRUE;
            Unk7F084810(2, -1.0f);
            Unk7F079918(1);
            Unk7F09C758();
        } else if (s_strKarateFire01.m_oString == pFrame->m_strName || s_strKarateFire02.m_oString == pFrame->m_strName ||
                   s_strKarateFire03.m_oString == pFrame->m_strName || s_strKarateKick.m_oString == pFrame->m_strName) {
            if (m_iUnk5A4 == 0) {
                m_fUnk15C = 3.0f;
                TVector4 vDirection = Unk7F084050();
                vDirection.w = 1.0f;
                vDirection.NormaliseXZ();
                ((AWeapon *)m_pUnk550)->Unk7F18BA10(vDirection, TFALSE);
            }
            m_iUnk31C = 0;
            Unk7F084810(2, -1.0f);
            Unk7F079918(1);
            m_iUnk5A4 = 0;
            if (s_strKarateKick.m_oString == pFrame->m_strName)
                ((AWeaponFoamGloves *)m_pUnk550)->m_iUnk24 = 0;
            bHandled = TTRUE;
            Unk7F09C758();
        } else if (s_strWaterbombSwappose.m_oString == pFrame->m_strName) {
            Unk7F08F1C8(1);
            bHandled = TTRUE;
            m_pAnimD0->PlayAnimation(s_strWaterbombGetup.m_oString);
        } else if (s_strWaterbombGetup.m_oString == pFrame->m_strName) {
            m_iUnk56C = 0;
            bHandled = TTRUE;
            m_oComponents.m_pMotor->Unk37(0);
            m_oComponents.m_pMotor->Unk41(TFALSE);
            Unk7F084810(2, -1.0f);
        } else if (s_strKarateCharging.m_oString == pFrame->m_strName) {
            if (m_iUnk380 == 0)
                ((AWeaponFoamGloves *)m_pUnk550)->m_iUnk24 = 0;
            else
                Unk7F08CED4();
            bHandled = TTRUE;
        } else if (s_strKarateCharged.m_oString == pFrame->m_strName) {
            if (m_iUnk31C == 2) {
                Unk7F084810(0x84, -1.0f);
                m_iUnk31C = 1;
                m_pAnimD0->PlayAnimation(s_strKarateKick.m_oString);
            } else {
                ((AWeaponFoamGloves *)m_pUnk550)->m_iUnk24 = 0;
            }
            bHandled = TTRUE;
        } else if (s_strKarate01.m_oString == pFrame->m_strName) {
            m_iUnk524 = 0;
            bHandled = TTRUE;
            m_pAnimD0->PlayAnimation(s_strIdleKarate.m_oString);
        } else if (s_strAmusing01.m_oString == pFrame->m_strName || s_strAmusing02.m_oString == pFrame->m_strName) {
            bHandled = TTRUE;
            Unk7F0A76EC(1);
            m_iUnk524 = 0;
        }
    } else if (m_iUnk55C == 1) {
        if (s_strSquirt.m_oString == pFrame->m_strName) {
            m_pUnk560->PlayAnimation(s_strSwappose.m_oString);
            m_iUnk568 = 0;
            bHandled = TTRUE;
            ((AWeaponWaterSpray *)m_pUnk54C)->Unk7F19CB40();
            Unk7F084810(2, -1.0f);
            if (FindComponent<APlayerInputComponent>()->m_iUnk50 == 0)
                m_oComponents.m_pMotor->Unk37(0);
        } else if (s_strSwappose.m_oString == pFrame->m_strName) {
            m_fUnk15C = 3.0f;
            bHandled = TTRUE;
            Unk7F08E640(0);
            m_pAnimD0->PlayAnimation(s_strMouthwipe.m_oString);
        } else if (s_strSoak.m_oString == pFrame->m_strName) {
            m_iUnk564 = 0;
            bHandled = TTRUE;
            m_oComponents.m_pMotor->Unk37(0);
            m_fUnk15C = 2.1f;
            Unk7F084810(2, -1.0f);
            if (m_iUnk5B0 != -1) {
                TUnk801956B8::ms_pSingleton->Unk7F02F6A8(m_iUnk5B0);
                m_iUnk5B0 = -1;
            }
        } else if (s_strWaterbomb.m_oString == pFrame->m_strName) {
            m_fUnk15C = 3.0f;
            m_oComponents.m_pMotor->Unk39(TFALSE);
            m_pAnimD0->KillAllAnimations();
            TUnk7F02496C *pAnim = m_pAnimD0->PlayAnimation(s_strWaterbombSwappose.m_oString);
            if (pAnim)
                pAnim->Unk7F024750(1.0f);
            bHandled = TTRUE;
            Unk7F08E640(0);
        } else if (s_strJumpSoaked.m_oString == pFrame->m_strName) {
            if (Unk7F084624() != 0x90 && Unk7F084624() != 0x91)
                Unk7F084810(2, -1.0f);
            bHandled = TTRUE;
        }
    }

    if (!bHandled)
        APlayerEntity::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
}

TBOOL ABob::Unk7F09C7FC()
{
    TBOOL bResult = TFALSE;
    if (m_iUnk55C == 0 && APlayerEntity::Unk7F09C7FC())
        bResult = TTRUE;
    return bResult;
}

void ABob::Unk7F08CED4()
{
    TINT iWeapon = m_iUnk174;
    if (iWeapon == 1) {
        ((AWeaponBubbleWand *)m_pUnk548)->m_iUnk14 = iWeapon;
        ((AWeaponBubbleWand *)m_pUnk548)->Unk7F18D078(0);
        TBOOL bCharged = ((AWeaponBubbleWand *)m_pUnk548)->m_pUnk1C != TNULL;
        if (bCharged == TTRUE) {
            m_pAnimD0->PlayAnimation(s_strWandCharged.m_oString);
            m_pUnk320 = ((AWeaponBubbleWand *)m_pUnk548)->m_pUnk1C;
            m_vUnk330 = *Unk7F084640();
            m_iUnk344 = iWeapon;
            Unk7F09F0B0(1);
        } else {
            Unk7F0A3240();
        }
    } else if (iWeapon == 0) {
        ((AWeaponFoamGloves *)m_pUnk550)->m_iUnk24 = 1;
        m_pAnimD0->PlayAnimation(s_strKarateCharged.m_oString);
    } else if (iWeapon == 3) {
        m_pAnimD0->PlayAnimation(s_strSpatulaCharged.m_oString);
    }
    Unk7F084810(2, -1.0f);
}

void ABob::Unk7F0A76E8() { 
    m_iUnk31C = 2;
    switch (m_iUnk174) {
    case 1:
        ((AAnimatableObject *)m_pAnimD0)->PlayAnimation( s_strWandCharging.m_oString);
        return;
    case 3:
        ((AAnimatableObject *)m_pAnimD0)->PlayAnimation( s_strSpatulaCharging.m_oString);
        return;
    case 0:
        ((AAnimatableObject *)m_pAnimD0)->PlayAnimation( s_strKarateCharging.m_oString);
        return;
    }


}

TBOOL ABob::Unk7F09C768(TINT a_iUnk)
{
    if (m_pAnimD0->Unk7F020E64(s_strSwappose.m_oString) != 0
        || (m_iUnk55C == 1
            && (m_iUnk564 == 1 || m_iUnk568 == 1 || Unk7F084624() == 0x90 || Unk7F084624() == 0x91
                || Unk7F084624() == 0x8E)))
        return TFALSE;
    return APlayerEntity::Unk7F09C768(a_iUnk);
}

TBOOL ABob::Unk7F0A2B08()
{
    if (m_pAnimD0->Unk7F020E64(s_strSwappose.m_oString) != 0)
        return TFALSE;
    if (m_iUnk55C == 1) {
        if (m_iUnk564 == 0 && m_iUnk568 == 0 && Unk7F084624() != 0x90 && Unk7F084624() != 0x91
            && m_pUnk560->Unk7F020E64(s_strSwappose.m_oString) == 0
            && m_oComponents.m_pMotor->Unk15() != 0) {
            m_pUnk560->PlayAnimation(s_strJumpSoaked.m_oString);
            Unk7F084810(0x8E, -1.0f);
        }
        return TFALSE;
    }
    return APlayerEntity::Unk7F0A2B08();
}

void ABob::Unk7F0A76E4(TINT a_iUnk)
{
    m_iUnk5A8 = a_iUnk;
    if (m_iUnk55C == 0) {
        if (m_iUnk31C == 1)
            return;
        switch (m_iUnk174) {
        case 1:
            if (a_iUnk == 1) {
                TBOOL bCharged = ((AWeaponBubbleWand *)m_pUnk548)->m_pUnk1C != TNULL;
                if (bCharged) {
                    ((AWeaponBubbleWand *)m_pUnk548)->Unk7F18D39C();
                    m_pUnk320 = TNULL;
                    m_iUnk344 = 0;
                    Unk7F082B04(m_vUnk330);
                    Unk7F0827A0();
                    m_pUnk20->m_vUnk20 = m_vUnk330;
                    m_pUnk20->m_vUnk10 = m_vTranslation;
                }
            }
            m_pAnimD0->Unk7F020DF4(s_strWandCharging.m_oString);
            m_pAnimD0->Unk7F020DF4(s_strWandCharged.m_oString);
            if (!Unk7F080388() || a_iUnk == 0) {
                m_iUnk31C = 1;
                m_pAnimD0->PlayAnimation(s_strWandFire01.m_oString);
            }
            break;
        case 3:
            m_pAnimD0->Unk7F020DF4(s_strSpatulaCharging.m_oString);
            m_pAnimD0->Unk7F020DF4(s_strSpatulaCharged.m_oString);
            if (!Unk7F080388() || a_iUnk == 0) {
                m_iUnk31C = 1;
                m_pAnimD0->KillAllAnimations();
                m_pAnimD0->PlayAnimation(s_strSpatulaFire.m_oString);
            }
            Unk7F084810(0x8F, -1.0f);
            Unk7F0804B0(0);
            break;
        case 0: {
            TBOOL bCharged = TFALSE;
            if (a_iUnk != 0 && m_pAnimD0->Unk7F020E64(s_strKarateCharged.m_oString))
                bCharged = TTRUE;
            m_pAnimD0->Unk7F020DF4(s_strKarateCharging.m_oString);
            m_pAnimD0->Unk7F020DF4(s_strKarateCharged.m_oString);
            if (Unk7F080388() && bCharged)
                break;

            TINT iAnim = ARandom::ms_pSingleton->m_oRandom.GetInt(3);
            while (iAnim == m_iUnk5A0)
                iAnim = ARandom::ms_pSingleton->m_oRandom.GetInt(3);
            m_iUnk31C = 1;
            Unk7F084810(0x84, -1.0f);
            m_pAnimD0->KillAllAnimations();
            switch (iAnim) {
            case 0:
                m_pAnimD0->PlayAnimation(s_strKarateFire01.m_oString);
                break;
            case 1:
                m_pAnimD0->PlayAnimation(s_strKarateFire02.m_oString);
                break;
            case 2:
                m_pAnimD0->PlayAnimation(s_strKarateFire03.m_oString);
                break;
            }

            const TFLOAT fDistance = 0.15f;
            TVector4 vDirection = Unk7F0A58D0(this, m_vTranslation);
            vDirection.Multiply(TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk40);
            TVector4 vTarget = Unk7F0847A8() + vDirection * fDistance;
            if (m_oComponents.GetMoveProbe()->IsStandablePosition(vTarget, Unk7F084634(), 2, 1.0f) == TTRUE) {
                m_fUnk15C = TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk40;
                m_oComponents.m_pMotor->Unk7F0BB154(vDirection, fDistance, -15.0f);
            }
            m_iUnk5A0 = iAnim;
            break;
        }
        }
    } else if (m_iUnk55C == 1) {
        if (m_iUnk568 != 0)
            return;
        m_pUnk560->PlayAnimation(s_strSquirt.m_oString);
        ((AWeaponWaterSpray *)m_pUnk54C)->Unk7F19CAD4(TFALSE);
        m_oComponents.m_pMotor->Unk26();
        m_oComponents.m_pMotor->Unk37(1);
        m_iUnk568 = 1;
        Unk7F084810(0x84, -1.0f);
    }
}

TBOOL ABob::Unk7F0803DC(TINT a_iUnk)
{
    Unk7F0A43A4();
    if (m_pUnk44C != TNULL)
        Unk7F0A5E1C();

    switch (a_iUnk) {
    case 1:
        ((AWeapon *)m_pUnk550)->Unk7F18B490(TFALSE);
        ((AWeapon *)m_pUnk548)->Unk7F18B490(TTRUE);
        ((AWeapon *)m_pUnk554)->Unk7F18B490(TFALSE);
        m_pUnk444 = (AWeapon *)m_pUnk548;
        Unk7F0A433C(0x88, TUnk80195718::ms_pSingleton->m_pUnk0->m_fUnk1C);
        break;
    case 3:
        ((AWeapon *)m_pUnk550)->Unk7F18B490(TFALSE);
        ((AWeapon *)m_pUnk548)->Unk7F18B490(TFALSE);
        ((AWeapon *)m_pUnk554)->Unk7F18B490(TTRUE);
        m_pUnk444 = (AWeapon *)m_pUnk554;
        break;
    case 2:
        ((AWeapon *)m_pUnk550)->Unk7F18B490(TFALSE);
        ((AWeapon *)m_pUnk548)->Unk7F18B490(TFALSE);
        ((AWeapon *)m_pUnk554)->Unk7F18B490(TFALSE);
        m_pUnk444 = (AWeapon *)m_pUnk54C;
        break;
    case 0:
        if (m_iUnk55C == 1)
            Unk7F08E640(0);
        ((AWeapon *)m_pUnk550)->Unk7F18B490(TTRUE);
        ((AWeapon *)m_pUnk548)->Unk7F18B490(TFALSE);
        ((AWeapon *)m_pUnk554)->Unk7F18B490(TFALSE);
        m_pUnk444 = (AWeapon *)m_pUnk550;
        break;
    }

    APlayerEntity::Unk7F0803DC(a_iUnk);
    if (Unk7F084624() == 2)
        Unk7F07C2F0(2);
    return TTRUE;
}

void ABob::Unk7F084798(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    if (Unk7F084688() != 0 || m_iUnk56C != 0 || Unk7F08045C() != 0)
        return;
    m_iUnk380 = 0;
    m_fUnk384 = 0.0f;
    m_iUnk31C = 0;
    if (m_iUnk55C == 1) {
        m_iUnk568 = 0;
        m_iUnk564 = 0;
        m_iUnk56C = 0;
        ((AWeaponWaterSpray *)m_pUnk54C)->Unk7F19CB40();
        Unk7F08E640(0);
        m_fUnk15C = 3.0f;
        if (m_iUnk5B0 != -1) {
            TUnk801956B8::ms_pSingleton->Unk7F02F6A8(m_iUnk5B0);
            m_iUnk5B0 = -1;
        }
    }
    switch (m_iUnk174) {
    case 1:
        m_pAnimD0->Unk7F020DF4(s_strWandCharged.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strWandCharging.m_oString);
        break;
    case 2:
        break;
    case 3:
        m_pAnimD0->Unk7F020DF4(s_strSpatulaCharging.m_oString);
        break;
    case 0:
        ((AWeaponFoamGloves *)m_pUnk550)->m_iUnk24 = 0;
        m_pAnimD0->Unk7F020DF4(s_strKarateCharged.m_oString);
        break;
    }
    m_oComponents.m_pMotor->Unk37(0);
    m_oComponents.m_pMotor->Unk41(0);
    APlayerEntity::Unk7F084798(a_iUnk1, a_iUnk2, a_iUnk3);
}

void ABob::Unk7F08DCC4()
{
    if (m_pUnk594 == TNULL)
        return;
    TRandom &rRandom = ARandom::ms_pSingleton->m_oRandom;
    m_fUnk590 = rRandom.GetFloatMinMax(0.5f, 2.0f) * 0.33f;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pUnk560->GetModelRef());
        oModel->Unk7F05C25C(m_iUnk570[rRandom.GetInt(8)], oMatrix);
    }
    TVector4 vVelocity;
    m_oComponents.m_pMotor->Unk17(vVelocity);
    TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(3, oMatrix.GetTranslation(), vVelocity);
    if (pProjectile == TNULL)
        return;
    AParticle *pParticle = m_pUnk594->Unk7F233D80();
    if (pParticle != TNULL)
        ((AProjectileDrip *)pProjectile)->Unk7F17F828((TINT)m_pUnk20, pParticle, 9.8f, 1.0f, 0);
    else
        TUnk80195C20::ms_pSingleton->Unk7F16D650((AProjectile *)pProjectile);
}

void ABob::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    TBOOL bHandled = TFALSE;
    if (m_iUnk55C == 1) {
        m_fUnk590 -= a_fDeltaTime;
        if (!(m_fUnk590 > 0.0f))
            Unk7F08DCC4();
        TINT iState = Unk7F084624();
        if (iState >= 0 && (iState <= 1 || iState == 0xE))
            bHandled = TTRUE;
    }
    if (m_iUnk31C == 1) {
        if (m_iUnk174 != 1) {
            if (m_pAnimD0->Unk7F020E64(lbl_801971EC) != 0)
                m_pAnimD0->Unk7F020DF4(lbl_801971EC);
            else if (m_pAnimD0->Unk7F020E64(lbl_801972C4) != 0)
                m_pAnimD0->Unk7F020DF4(lbl_801972C4);
        }
        bHandled = TTRUE;
    }
    if (m_iUnk55C == 1 && Unk7F084624() == 2 && m_iUnk564 == 0)
        m_pUnk560->PlayAnimation(s_strIdleSoaked.m_oString);
    if (!bHandled)
        APlayerEntity::Unk7F07C86C(a_fDeltaTime);
}

void ABob::Unk7F0A76F8()
{
    if (m_iUnk31C == 1) {
        switch (m_iUnk174) {
        case 1:
            if (m_pAnimD0->Unk7F020E64(s_strWandFire01.m_oString) == 0)
                m_iUnk31C = 0;
            break;
        case 3:
            if (m_pAnimD0->Unk7F020E64(s_strSpatulaFire.m_oString) == 0)
                m_iUnk31C = 0;
            break;
        }
    } else if (m_iUnk31C == 2) {
        switch (m_iUnk174) {
        case 1:
            if (m_pAnimD0->Unk7F020E64(s_strWandCharged.m_oString) == 0
                && m_pAnimD0->Unk7F020E64(s_strWandCharging.m_oString) == 0)
                m_iUnk31C = 0;
            break;
        case 3:
            if (m_pAnimD0->Unk7F020E64(s_strSpatulaCharging.m_oString) == 0
                && m_pAnimD0->Unk7F020E64(s_strSpatulaCharged.m_oString) == 0)
                m_iUnk31C = 0;
            break;
        case 0:
            if (m_pAnimD0->Unk7F020E64(s_strKarateCharging.m_oString) == 0
                && m_pAnimD0->Unk7F020E64(s_strKarateCharged.m_oString) == 0)
                m_iUnk31C = 0;
            break;
        }
    }
}

void ABob::Unk7F08E154()
{
    TUnk7F02132C *pMgr = TUnk7F02132C::ms_pSingleton;
    TPString8 strName;
    if (lbl_80195920 != 0)
        strName = s_strBobSquirtcs.m_oString;
    else
        strName = s_strBobSquirt.m_oString;
    void *pFound = pMgr->Unk7F021938(&strName);
    if (pFound == TNULL) {
        m_pUnk560 = pMgr->Unk7F021524(((const TString8 *)strName)->m_pBuffer, (TINT)this, 0);
    } else {
        m_pUnk560 = pMgr->Unk7F02149C(pFound, (TINT)this, 0);
    }
    TRef<AModelInstance> oModel(m_pUnk560->GetModelRef());
    m_iUnk544 = oModel->Unk7F05C1C0("emitter_splash");
    for (TINT i = 0; i < 8; i++) {
        TString8 strJoint;
        strJoint.Format("emitter_drip_0%d", i + 1);
        m_iUnk570[i] = oModel->Unk7F05C1C0(strJoint.m_pBuffer);
    }
    oModel->Unk7F05D0AC();
}

void ABob::Unk7F07C2F0(TINT a_iUnk)
{
    if (m_iUnk55C == 1) {
        if (m_iUnk568 != 0 || m_iUnk564 != 0)
            return;
        switch (a_iUnk) {
        case 2:
            m_pUnk560->PlayAnimation(s_strIdleSoaked.m_oString);
            break;
        case 0:
        case 1:
            m_pUnk560->PlayAnimation(s_strWalkSoaked.m_oString);
            break;
        case 0x84:
            if (m_iUnk174 != 1)
                m_pAnimD0->KillAllAnimations();
            break;
        case 0x90:
            m_iUnk598 = 0;
            if (!m_pUnk560->Unk7F020E64(s_strFall.m_oString))
                m_pUnk560->PlayAnimation(s_strFall.m_oString);
            break;
        case 0x91:
            if (!m_pUnk560->Unk7F020E64(s_strWaterbomb.m_oString))
                m_pUnk560->PlayAnimation(s_strWaterbomb.m_oString);
            break;
        }
    } else if (m_iUnk174 == 0) {
        TBOOL bMoving = m_oComponents.m_pMotor->Unk11() >= lbl_801959EC;
        if (a_iUnk == 2 && ASSeqController::IsSingletonCreated() == TTRUE &&
            !ASSeqController::ms_pSingleton->Unk7F23AC40() && m_pUnk320 == TNULL) {
            if (!m_pAnimD0->Unk7F020E64(s_strIdleKarate.m_oString))
                m_pAnimD0->PlayAnimation(s_strIdleKarate.m_oString);
        } else if (a_iUnk == 0x14 && !bMoving) {
            if (!m_pAnimD0->Unk7F020E64(lbl_801970F0))
                m_pAnimD0->PlayAnimation(lbl_801970F0);
        } else if (a_iUnk == 0x16 && !bMoving) {
            if (!m_pAnimD0->Unk7F020E64(lbl_801970D0))
                m_pAnimD0->PlayAnimation(lbl_801970D0);
        } else if (a_iUnk == 0x17 && !bMoving) {
            if (!m_pAnimD0->Unk7F020E64(lbl_801970DC))
                m_pAnimD0->PlayAnimation(lbl_801970DC);
        } else {
            APlayerEntity::Unk7F07C2F0(a_iUnk);
        }
    } else {
        APlayerEntity::Unk7F07C2F0(a_iUnk);
    }
}

void ABob::Unk7F08E640(TINT a_iSoaked)
{
    m_iUnk55C = a_iSoaked;
    if (a_iSoaked == 0) {
        m_oListenerD4.Disconnect();
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
        }
        m_oListener210.Disconnect();
        m_oListener210.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F07B314, 0);
        m_pAnimD0->KillAllAnimations();
        m_pUnk560->KillAllAnimations();
        m_pAnimD0->Unk7F021188(1);
        m_pUnk560->Unk7F021188(0);
        if (m_pUnk594 != TNULL) {
            m_pUnk594->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
            m_pUnk594 = TNULL;
        }
        Unk7F0803DC(m_iUnk5AC);
        Unk7F084810(2, -1.0f);
    } else if (a_iSoaked == 1) {
        m_oListenerD4.Disconnect();
        {
            TRef<AModelInstance> oModel(m_pUnk560->GetModelRef());
            m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
        }
        m_oListener210.Disconnect();
        m_oListener210.Connect(&m_pUnk560->m_oEmitter44, this, Unk7F07B314, 0);
        m_pAnimD0->KillAllAnimations();
        m_pAnimD0->Unk7F021188(0);
        m_pUnk560->Unk7F021188(1);
        m_iUnk5AC = m_iUnk174;
        Unk7F0803DC(2);
        AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80196F3C, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        m_pUnk594 = pSystem ? pSystem->GetEmitter(lbl_80196F3C) : TNULL;
        Unk7F08DCC4();
    }
    Unk7F084810(2, -1.0f);
}

TINT ABob::Unk7F084614()
{
    if (ANTWorldEntityAnimated::Unk7F084614() != 0
        || (m_pUnk560 != TNULL && (m_pUnk560->GetModelInstance()->m_uiUnk14 & 1)))
        return 1;
    return 0;
}

TBOOL ABob::Unk7F08E9F0()
{
    ANTWorldEntity *pEntity = TNULL;
    if (!Unk7F07B170())
        pEntity = Unk7F0A0CE8(8, 0);
    if (pEntity == TNULL || !pEntity->IsExactly(&APropWater::ms_oClass)
        || pEntity->m_fUnk80 <= TVector4::Distance(pEntity->m_vTranslation, m_vTranslation))
        return TFALSE;
    APropWater *pWater = (APropWater *)pEntity;
    TBOOL bActive = TFALSE;
    if (pWater->m_iUnk11C != 0)
        bActive = pWater->m_iUnk160 == 0;
    if (bActive)
        return TTRUE;
    return TFALSE;
}

void ABob::Unk7F084690()
{
    if (m_iUnk55C == 1) {
        Unk7F08E640(0);
        m_fUnk384 = 0.0f;
        m_iUnk568 = 0;
        m_iUnk564 = 0;
        m_iUnk31C = 0;
        m_iUnk380 = 0;
        if (m_iUnk5B0 != -1) {
            TUnk801956B8::ms_pSingleton->Unk7F02F6A8(m_iUnk5B0);
            m_iUnk5B0 = -1;
        }
    } else if (m_iUnk55C == 0) {
        m_pAnimD0->KillAllAnimations();
        m_iUnk31C = 0;
        m_iUnk380 = 0;
        m_fUnk384 = 0.0f;
    }
    APlayerEntity::Unk7F084690();
}

void ABob::Unk7F08461C(TINT a_iUnk)
{
    APlayerEntity::Unk7F08461C(a_iUnk);
    if (m_oComponents.m_pUnk14->m_iUnk10 == 0)
        Unk7F0A76EC(a_iUnk);
}

void ABob::Unk7F0A76EC(TINT a_iUnk)
{
    switch (m_iUnk174) {
    case 1:
        ((AWeapon *)m_pUnk548)->Unk7F18B490(a_iUnk);
        break;
    case 3:
        ((AWeapon *)m_pUnk554)->Unk7F18B490(a_iUnk);
        break;
    case 0:
        ((AWeapon *)m_pUnk550)->Unk7F18B490(Unk7F084614());
        break;
    }
}

void ABob::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    if (Unk7F0A6934(a_iState, a_fTime))
        return;
    if (m_iUnk56C != 0 && a_iState != 0x84)
        return;
    if (m_iUnk55C == 0) {
        APlayerEntity::Unk7F084810(a_iState, a_fTime);
        return;
    }
    if (a_iState != Unk7F084624() && a_iState == 0x83)
        Unk7F084690();
    if (a_iState == 0x90) {
        m_oComponents.m_pMotor->Unk26();
        m_oComponents.m_pMotor->Unk41(TTRUE);
        m_oComponents.m_pMotor->Unk18(TVector4::VEC_ZERO);
        m_oComponents.m_pMotor->Unk39(TTRUE);
        m_oComponents.m_pMotor->Unk37(1);
    }
    if (a_iState != 3 && a_iState != 0x81 && a_iState != 0xB)
        m_oComponents.m_pMotor->Unk7F0BB174(1);
    if ((TUINT32)(a_iState - 0xF) > 1)
        APlayerEntity::Unk7F084810(a_iState, a_fTime);
}

void ABob::Unk7F0A3240()
{
    switch (m_iUnk174) {
    case 1: {
        m_pAnimD0->Unk7F020DF4(s_strWandCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strWandCharged.m_oString);
        TBOOL bCharged = ((AWeaponBubbleWand *)m_pUnk548)->m_pUnk1C != TNULL;
        if (bCharged) {
            ((AWeaponBubbleWand *)m_pUnk548)->Unk7F18D39C();
            m_pUnk320 = TNULL;
            m_iUnk344 = 0;
            Unk7F082B04(m_vUnk330);
            Unk7F0827A0();
            m_pUnk20->m_vUnk20 = m_vUnk330;
            m_pUnk20->m_vUnk10 = m_vTranslation;
        }
        break;
    }
    case 3:
        m_pAnimD0->Unk7F020DF4(s_strSpatulaCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strSpatulaCharged.m_oString);
        break;
    case 0:
        m_pAnimD0->Unk7F020DF4(s_strKarateCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strKarateCharged.m_oString);
        if (m_pAnimD0->Unk7F020E64(s_strKarateKick.m_oString) == 0)
            ((AWeaponFoamGloves *)m_pUnk550)->m_iUnk24 = 0;
        break;
    }
    if (Unk7F084624() != 0x85 && Unk7F084624() != 0x92)
        m_oComponents.m_pMotor->Unk37(0);
    APlayerEntity::Unk7F0A3240();
}

void ABob::Unk7F09C968(TINT a_iUnk)
{
    if (m_iUnk55C == 0 && a_iUnk != 0 && Unk7F084624() != 0x85 && Unk7F084624() != 0x92)
        m_oComponents.m_pMotor->Unk37(0);
    APlayerEntity::Unk7F09C968(a_iUnk);
}

TBOOL ABob::Unk7F0A3260()
{
    if (m_iUnk55C == 0)
        return APlayerEntity::Unk7F0A3260();
    TBOOL bResult = TFALSE;
    if (m_iUnk598 != 0 && Unk7F08FB54())
        bResult = TTRUE;
    return bResult;
}

TBOOL ABob::Unk7F0A3BDC()
{
    TBOOL bBusy = TFALSE;
    if (m_iUnk174 == 2) {
        TBOOL bActive = TFALSE;
        if (m_iUnk564 != 0 || m_iUnk568 != 0 || m_iUnk55C == 1)
            bActive = TTRUE;
        if (bActive == TTRUE)
            bBusy = TTRUE;
    }
    TBOOL bResult = TFALSE;
    if (APlayerEntity::Unk7F0A3BDC())
        bResult = bBusy ^ 1;
    return bResult;
}

void ABob::Unk7F08F1C8(TINT a_iUnk)
{
    ANTWorldEntity *pEntity = TNULL;
    if (!Unk7F07B170() || a_iUnk == 1)
        pEntity = Unk7F0A0CE8(8, 0);
    if (pEntity == TNULL
        || pEntity->m_fUnk80 <= TVector4::Distance(pEntity->m_vTranslation, m_vTranslation) - m_fUnk80)
        return;
    APropWater *pWater = (APropWater *)pEntity;
    TBOOL bActive = TFALSE;
    if (pWater->m_iUnk11C != 0)
        bActive = pWater->m_iUnk160 == 0;
    if (!bActive)
        return;
    if (a_iUnk == 0)
        pEntity->Unk7F084650((void *)((TUINT8 *)this + 0x18), 0x85, TNULL);
    else if (a_iUnk == 1)
        pEntity->Unk7F084650((void *)((TUINT8 *)this + 0x18), 0x86, TNULL);
}

TBOOL ABob::Unk7F08F2E0()
{
    TBOOL bResult = TFALSE;
    if ((Unk7F08E9F0() || lbl_801959E8 != 0) && m_oComponents.m_pMotor->Unk15() != 0
        && Unk7F084624() != 0x84) {
        TUnk80195C40 *pWeapons = TUnk80195C40::ms_pSingleton;
        if (pWeapons->Unk7F19620C(TUnk80195C40::Unk7F196500(5), 5) == 1)
            bResult = TTRUE;
    }
    return bResult;
}

TINT ABob::Unk7F07EB70(TINT a_iMode)
{
    switch (a_iMode) {
    case 0x85:
    case 0x86:
        return 0x2B;
    default:
        return -1;
    }
}

TFLOAT ABob::Unk158()
{
    return TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk17C;
}

void ABob::Unk7F07A364(TFLOAT a_fDeltaTime)
{
    ANTCharEntity::Unk7F07A364(a_fDeltaTime);
    ((AWeapon *)m_pUnk548)->Unk7F18B468()->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    TFLOAT fScale = m_fUnk240; ((AWeaponFoamGloves *)m_pUnk550)->Unk7F190778(fScale);
    ((AWeapon *)m_pUnk554)->Unk7F18B468()->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
}

void ABob::Unk7F0A7654()
{
    ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iUnk3C8);
}

void ABob::Unk7F084708()
{
    TMatrix44 oHead;
    TMatrix44 oMatrix1;
    TMatrix44 oMatrix2;
    switch (m_iUnk174) {
    case 1:
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05C214(m_iUnk540, oHead);
        }
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->m_pUnk04->GetLocalMatrixImp(oMatrix1);
        }
        oMatrix2 = Multiply(oMatrix1, oHead);
        ((AWeaponBubbleWand *)m_pUnk548)->Unk7F18D47C(oMatrix2);
        break;
    case 3: {
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk540, oHead);
        }
        TINT iLocator = ((AWeapon *)m_pUnk554)->Unk7F18B468()->Unk7F05C1C0(TString8("c_locator01"));
        ((AWeapon *)m_pUnk554)->Unk7F18B468()->Unk7F05C214(iLocator, oMatrix2);
        oHead.Unk7F293218(g_fHalfPi);
        oHead.Unk7F293358(g_fPi);
        oMatrix1 = Multiply(oHead, oMatrix2);
        ((AWeapon *)m_pUnk554)->Unk7F18B468()->Unk7F05BBDC(oMatrix1);
        break;
    }
    case 0:
        ((AWeaponFoamGloves *)m_pUnk550)->Unk7F190DB8();
        break;
    }
    APlayerEntity::Unk7F084708();
}

TBOOL ABob::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    if (APlayerEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3) == TTRUE) {
        if (a_iUnk1 != 0) {
            if (m_iUnk55C == 1) {
                m_iUnk568 = 0;
                m_iUnk564 = 0;
                m_iUnk56C = 0;
                ((AWeaponWaterSpray *)m_pUnk54C)->Unk7F19CB40();
                Unk7F08E640(0);
                m_fUnk15C = 3.0f;
                if (m_iUnk5B0 != -1) {
                    TUnk801956B8::ms_pSingleton->Unk7F02F6A8(m_iUnk5B0);
                    m_iUnk5B0 = -1;
                }
            }
            switch (m_iUnk174) {
            case 0:
                ((AWeapon *)m_pUnk550)->Unk7F18B490(TFALSE);
                break;
            case 1:
                ((AWeapon *)m_pUnk548)->Unk7F18B490(TFALSE);
                break;
            case 3:
                ((AWeapon *)m_pUnk554)->Unk7F18B490(TFALSE);
                break;
            }
        } else {
            switch (m_iUnk174) {
            case 0:
                ((AWeapon *)m_pUnk550)->Unk7F18B490(TTRUE);
                break;
            case 1:
                ((AWeapon *)m_pUnk548)->Unk7F18B490(TTRUE);
                break;
            case 3:
                ((AWeapon *)m_pUnk554)->Unk7F18B490(TTRUE);
                break;
            }
        }
        return TTRUE;
    }
    return TFALSE;
}

TFLOAT ABob::Unk7F082CE0() { return 0.5f; }

TBOOL ABob::Unk7F0A7708()
{
    if (m_iUnk55C == 0 && Unk7F08F2E0() == 1)
        return TTRUE;
    return TFALSE;
}

void ABob::Unk7F0A7710(TINT a_iUnk)
{
    if (a_iUnk != 1 && m_iUnk55C == 0) {
        m_oComponents.m_pMotor->Unk26();
        m_pAnimD0->PlayAnimation(s_strSwappose.m_oString);
        Unk7F08F1C8(0);
    }
}

TBOOL ABob::Unk7F08FB54()
{
    TUnk80195C40 *pWeapons = TUnk80195C40::ms_pSingleton;
    TINT r = pWeapons->Unk7F196290(pWeapons->Unk7F196500(5), 5);
    return r == 1 || r == 2;
}

TBOOL ABob::Unk7F0804A0()
{
    return Unk7F084624() != 0x8F;
}

const TCHAR *ABob::Unk195()
{
    return "Bob";
}

TINT ABob::Unk7F0A771C()
{
    switch (m_iUnk174) {
    case 0:
        return 1;
    case 1:
    case 3:
        return 2;
    }
    return 0;
}

TINT ABob::Unk7F0A7724(TINT a_iUnk)
{
    switch (m_iUnk174) {
    case 0:
        if (a_iUnk == 0) {
            m_pAnimD0->PlayAnimation(s_strKarate01.m_oString);
            return 1;
        }
        break;
    case 1:
    case 3:
        switch (a_iUnk) {
        case 0:
            m_pAnimD0->PlayAnimation(s_strAmusing01.m_oString);
            return 1;
        case 1:
            m_pAnimD0->PlayAnimation(s_strAmusing02.m_oString);
            Unk7F0A76EC(0);
            return 1;
        }
        break;
    }
    return 0;
}

TBOOL ABob::Unk7F0A56A8()
{
    if (m_iUnk55C == 1 || m_pAnimD0->Unk7F020E64(s_strSwappose.m_oString) != 0)
        return TFALSE;
    return APlayerEntity::Unk7F0A56A8();
}

TBOOL ABob::Unk7F09CFE4()
{
    if (m_iUnk55C == 1 || m_pAnimD0->Unk7F020E64(s_strSwappose.m_oString) != 0)
        return TFALSE;
    return APlayerEntity::Unk7F09CFE4();
}

void ABob::Unk7F0A7704()
{
    ASoundManager::ms_pSingleton->Unk7F03CE84(0xAD, *(const TVector3 *)((TUINT8 *)this + 0x60), -1.0f);
}

void Unk7F08FDEC(TUnk7F08FDEC *a_pObject)
{
    for (TINT i = 0; i < a_pObject->m_iUnk8; i++) {
    }
    a_pObject->m_iUnk8 = 0;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT ABob_StrippedConstant()
{
    return -1.0f;
}

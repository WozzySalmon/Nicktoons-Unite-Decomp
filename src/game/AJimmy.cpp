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
#include "game/AAnimatableObject.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F074AB4.h"
#include "game/AActorComponent.h"

extern TINT lbl_80195920 __asm__("lbl_80195920");
extern TPString8 lbl_801970C0 __asm__("lbl_801970C0");
extern TPString8 lbl_801970C8 __asm__("lbl_801970C8");
extern TPString8 lbl_801970F8 __asm__("lbl_801970F8");
extern TPString8 lbl_80196F48 __asm__("lbl_80196F48");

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

static TPString8Static s_strAirBlastCharging = "airBlast_CHARGING";
static TPString8Static s_strAirBlastCharged = "airBlast_CHARGED";
static TPString8Static s_strAirBlastFireCharged = "airBlast_FIRE_CHARGED";
static TPString8Static s_strAirBlastFire = "airBlast_FIRE";
static TPString8Static s_strQBackFire01 = "qBack_FIRE01";
static TPString8Static s_strQBackFire02 = "qBack_FIRE02";
static TPString8Static s_strQBackCharging = "qBack_CHARGING";
static TPString8Static s_strAllowSmash = "allowSmash";
static TPString8Static s_strShrinkerOverload = "shrinker_OVERLOAD";
static TPString8Static s_strShrinkerCharging = "shrinker_CHARGING";
static TPString8Static s_strShrinkerCharged = "shrinker_CHARGED";
static TPString8Static s_strShrinkerFire = "shrinker_FIRE";
static TPString8Static s_strShrinkerFireLp = "shrinker_FIRE_lp";
static TPString8Static s_strJumpAttackApexJimmy = "jumpAttack_Apex";
static TPString8Static s_strJumpAttackDownJimmy = "jumpAttack_Down";
static TPString8Static s_strJumpAttackEndJimmy = "jumpAttack_End";
static TPString8Static s_strFlareGunCharged = "flareGun_CHARGED";
static TPString8Static s_strFlareGunCharging = "flareGun_CHARGING";
static TPString8Static s_strFlareGunFire = "flareGun_FIRE";
static TPString8Static s_strFlareFire = "FlareFire";
static TPString8Static s_strEndAirBlower = "EndAirBlower";
static TPString8Static s_strBlasterRun = "Blaster_Run";
static TPString8Static s_strBlasterWalk = "Blaster_Walk";
static TPString8Static s_strBlasterIdle = "Blaster_Idle";
static TPString8Static s_strBlasterStatJumpUp = "Blaster_Stat_Jump_Up";
static TPString8Static s_strBlasterStatJumpDown = "Blaster_Stat_Jump_Down";
static TPString8Static s_strBlasterStatJumpLand = "Blaster_Stat_Jump_Land";
static TPString8Static s_strBlasterRunJumpUp = "Blaster_Run_Jump_Up";
static TPString8Static s_strBlasterRunJumpDown = "Blaster_Run_Jump_Down";
static TPString8Static s_strBlasterRunJumpLand = "Blaster_Run_Jump_Land";
static TPString8Static s_strBlasterSkid = "Blaster_Skid";
static TPString8Static s_strBlasterSkidTurn = "Blaster_Skid_Turn";
static TPString8Static s_strFlareGunRun = "FlareGun_Run";
static TPString8Static s_strFlareGunWalk = "FlareGun_Walk";
static TPString8Static s_strFlareGunIdle = "FlareGun_Idle";
static TPString8Static s_strFlareGunRunJumpUp = "FlareGun_Run_Jump_Up";
static TPString8Static s_strFlareGunStatJumpUp = "FlareGun_Stat_Jump_Up";
static TPString8Static s_strFlareGunStatJumpDown = "FlareGun_Stat_Jump_Down";
static TPString8Static s_strFlareGunStatJumpLand = "FlareGun_Stat_Jump_Land";
static TPString8Static s_strFlareGunRunJumpDown = "FlareGun_Run_Jump_Down";
static TPString8Static s_strFlareGunRunJumpLand = "FlareGun_Run_Jump_Land";
static TPString8Static s_strFlareGunSkid = "FlareGun_Skid";
static TPString8Static s_strFlareGunSkidTurn = "FlareGun_Skid_Turn";
static TPString8Static s_strAmusingAb01 = "amusing_AB01";
static TPString8Static s_strAmusingFg01 = "amusing_FG01";
static TPString8Static s_strSkid = "skid";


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

void AJimmy::Unk7F099D9C()
{
    TUnk80195C40 *pCounters = TUnk80195C40::ms_pSingleton;
    pCounters->Unk7F19620C(TUnk80195C40::Unk7F196500(9), 9);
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

// Unit 0x7F090440-0x7F0958F0: ADanny (include/game/ADanny.cpp).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x80056AF8), so the file includes
// it or a header that does.
#include "toshi/TRenderName.h"
#include "game/ADanny.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ASoundManager.h"
#include "game/AShieldDanny.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponPhaseShift.h"
#include "game/TUnk7F0AEAF8.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D40.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"
#include "game/AEntityHash.h"
#include "game/TUnk801958E8.h"
#include "game/ADannyBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/TUnk7F074AB4.h"
#include "toshi/T2SList.h"
#include "game/TUnk80195718.h"

extern TBOOL Unk7F074A60(TINT);

// The pooled animation names of this unit, in the order of its static
// initialiser (their addresses are in config/GNOE78/symbols.txt).


extern TINT lbl_80195920 __asm__("lbl_80195920");
extern TPString8 lbl_80196F0C __asm__("lbl_80196F0C");
extern TPString8 lbl_80196F10 __asm__("lbl_80196F10");
extern TUINT8 lbl_80196F48[] __asm__("lbl_80196F48");
extern TUINT8 lbl_801970F8[] __asm__("lbl_801970F8");

extern TFLOAT lbl_801959F8 __asm__("lbl_801959F8");
extern TFLOAT lbl_801984EC __asm__("lbl_801984EC");
// A .bss object whose first float Unk7F09B9C8 reads. ProDG reaches it with
// lis/addi, not through r13, so it is bigger than 8 bytes; a vector is a guess.
extern TVector4 lbl_8012DC08 __asm__("lbl_8012DC08");

static TPString8Static s_strGhostFistCharging = "ghostfist_CHARGING";
static TPString8Static s_strGhostFistChargingO = "ghostfist_CHARGINGo";
static TPString8Static s_strGhostFistCharged = "ghostfist_CHARGED";
static TPString8Static s_strGhostFistChargedO = "ghostfist_CHARGEDo";
static TPString8Static s_strGhostFist2Charging = "ghostfist2_CHARGING";
static TPString8Static s_strGhostFist2ChargingO = "ghostfist2_CHARGINGo";
static TPString8Static s_strGhostFist2Charged = "ghostfist2_CHARGED";
static TPString8Static s_strGhostFist2ChargedO = "ghostfist2_CHARGEDo";
static TPString8Static s_strGhostWailAttack = "ghostwail_ATTACK";
static TPString8Static s_strGhostWailAttackStart = "ghostwail_ATTACK_START";
static TPString8Static s_strGhostWailAttackEnd = "ghostwail_ATTACK_END";
static TPString8Static s_strOvershadow = "overshadow";
static TPString8Static s_strOvershadowStartMove = "OvershadowStartMove";
static TPString8Static s_strThermosStart = "thermos_START";
static TPString8Static s_strThermosLoop = "thermos_LOOP";
static TPString8Static s_strThermosEnd = "thermos_END";
static TPString8Static s_strJumpAttackApex = "jumpAttack_Apex";
static TPString8Static s_strJumpAttackDown = "jumpAttack_Down";
static TPString8Static s_strJumpAttackEnd = "jumpAttack_End";
static TPString8Static s_strEndGhostFist = "EndGhostFist";
static TPString8Static s_strEndGhostFistOverlay = "EndGhostFistOverlay";
static TPString8Static s_strComboRight = "combo_right";
static TPString8Static s_strComboRight2 = "combo_right2";
static TPString8Static s_strComboRight2O = "combo_right2_o";
static TPString8Static s_strComboLeft = "combo_left";
static TPString8Static s_strComboKick = "combo_kick";
static TPString8Static s_strComboKick2 = "combo_kick2";
static TPString8Static s_strCanCombo2 = "CanCombo2";
static TPString8Static s_strCanCombo3 = "CanCombo3";
static TPString8Static s_strComboKickEnd = "ComboKickEnd";
static TPString8Static s_strAmusing01 = "amusing_01";
static TPString8Static s_strAmusing02 = "amusing_02";
static TPString8Static s_strReleaseGhostRight = "ReleaseGhostRight";
static TPString8Static s_strReleaseGhostLeft = "ReleaseGhostLeft";
static TPString8Static s_strReleaseGhostKick = "ReleaseGhostKick";
static TPString8Static s_strReleaseGhostKick2 = "ReleaseGhostKick2";
static TPString8Static s_strPhaseJump = "phasejump";

TDEFINE_CLASS(ADanny, APlayerEntity, 0x10000, 16);

ADanny::ADanny()
    : APlayerEntity(3, lbl_80195920 != 0 ? lbl_80196F10 : lbl_80196F0C)
    , m_iUnk540(0)
    , m_iUnk544(-1)
    , m_iUnk548(-1)
    , m_iUnk54C(-1)
    , m_iUnk550(-1)
    , m_iUnk560(0)
    , m_iUnk564(0)
    , m_iUnk568(0)
    , m_iUnk56C(0)
    , m_iUnk570(0)
    , m_fUnk574(0.0f)
    , m_pUnk578(TNULL)
    , m_fUnk57C(0.0f)
    , m_iUnk580(0)
    , m_pUnk584(TNULL)
    , m_iUnk588(1)
{
    m_iUnk17C = TUnk8019599C::ms_pSingleton->m_pUnk00->m_iUnk04;
    m_iUnk180 = m_iUnk17C;
    Unk7F079494();
    Unk7F0794EC();
    Unk7F079564();
    Unk7F082720();
    Unk7F09FC4C(0);
    // Not decompiled past this point: the original is 0x838 bytes. It goes on
    // to create the ghost fist, the phase shift, TUnk7F19428C, two
    // TUnk7F1E6BEC helpers, a TUnk7F1E5D34 and the AShieldDanny, and looks up
    // the locator bones.
}

ADanny::~ADanny()
{
    if (m_pUnk3A8)
        delete m_pUnk3A8;
    if (m_pUnk3B4)
        m_pUnk3B4->Unk7F1E5FC0(3);
    if (m_pUnk3B0)
        delete m_pUnk3B0;
    if (m_pUnk584)
        delete m_pUnk584;
    if (m_pUnk554)
        delete m_pUnk554;
    if (m_pUnk558)
        delete m_pUnk558;
    if (m_pUnk55C)
        delete m_pUnk55C;
}

void *ADanny::Unk7F079730()
{
    ADannyBehaviour *pBehaviour = (ADannyBehaviour *)ADannyBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter((T2GenericSList::Node *)((TUINT8 *)this + 0x28));
    ((TUnk7F074AC0 *)((TUINT8 *)this + 0x9C))->Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ADanny::Unk7F0797A4()
{
    APlayerSchedule *pSchedule = (APlayerSchedule *)APlayerSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter((T2GenericSList::Node *)((TUINT8 *)this + 0x28));
    ((TUnk7F074AC0 *)((TUINT8 *)this + 0x9C))->Unk7F074AB4(pSchedule);
}

void ADanny::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x960 bytes.
}

void ADanny::Unk7F079990()
{
    APlayerEntity::Unk7F079990();
}

void ADanny::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    // Not decompiled yet: the original is 0x634 bytes.
}

void ADanny::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Not decompiled yet: the original is 0x8BC bytes.
}

void ADanny::Unk7F0927B8()
{
    switch (m_iUnk174) {
    case 0:
    case 1:
        m_iUnk56C = 2;
        if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0), 0) <= 1) {
            if (Unk7F084624() == 2)
                m_pAnimD0->PlayAnimation(s_strGhostFistCharged.m_oString);
            else
                m_pAnimD0->PlayAnimation(s_strGhostFistChargedO.m_oString);
        } else {
            if (Unk7F084624() == 2)
                m_pAnimD0->PlayAnimation(s_strGhostFist2Charged.m_oString);
            else
                m_pAnimD0->PlayAnimation(s_strGhostFist2ChargedO.m_oString);
        }
        break;
    }
}

void ADanny::Unk7F0A76E8()
{
    switch (m_iUnk174) {
    case 0:
    case 1: {
        // Near miss (3 instructions longer): the original's model references
        // sit after both vectors in the frame, and it copies the translations
        // straight to the stack instead of through a register.
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk544, oMatrix);
        }
        TVector4 vRight = oMatrix.GetTranslation();
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iUnk548, oMatrix);
        }
        TVector4 vLeft = oMatrix.GetTranslation();
        m_pUnk554->Unk7F1934CC(vRight, vLeft);
        m_iUnk56C = 1;
        m_iUnk31C = 2;
        if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0), 0) <= 1) {
            if (Unk7F084624() == 2)
                m_pAnimD0->PlayAnimation(s_strGhostFistCharging.m_oString);
            else
                m_pAnimD0->PlayAnimation(s_strGhostFistChargingO.m_oString);
        } else {
            if (Unk7F084624() == 2)
                m_pAnimD0->PlayAnimation(s_strGhostFist2Charging.m_oString);
            else
                m_pAnimD0->PlayAnimation(s_strGhostFist2ChargingO.m_oString);
        }
        break;
    }
    }
}

TBOOL ADanny::Unk7F09C768(TINT a_iUnk)
{
    if ((m_iUnk174 == 0 && m_iUnk570 != 3) || m_iUnk174 == 2 ||
        (m_iUnk174 == 1 && m_iUnk570 != 3))
        return APlayerEntity::Unk7F09C768(a_iUnk);
    return 0;
}

void ADanny::Unk7F0A76E4(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x44C bytes.
}

TBOOL ADanny::Unk7F0803DC(TINT a_iState)
{
    Unk7F0A43A4();
    if (m_pUnk44C)
        Unk7F0A5E1C();
    switch (a_iState) {
    case 1:
        m_pUnk444 = m_pUnk554;
        Unk7F09443C(1);
        Unk7F0A433C(0x86, TUnk80195718::ms_pSingleton->m_pUnk0->m_fUnk0C);
        break;
    case 0:
    case 2:
        m_pUnk444 = m_pUnk554;
        Unk7F09443C(0);
        break;
    default:
        m_pUnk444 = m_pUnk554;
        Unk7F09443C(0);
        break;
    }
    return APlayerEntity::Unk7F0803DC(a_iState);
}

void ADanny::Unk7F084798(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    if (Unk7F084688() != 0)
        return;
    if (Unk7F08045C() != 0)
        return;
    m_pUnk554->Unk7F18BA1C();
    m_iUnk380 = 0;
    m_iUnk56C = 0;
    m_iUnk570 = 0;
    m_iUnk31C = 0;
    m_fUnk384 = 0.0f;
    m_pAnimD0->Unk7F020DF4(s_strGhostFistCharging.m_oString);
    m_pAnimD0->Unk7F020DF4(s_strGhostFistChargingO.m_oString);
    m_pAnimD0->Unk7F020DF4(s_strGhostFistChargedO.m_oString);
    m_pAnimD0->Unk7F020DF4(s_strGhostFistCharged.m_oString);
    m_pAnimD0->Unk7F020DF4(s_strGhostFist2Charging.m_oString);
    m_pAnimD0->Unk7F020DF4(s_strGhostFist2ChargingO.m_oString);
    m_pAnimD0->Unk7F020DF4(s_strGhostFist2ChargedO.m_oString);
    m_pAnimD0->Unk7F020DF4(s_strGhostFist2Charged.m_oString);
    Unk7F093BDC();
    APlayerEntity::Unk7F084798(a_iUnk1, a_iUnk2, a_iUnk3);
}

void ADanny::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x370 bytes.
}

void ADanny::Unk7F0A76F8()
{
    if (m_iUnk31C != 1)
        return;
    if (m_iUnk174 == 2 && !m_pAnimD0->Unk7F020E64(s_strGhostWailAttack.m_oString)
        && !m_pAnimD0->Unk7F020E64(s_strGhostWailAttackStart.m_oString)) {
        if (!m_pAnimD0->Unk7F020E64(s_strGhostWailAttackEnd.m_oString))
            m_iUnk31C = 0;
    }
    // Near miss: ProDG folds this test into one unsigned compare; the
    // original compares with 0 and with 1 separately.
    if ((m_iUnk174 == 0 || m_iUnk174 == 1)
        && !m_pAnimD0->Unk7F020E64(s_strComboRight.m_oString)
        && !m_pAnimD0->Unk7F020E64(s_strComboRight2.m_oString)
        && !m_pAnimD0->Unk7F020E64(s_strComboRight2O.m_oString)
        && !m_pAnimD0->Unk7F020E64(s_strComboLeft.m_oString)
        && !m_pAnimD0->Unk7F020E64(s_strComboKick.m_oString)) {
        if (!m_pAnimD0->Unk7F020E64(s_strComboKick2.m_oString))
            m_iUnk31C = 0;
    }
}

void ADanny::Unk7F084690()
{
    m_pAnimD0->Unk7F0210AC();
    m_iUnk31C = 0;
    m_iUnk570 = 0;
    m_iUnk380 = 0;
    m_fUnk384 = 0.0f;
    if (m_pUnk55C)
        Unk7F093BDC();
    APlayerEntity::Unk7F084690();
}

void ADanny::Unk7F0A3240()
{
    m_iUnk56C = 0;
    switch (m_iUnk174) {
    case 0:
    case 1:
    case 2:
        m_pUnk554->Unk7F18BA1C();
        m_pUnk55C->Unk7F18BA1C();
        m_pAnimD0->Unk7F020DF4(s_strGhostFistCharging.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strGhostFistChargingO.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strGhostFistChargedO.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strGhostFistCharged.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strGhostFist2Charging.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strGhostFist2ChargingO.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strGhostFist2ChargedO.m_oString);
        m_pAnimD0->Unk7F020DF4(s_strGhostFist2Charged.m_oString);
        break;
    }
    APlayerEntity::Unk7F0A3240();
}

void ADanny::Unk7F09B9C8(TINT a_iUnk)
{
    if (m_pUnk44C != TNULL && a_iUnk == 0) {
    TVector4 vPos = m_pUnk44C->m_vTranslation;
    TVector4 *pOther = m_pUnk44C->Unk7F084640();
    vPos.y -= pOther->y + pOther->y + Unk7F084640()->y + lbl_8012DC08.x;
    if (TUnk801958E8::ms_pSingleton->Unk7F062DA0(vPos, Unk7F084640(), m_pUnk20, TNULL, 0, -0xB1, 0x27) == TNULL) {
        if (m_pUnk44C == TNULL || m_iUnk454 == 0)
            Unk7F0A5E1C();
    }
    } else {
        APlayerEntity::Unk7F09B9C8(a_iUnk);
    }
}

void ADanny::Unk7F0A2D5C()
{
    if (!m_pUnk44C)
        APlayerEntity::Unk7F0A2D5C();
}

TINT ADanny::Unk7F09D14C(TINT a_iOn, TINT a_iRetry)
{
    if (m_pUnk44C)
        return 0;
    return APlayerEntity::Unk7F09D14C(a_iOn, a_iRetry);
}

void ADanny::Unk7F09C968(TINT a_iUnk)
{
    if (m_pUnk44C == TNULL) {
        if ((m_iUnk570 == 1 || m_iUnk570 == 2) && a_iUnk == 1) {
            m_iUnk380 = 0;
            if (m_iUnk3B8 == 1)
                Unk7F0A3240();
            Unk7F09D298(0);
        } else {
            APlayerEntity::Unk7F09C968(a_iUnk);
        }
        TINT iCharging = Unk7F093B6C();
        if (iCharging == 1) {
            if (a_iUnk == 0 && Unk7F0A0C94(TUnk80195C40::ms_pSingleton->Unk7F1965B0(3, 1))) {
                m_iUnk31C = iCharging;
                m_pUnk16C = Unk7F0A0CE8(10, 0);
                m_pAnimD0->PlayAnimation(s_strGhostWailAttackStart.m_oString);
                Unk7F084810(0x8A, -1.0f);
                m_pUnk55C->Unk7F1947B4(1);
                m_oComponents.m_pMotor->Unk37(1);
                m_oComponents.m_pMotor->Unk43(0);
            }
        } else if (a_iUnk == 1 && m_iUnk174 == 2) {
            Unk7F093BDC();
        }
    } else {
        APlayerEntity::Unk7F09C968(a_iUnk);
    }
}

TINT ADanny::Unk7F093B6C()
{
    TINT iState = Unk7F084624();
    if (m_iUnk174 == 2 && (Unk7F074A60(iState) != 0 || iState == 2))
        return 1;
    return 0;
}

void ADanny::Unk7F093BDC()
{
    if (m_pUnk55C->m_iUnk20 != 0) {
        m_pUnk55C->Unk7F194364();
        if (m_pAnimD0->Unk7F020E64(s_strGhostWailAttack.m_oString) == 1) {
            m_pAnimD0->Unk7F020DF4(s_strGhostWailAttack.m_oString);
            m_pAnimD0->PlayAnimation(s_strGhostWailAttackEnd.m_oString);
            m_pUnk55C->Unk7F194370();
            m_oComponents.m_pMotor->Unk37(0);
            m_oComponents.m_pMotor->Unk43(1);
            Unk7F084810(2, -1.0f);
            m_iUnk31C = 0;
        } else {
            m_pAnimD0->Unk7F020DF4(s_strGhostWailAttackStart.m_oString);
            if (Unk7F084624() == 0x8A)
                Unk7F084810(2, -1.0f);
            m_pUnk55C->Unk7F1947B4(0);
            m_oComponents.m_pMotor->Unk37(0);
            m_oComponents.m_pMotor->Unk43(1);
        }
        m_iUnk31C = 0;
    }
}

TFLOAT ADanny::Unk7F093D6C()
{
    if (m_pUnk44C)
        return m_pUnk44C->m_fUnk15C + m_pUnk44C->m_fUnk15C * m_pUnk44C->m_fUnk160;
    return m_fUnk15C + m_fUnk15C * m_fUnk160;
}

TFLOAT ADanny::Unk7F093D98()
{
    if (m_pUnk44C)
        return m_pUnk44C->m_fUnk158 + m_pUnk44C->m_fUnk158 * m_pUnk44C->m_fUnk160;
    return m_fUnk158 + m_fUnk158 * m_fUnk160;
}

TINT ADanny::Unk7F084624()
{
    if (m_pUnk44C)
        return m_pUnk44C->Unk7F084624();
    return m_iUnk88;
}

void ADanny::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    // Not decompiled yet: the original is 0x57C bytes.
}

void ADanny::Unk7F07C2F0(TINT a_iUnk)
{
    TBOOL bHandled = TFALSE;
    switch (a_iUnk) {
    case 19:
        if (!m_pAnimD0->Unk7F020E64(s_strOvershadow.m_oString))
            m_pAnimD0->PlayAnimation(s_strOvershadow.m_oString);
        bHandled = TTRUE;
        break;
    case 22:
        if (m_pUnk558->m_iUnk1C != 0) {
            if (!m_pAnimD0->Unk7F020E64(s_strPhaseJump.m_oString))
                m_pAnimD0->PlayAnimation(s_strPhaseJump.m_oString);
            bHandled = TTRUE;
        }
        break;
    }
    if (!bHandled)
        APlayerEntity::Unk7F07C2F0(a_iUnk);
}

TINT ADanny::Unk7F09443C(TINT a_iUnk)
{
    if (m_pUnk558->Unk7F197134(a_iUnk) == 0)
        return 0;
    Unk7F07F5BC(a_iUnk);
    return 1;
}

TBOOL ADanny::Unk7F0A3BDC()
{
    TBOOL bPhased = TFALSE;
    if (m_iUnk174 == 1 && Unk7F0A34A8() != 0)
        bPhased = TTRUE;
    TBOOL bResult = TFALSE;
    if (APlayerEntity::Unk7F0A3BDC() && !bPhased)
        bResult = m_uiFlags528 == 0;
    return bResult;
}

void ADanny::Unk7F0A3CFC()
{
    // Slot 85 is declared as returning a pointer (other units test it for
    // null); here the original compares it with 1.
    if ((TINT)Unk7F0803B8() == 1 && m_oComponents.m_pMotor->Unk7F0BB158() == 1)
        m_pUnk558->Unk7F1973D8();
    APlayerEntity::Unk7F0A3CFC();
}

void ADanny::Unk7F0A3D8C(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        if ((TINT)Unk7F0803B8() == 1) {
            TVector4 vVelocity;
            m_oComponents.m_pMotor->Unk17(vVelocity);
            if (!(vVelocity.y < 0.001f)) {
                if (m_pUnk558->Unk7F1973B8() == 0)
                    m_pUnk558->Unk7F197320(1);
            } else {
                m_pUnk558->Unk7F197320(0);
            }
        }
    } else if (Unk7F084624() != 0x85) {
        m_pUnk558->Unk7F197320(0);
    }
    APlayerEntity::Unk7F0A3D8C(a_iUnk);
}

TINT ADanny::Unk7F07EB70(TINT a_iMode)
{
    switch (a_iMode) {
    case 0x85:
    case 0x86:
        return 0x2A;
    default:
        return -1;
    }
}

TFLOAT ADanny::Unk158()
{
    return TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk178;
}

void ADanny::Unk7F0A7654() {}

void ADanny::Unk7F084708()
{
    APlayerEntity::Unk7F084708();
}

TINT ADanny::Unk7F0946CC()
{
    if (!Unk7F080388() || m_pUnk44C != TNULL)
        return 0;
    TINT iState = Unk7F084624();
    if ((iState != 2 && !Unk7F074A60(iState)) || m_iUnk380 == 1)
        return 0;
    TINT iValue = m_iUnk2E4;
    TBOOL bReady = iValue > Unk7F0A6908();
    if (!bReady)
        Unk7F0A41E4();
    TINT iResult = 0;
    if (TUnk80195C40::ms_pSingleton->Unk7F19620C(TUnk80195C40::Unk7F196500(1), 1) != 0 && bReady)
        iResult = 1;
    return iResult;
}

extern TFLOAT lbl_801959F4;
TBOOL ADanny::Unk7F0A7708()
{
    if (Unk7F0946CC() == 1) {
        TUnk7F095728 oCallback;
        TUINT32 uiCount;
        AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, &oCallback, 0, 500, 0, lbl_801959F4);
        return uiCount != 0;
    }
    return TFALSE;
}

void ADanny::Unk7F0A7710(TINT a_iUnk)
{
    if (a_iUnk == 1)
        return;
    if (Unk7F0946CC() == 0)
        return;
    TUnk7F095728 oCallback;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vTranslation, &uiCount, &oCallback, 0, 500, 0, lbl_801959F8);
    if (uiCount == 0)
        return;
    ANTWorldEntity *pClosest = TNULL;
    TFLOAT fClosest = lbl_801984EC;
    for (TUINT32 i = 0; i < uiCount; i++) {
        TFLOAT fDistSq = TVector4::DistanceSq(m_vTranslation, pResults[i].m_pEntity->m_vTranslation);
        if (!(fDistSq >= fClosest)) {
            pClosest = pResults[i].m_pEntity;
            fClosest = fDistSq;
        }
    }
    if (TVector4::Distance(m_vTranslation, pClosest->m_vTranslation) > m_fUnk80 + pClosest->m_fUnk80 + 0.75f)
        return;
    m_pUnk578 = pClosest;
    Unk7F084810(0x13, -1.0f);
}

TBOOL ADanny::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    // Not decompiled yet: the original is 0x59C bytes.
}

TFLOAT ADanny::Unk7F07FA60()
{
    return TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk138;
}

TFLOAT ADanny::Unk7F082CE0() { return 1.0f; }

TINT ADanny::Unk7F0803D4()
{
    TINT iRet = 0;
    if (m_iUnk31C != 0 || Unk7F084624() == 0x84 || Unk7F084624() == 0x8A)
        iRet = 1;
    return iRet;
}

TINT ADanny::Unk7F094FC0(void *a_pUnk)
{
    TINT iValue = m_iUnk2E4;
    if (iValue <= Unk7F0A6908())
        return 0;
    TINT iRet = Unk7F0A5ACC(a_pUnk);
    if (iRet == 1)
        m_fUnk450 = -1.0f;
    return iRet;
}

const TCHAR *ADanny::Unk195()
{
    return "Danny";
}

TINT ADanny::Unk7F0A771C()
{
    return 2;
}

TINT ADanny::Unk7F0A7724(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0:
        m_pAnimD0->PlayAnimation(s_strAmusing01.m_oString);
        return TTRUE;
    case 1:
        m_pAnimD0->PlayAnimation(s_strAmusing02.m_oString);
        return TTRUE;
    }
    return TFALSE;
}

void ADanny::Unk7F09FC4C(TINT a_iUnk)
{
    if (a_iUnk == 0 && m_iUnk174 == 1) {
        Unk7F0803DC(0);
        TUnk80195C40::ms_pSingleton->Unk7F19526C(3);
    }
    APlayerEntity::Unk7F09FC4C(a_iUnk);
}

void ADanny::Unk7F0A7704()
{
    ASoundManager::ms_pSingleton->Unk7F03CE84(0xAF, *(TVector3 *)&m_vTranslation, -1.0f);
}

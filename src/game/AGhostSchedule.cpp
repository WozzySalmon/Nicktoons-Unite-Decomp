// Unit 0x7F0DADD4-0x7F0DC3B4 (was game/Unk7F0DADD4.cpp):
// AGhostSchedule (include/game/AGhostSchedule.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TVector4.h"
#include "game/TUnk80195B28.h"
#include "game/AGhostSchedule.h"
#include "game/AGhost.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/AGhostBehaviour.h"
#include "game/AGhostGuard.h"
#include "game/AGhostPirateSchedule.h"
#include "game/TUnk7F0DB188Behaviour.h"
#include "game/TUnk7F0DB188Target.h"
#include "game/TUnk7F0DB188Ghost.h"
#include "game/TUnk7F0EDF34.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"

extern void Unk7F0DA3AC(TVector4 &a_rOut, AGhostBehaviour *a_pBehaviour) __asm__("fn_7F0DA3AC");
extern const TPString8 lbl_80197044 __asm__("lbl_80197044");

// Task lists (unit's own data), written out as literals.
static const TINT s_aiUnkTasks[11] = {
    54, 50, 55, 56, 4, 22, 23, 16, 9, 10, 11,
};
static const TINT s_aiSideStepTasks[9] = {
    55, 56, 4, 22, 23, 16, 9, 10, 11,
};
static const TINT s_aiHitShieldTasks[10] = {
    50, 55, 56, 4, 22, 23, 16, 9, 10, 11,
};
static const TINT s_iGhostTask = 56;
static const TINT s_iInitExorcisedTask = 53;

static const TUnk7F1C2378Pair s_aSwingAttackTasks[5] = {
    {26, 3.0f}, {32, 0.0f}, {73, 0.0f}, {76, 1.1f}, {31, 0.0f},
};
static const TUnk7F1C2378Pair s_aChargeAttackTasks[3] = {
    {26, 3.0f}, {79, 3.33f}, {31, 0.0f},
};
static const TUnk7F1C2378Pair s_aSideStepTasks[2] = {
    {75, 0.0f}, {84, 0.0f},
};
static const TUnk7F1C2378Pair s_aPossessTasks[4] = {
    {70, 0.0f}, {72, 1.2f}, {81, 0.0f}, {83, 1.17f},
};
static const TUnk7F1C2378Pair s_aHideInPropTasks[4] = {
    {70, 2.5f}, {72, 1.2f}, {82, 0.0f}, {83, 1.17f},
};
static const TUnk7F1C2378Pair s_aInitExorcisedTasks[1] = {
    {83, 1.17f},
};
static const TUnk7F1C2378Pair s_aHitShieldTasks[2] = {
    {7, 0.0f}, {85, 0.7f},
};
static const TUnk7F1C2378Pair s_aRetreatTasks[3] = {
    {7, 0.0f}, {15, 4.0f}, {34, 1.3f},
};
static const TUnk7F1C2378Pair s_aDeathTasks[3] = {
    {7, 0.0f}, {16, 1.21f}, {34, 1.02f},
};

TClass *AGhostSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostSchedule::CreateTObject() { return new AGhostSchedule(); }
TObject *AGhostSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostSchedule(); }

AGhostSchedule::AGhostSchedule()
{
    m_fUnk5C = 0.0f;
    m_fUnk60 = 0.0f;
    m_fUnk64 = 0.0f;
    m_iUnk58 = 0;
    m_vUnk70 = TVector4::VEC_ZERO;
    Unk7F1C17FC(0, s_aiUnkTasks, 0xB);
    Unk7F1C17FC(1, s_aiUnkTasks, 0xB);
    Unk7F1C17FC(4, s_aiHitShieldTasks, 0xA);
    Unk7F1C17FC(0xF, s_aiUnkTasks, 0xB);
    Unk7F1C17FC(0xD, s_aiUnkTasks, 0xB);
    Unk7F1C17FC(0x11, s_aiUnkTasks, 0xB);
    Unk7F1C17FC(0x13, &s_iInitExorcisedTask, 1);
    Unk7F0C591C(&s_iGhostTask);
}

void AGhostSchedule::InitialiseClass()
{
    g_oUnk801288B0.m_iUnk0 = 0x30;
    g_oUnk801288B0.Get(0x30)->Unk7F1C27E4(0x30, s_aSwingAttackTasks, 5, s_aiUnkTasks, 0xB, "GHOSTSCHEDULE_SwingAttack");
    g_oUnk801288B0.Get(0x31)->Unk7F1C27E4(0x31, s_aChargeAttackTasks, 3, s_aiUnkTasks, 0xB, "GHOSTSCHEDULE_ChargeAttack");
    g_oUnk801288B0.Get(0x32)->Unk7F1C27E4(0x32, s_aSideStepTasks, 2, s_aiSideStepTasks, 9, "GHOSTSCHEDULE_SideStep");
    g_oUnk801288B0.Get(0x33)->Unk7F1C27E4(0x33, s_aPossessTasks, 4, s_aiUnkTasks, 0xB, "GHOSTSCHEDULE_PossessEntity");
    g_oUnk801288B0.Get(0x34)->Unk7F1C27E4(0x34, s_aHideInPropTasks, 4, s_aiUnkTasks, 0xB, "GHOSTSCHEDULE_HideInProp");
    g_oUnk801288B0.Get(0x35)->Unk7F1C27E4(0x35, s_aInitExorcisedTasks, 1, s_aiUnkTasks, 0xB, "GHOSTSCHEDULE_InitExorcised");
    g_oUnk801288B0.Get(0x36)->Unk7F1C27E4(0x36, s_aHitShieldTasks, 2, s_aiHitShieldTasks, 0xA, "GHOSTSCHEDULE_HitShield");
    g_oUnk801288B0.Get(0x37)->Unk7F1C27E4(0x37, s_aRetreatTasks, 3, TNULL, 0, "GHOSTSCHEDULE_Retreat");
    g_oUnk801288B0.Get(0x38)->Unk7F1C27E4(0x38, s_aDeathTasks, 3, TNULL, 0, "GHOSTSCHEDULE_Death");
}

void AGhostSchedule::DeinitialiseClass() {}

AEnemy *AGhostSchedule::Unk7F0DAF60()
{
    // The enemy is 0x10 before its ANTCharEntity part (AEnemy's list-node base).
    return (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10);
}

AAIBehaviour *AGhostSchedule::Unk7F0DAF6C()
{
    return m_pUnk20;
}

void *AGhostSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk801288B0.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk801288B0.m_iUnk0 + 9);
    if (bInRange)
        return g_oUnk801288B0.Get(a_iUnk);
    return AEnemySchedule::Unk7F1C1D6C(a_iUnk);
}



TBOOL AGhostSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;
    AGhostBehaviour *pBehaviour = static_cast<AGhostBehaviour *>(m_pUnk20);
    TUnk7F0DB188Behaviour *pBehaviourVt = (TUnk7F0DB188Behaviour *)pBehaviour;
    TUnk7F0DB188BehaviourShort *pBehaviourShort = (TUnk7F0DB188BehaviourShort *)pBehaviour;
    AEnemy *pEnemy = Unk7F0DAF60();
    AGhost *pGhost = static_cast<AGhost *>(pEnemy);
    TUnk7F0DB188Ghost *pGhostVt = (TUnk7F0DB188Ghost *)pEnemy;
    ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pUnk0C);
    TINT iTask = m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1;

    switch (a_iUnk) {
    case 0x46:
        if (pBehaviourShort->Unk60(pBehaviour->m_pUnk124, 1.0f)) {
            Unk7F1C0B78(0x46, TFALSE);
            return TTRUE;
        }
        if (pBehaviourVt->Unk51(&m_vUnk70, -1, -1.0f, pBehaviour->m_pUnk124, 1, 1, 1))
            return pBehaviourVt->Unk33(iTask, 0x46);
        return TFALSE;
    case 0x47:
        return AEnemySchedule::Unk7F1C0EC0(4);
    case 0x48: {
        TUnk7F0DB188Target *pTarget = (TUnk7F0DB188Target *)pBehaviour->m_pUnk124;
        if (pTarget == TNULL || pTarget->Unk7F084614() == 0) {
            Unk7F1C0B78(a_iUnk, TFALSE);
            return TTRUE;
        }
        if (!pBehaviourShort->Unk60(pBehaviour->m_pUnk124, 1.0f))
            return TFALSE;
        if (pBehaviour->m_iUnk120 == 0 &&
            (pTarget->m_iUnk2F4 != -1 || pTarget->m_pUnk2F0 != TNULL))
            return TFALSE;
        if (pBehaviour->m_iUnk120 == 0)
            pTarget->m_pMotor->Unk37(1);
        pOwner->m_pMotor->Unk14(TVector4::Distance(pTarget->m_vTranslation, pOwner->m_vTranslation) * (5.0f / 6.0f), TNULL);
        pGhost->Unk7F0D7B20(2);
        if (((AAINavigator *)m_pUnk24)->Unk7F1BD1FC(pTarget->m_vTranslation, TNULL, TNULL, 0.01f) == 0) {
            pBehaviourVt->Unk33(iTask, a_iUnk);
            return TTRUE;
        }
        return TFALSE;
    }
    case 0x4C:
        if (pBehaviourShort->Unk60(TNULL, 1.0f)) {
            ((TUnk7F0EDF34 *)pOwner->m_pMotor)->Unk27();
            return pBehaviourVt->Unk33(iTask, a_iUnk);
        }
        return TFALSE;
    case 0x4F:
        pGhostVt->Unk181(1);
        return pBehaviourVt->Unk33(iTask, 0x4F);
    case 0x51:
        pGhost->Unk7F0D7B20(5);
        return TTRUE;
    case 0x52:
        pGhost->Unk7F0D7B20(6);
        if (pBehaviour->m_iUnk120 == 1) {
            TUnk7F0DB188Target *pTarget = (TUnk7F0DB188Target *)pBehaviour->m_pUnk124;
            pTarget->Unk94(pEnemy);
        }
        return TTRUE;
    case 0x53: {
        pOwner->m_pMotor->Unk7F0BB154(pGhost->m_vUnk450, 0.5f, -15.0f);
        pGhostVt->Unk182(0);
        pGhost->Unk7F0D7B20(0);
        return pBehaviourVt->Unk33(iTask, a_iUnk);
    }
    case 0x54: {
        TVector4 vGoal;
        Unk7F0DA3AC(vGoal, pBehaviour);
        TVector4 vFacing = static_cast<ANTCharEntity *>(pEnemy)->Unk7F084050();
        return !((AAINavigator *)m_pUnk24)->Unk7F1BD1FC(vGoal, TNULL, &vFacing, 0.01f);
    }
    case 0x55:
        return pBehaviourVt->Unk33(iTask, 0x55);
    case 0x4D: {
        m_vUnk70 = TVector4::VEC_ZERO;
        pBehaviourVt->Unk27(m_vUnk70, 0.0f, pBehaviourVt, 0.0f);
        TVector4 vDirection = m_vUnk70 - pOwner->m_vTranslation;
        vDirection.NormaliseXZ();
        return !((AAINavigator *)m_pUnk24)->FaceDirection(vDirection);
    }
    default:
        if (a_iUnk > 0x4B)
            return AEnemySchedule::Unk7F1C0EC0(a_iUnk);
        return TTRUE;
    }
}

void AGhostSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    AGhostBehaviour *pBehaviour = static_cast<AGhostBehaviour *>(m_pUnk20);
    TUnk7F0DB188Behaviour *pBehaviourVt = (TUnk7F0DB188Behaviour *)pBehaviour;
    TUnk7F0DB188BehaviourShort *pBehaviourShort = (TUnk7F0DB188BehaviourShort *)pBehaviour;
    AEnemy *pEnemy = Unk7F0DAF60();
    AGhost *pGhost = static_cast<AGhost *>(pEnemy);
    TUnk7F0DB188Ghost *pGhostVt = (TUnk7F0DB188Ghost *)pEnemy;
    ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pUnk0C);
    TUnk7F0DB188Target *pTarget = (TUnk7F0DB188Target *)pBehaviour->m_pUnk124;
    TINT iTask = m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1;

    switch (a_iUnk) {
    case 0xF:
        if ((pBehaviour->m_uiUnk1C & 0x10) &&
            (pBehaviourVt->Unk21() == TNULL || pBehaviourVt->Unk17() != 0))
            Unk7F1C0B78(iTask, TFALSE);
        break;
    case 0x46:
        if (pTarget == TNULL)
            Unk7F1C0B78(0x46, TFALSE);
        if ((Unk7F0C7660() && pBehaviourShort->Unk60(pTarget, 1.0f)) ||
            pBehaviourShort->Unk60(pTarget, 0.55f))
            Unk7F1C0C58(a_iUnk, TFALSE);
        else
            AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    case 0x48:
        if (pTarget == TNULL || pTarget->Unk7F084614() == 0) {
            Unk7F1C0B78(0x48, TFALSE);
            return;
        }
        if (pBehaviour->m_iUnk120 == 0) {
            if (pTarget->m_iUnk2F4 != -1 || pTarget->m_pUnk2F0 != TNULL) {
                Unk7F1C0C58(a_iUnk, TFALSE);
                return;
            }
        } else if (Unk7F0C7660()) {
            Unk7F1C0C58(a_iUnk, TFALSE);
            return;
        }
        if (pBehaviour->m_iUnk120 == 0) {
            TFLOAT fTask = m_pUnk18->m_pUnk4 != TNULL ? (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
            pGhostVt->Unk152(m_pUnk18->m_fUnkC - 0.5f, fTask - 0.4f);
        }
        AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    case 0x47: {
        TFLOAT dx = pTarget->m_vTranslation.x - pOwner->m_vTranslation.x;
        TFLOAT dz = pTarget->m_vTranslation.z - pOwner->m_vTranslation.z;
        if (dx * dx + dz * dz <= m_fUnk60)
            Unk7F1C0C58(0x47, TFALSE);
        else
            AEnemySchedule::Unk7F1C0358(4, a_fDeltaTime);
        return;
    }
    case 0x4F:
        switch (pGhost->m_iUnk428) {
        case -1:
            Unk7F1C0B78(0x4F, TFALSE);
            return;
        case 0:
            pBehaviourVt->Unk50();
            return;
        default:
            if (Unk7F0C7660())
                Unk7F1C0C58(a_iUnk, TFALSE);
            else
                AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
            return;
        }
    case 0x54:
        pBehaviourVt->Unk50();
        AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    case 0x4D:
    case 0x53:
    case 0x55:
    case 9:
        if (Unk7F0C7660())
            Unk7F1C0C58(a_iUnk, TFALSE);
        else
            AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    default:
        if (pTarget != TNULL)
            AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        else
            Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    }
}

void AGhostSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    AEnemy *pEnemy = Unk7F0DAF60();
    AGhost *pGhost = static_cast<AGhost *>(pEnemy);
    TUnk7F0DB188Ghost *pGhostVt = (TUnk7F0DB188Ghost *)pEnemy;
    switch (a_iUnk) {
    case 0x49:
        Unk7F0DAF60();
        if (pGhost->Unk7F0D7F5C() == 0)
            Unk7F1C0B78(0x49, TFALSE);
        break;
    case 0x4A:
        if (pGhost->m_iUnk430 != 3)
            pGhost->Unk7F0D7B20(3);
        break;
    case 0x4B:
        if (pGhost->m_iUnk430 != 0)
            pGhost->Unk7F0D7B20(0);
        break;
    case 0x4F:
        pGhostVt->Unk181(0);
        pGhost->Unk7F0D7B20(3);
        m_vUnk70 = TVector4::VEC_ZERO;
        m_iUnk58 = 0;
        break;
    case 0x46:
        pGhostVt->Unk182(1);
        break;
    case 0x51:
    case 0x52:
        pGhostVt->Unk182(0);
        break;
    case 0x10:
        static_cast<TObject *>(pEnemy)->Delete();
        if (pEnemy->GetClass()->IsA(&AGhostGuard::ms_oClass)) {
            TRef<AModelInstance> refModel(static_cast<ANTCharEntity *>(pEnemy)->m_pAnimD0->GetModelInstance());
            TString8 strBone("c_tail6");
            TINT iBone = refModel->Unk7F05C1C0(strBone);
            TMatrix44 mBone;
            refModel->Unk7F05C25C(iBone, mBone);
            TVector4 vPosition;
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197044, vPosition, TVector4::VEC_NEGY, TTRUE);
        }
        break;
    }
    AEnemySchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

void AGhostSchedule::Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk == 0x4F) {
        static_cast<AGhost *>(Unk7F0DAF60())->Unk7F0D7B20(3);
        m_vUnk70 = TVector4::VEC_ZERO;
        m_iUnk58 = 0;
        ((AAINavigator *)m_pUnk24)->Unk7F1BCC7C(1);
        AEnemySchedule::Unk7F0C6F68(0x4F);
        return;
    }
    if (a_iUnk == 0x48) {
        ((AAINavigator *)m_pUnk24)->Unk7F1BCC7C(1);
        static_cast<AGhostBehaviour *>(Unk7F0DAF6C())->Unk7F0DAAB0();
        AEnemySchedule::Unk7F0C6F68(0x48);
        return;
    }
    AEnemySchedule::Unk7F0C6F68(a_iUnk);
}


TFLOAT AGhostSchedule::Unk7F0C7600()
{
    TINT iState = Unk7F0DAF60()->m_iUnk174;
    switch (iState) {
    case 13:
        return TUnk80195B28::ms_pSingleton->m_pUnk4->m_fUnk2C;
    case 12:
        return TUnk80195B28::ms_pSingleton->m_pUnk4->m_fUnk30;
    default:
        return 0.5f;
    }
}

TINT AGhostSchedule::Unk7F0DC1C0()
{
    return 1;
}

TClass AGhostSchedule::ms_oClass("AGhostSchedule", &AEnemySchedule::ms_oClass,
                                  AGhostSchedule::CreateTObject,
                                  AGhostSchedule::CreateTObjectInPlace,
                                  AGhostSchedule::InitialiseClass,
                                  AGhostSchedule::DeinitialiseClass,
                                  0x10000, sizeof(AGhostSchedule), 16);

TUnk7F1C27E4Table<10> g_oUnk801288B0;

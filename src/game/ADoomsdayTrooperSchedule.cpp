// Unit 0x7F0D2468-0x7F0D3174 (to become game/ADoomsdayTrooperSchedule.cpp):
// ADoomsdayTrooperSchedule (include/game/ADoomsdayTrooperSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR] %s is to long..." after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ADoomsdayTrooperSchedule.h"
#include "game/AEnemyBehaviour.h"
#include "game/ADoomsdayTrooper.h"
#include "game/AAINavigator.h"
#include "game/AGndMotorComponent.h"
#include "game/TUnk80195AFC.h"
#include "game/TUnk80197DE8.h"

// The task tables, in the original's .rodata order.
extern const TUnk7F1C2378Pair s_aADoomsdayTrooperScheduleChargeTasks[7] = {
    {0x34, 2.0f}, {0x1D, 0.0f}, {0x21, 0.0f}, {0x2C, 3.0f},
    {0x36, 0.1f}, {0x1F, 0.0f}, {0x34, 2.0f},
};
extern const TUnk7F1C2378Pair s_aADoomsdayTrooperScheduleSpinTasks[4] = {
    {0x34, 2.0f}, {0x2D, 1.27f}, {0x36, 0.1f}, {0x1F, 0.0f},
};
extern const TUnk7F1C2378Pair s_aADoomsdayTrooperScheduleJavelinTasks[10] = {
    {0x36, 1.0f}, {0x1A, 4.0f}, {0x2E, 1.2f}, {0x30, 0.7f}, {0x21, 0.0f},
    {0x30, 0.7f}, {0x21, 0.0f}, {0x30, 0.7f}, {0x31, 0.7f}, {0x1F, 0.7f},
};
extern const TUnk7F1C2378Pair s_aADoomsdayTrooperScheduleRecoilTasks[2] = {
    {7, 0.0f}, {9, 0.53f},
};
extern const TUnk7F1C2378Pair s_aADoomsdayTrooperScheduleKnockDownTasks[2] = {
    {7, 0.0f}, {0xB, 3.0f},
};
extern const TUnk7F1C2378Pair s_aADoomsdayTrooperScheduleRetaliateTasks[4] = {
    {7, 0.0f}, {0x34, 2.0f}, {0x2D, 1.9f}, {0x36, 2.0f},
};
extern const TUnk7F1C2378Pair s_aADoomsdayTrooperScheduleBlockTasks[4] = {
    {7, 0.0f}, {0x34, 0.5f}, {0x35, 0.0f}, {0x36, 0.7f},
};

// The two interrupt lists, after the class name in .rodata.
static const TINT s_aiADoomsdayTrooperScheduleAllInterrupts[14] = {
    5, 6, 0x1E, 0x1F, 0x20, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};
static const TINT s_aiADoomsdayTrooperScheduleCommonInterrupts[12] = {
    5, 6, 0x1E, 0x1F, 0x20, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB,
};

TClass *ADoomsdayTrooperSchedule::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperSchedule::CreateTObject() { return new ADoomsdayTrooperSchedule(); }
TObject *ADoomsdayTrooperSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooperSchedule(); }

ADoomsdayTrooperSchedule::ADoomsdayTrooperSchedule()
{
    Unk7F1C17FC(1, s_aiADoomsdayTrooperScheduleAllInterrupts, 14);
    Unk7F1C17FC(0, s_aiADoomsdayTrooperScheduleAllInterrupts, 14);
    Unk7F1C17FC(4, s_aiADoomsdayTrooperScheduleCommonInterrupts, 12);
    Unk7F0C591C(&lbl_80197DE8);
}

void ADoomsdayTrooperSchedule::InitialiseClass()
{
    const void *pList = s_aiADoomsdayTrooperScheduleAllInterrupts;
    g_oUnk80128438.m_iUnk0 = 0x19;
    g_oUnk80128438.Get(0x19)->Unk7F1C27E4(0x19, s_aADoomsdayTrooperScheduleChargeTasks, 7, pList, 14, "DoomSchedule_ChargeSequence");
    g_oUnk80128438.Get(0x1A)->Unk7F1C27E4(0x1A, s_aADoomsdayTrooperScheduleSpinTasks, 4, pList, 14, "DoomSchedule_SpinSequence");
    g_oUnk80128438.Get(0x1C)->Unk7F1C27E4(0x1C, s_aADoomsdayTrooperScheduleJavelinTasks, 10, pList, 14, "DoomSchedule_JavelinSequence");
    g_oUnk80128438.Get(0x1D)->Unk7F1C27E4(0x1D, s_aADoomsdayTrooperScheduleKnockDownTasks, 2, TNULL, 0, "DoomSchedule_KnockDown");
    g_oUnk80128438.Get(0x1E)->Unk7F1C27E4(0x1E, s_aADoomsdayTrooperScheduleRecoilTasks, 2, s_aiADoomsdayTrooperScheduleCommonInterrupts, 12, "DoomSchedule_Recoil");
    g_oUnk80128438.Get(0x1F)->Unk7F1C27E4(0x1F, s_aADoomsdayTrooperScheduleRetaliateTasks, 4, TNULL, 0, "DoomSchedule_Retaliate");
    g_oUnk80128438.Get(0x20)->Unk7F1C27E4(0x20, s_aADoomsdayTrooperScheduleBlockTasks, 4, pList, 14, "DoomSchedule_Block");
}

void ADoomsdayTrooperSchedule::DeinitialiseClass() {}

TBOOL ADoomsdayTrooperSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;
    switch (a_iUnk) {
    case 0x2C: {
        // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
        ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pUnk0C - 0x10);
        pEnemy->Unk7F0D0260(1);
        (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F0C15AC(0);
        return (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x2C);
    }
    case 0x2D:
    case 0x2E:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x35:
    case 0x36:
        return (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
    case 0x34: {
        // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
        if (((ADoomsdayTrooper *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0D0C60() != 0) {
            m_pUnk18->Unk7F1C28E8();
            return TTRUE;
        }
        void *pTarget = (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F1B9338();
        if (pTarget != TNULL) {
            TFLOAT fTime = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_fUnk80 + (static_cast<ANTWorldEntity *>(pTarget))->m_fUnk80;
            TINT iUnused[4];
            AEnemyBehaviour *pBehaviour = static_cast<AEnemyBehaviour *>(Unk7F0C59F8());
            if (pBehaviour->Unk7F0C2374(iUnused, -1, 0, 1, 1, 1, TNULL, fTime))
                return (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x34);
        }
        return TFALSE;
    }
    case 0x1F:
        return AEnemySchedule::Unk7F1C0EC0(0x1F);
    case 0x1A:
        if ((static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F1B9338() != TNULL)
            return AEnemySchedule::Unk7F1C0EC0(0x1A);
        return TFALSE;
    default:
        return AEnemySchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void ADoomsdayTrooperSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fUnk)
{
    switch (a_iUnk) {
    case 0x2C: {
        TUnk7F0D2468Entity *pEntity = static_cast<TUnk7F0D2468Entity *>(m_pUnk0C);
        switch (pEntity->m_iUnk440) {
        case -1: {
            AEnemySchedule *pBase = this;
            pBase->Unk7F1C0B78(0x2C, 0);
            return;
        }
        case 3:
            Unk7F1C0C58(0x2C, 0);
            return;
        case 0:
        default:
            if ((TUINT)((static_cast<AAINavigator *>(m_pUnk24))->GetStateUnk18() - 1) <= 1U)
                Unk7F1C1A70(a_fUnk);
            if (Unk7F0C7660() != 0)
                Unk7F1C0C58(a_iUnk, 0);
            return;
        }
    }
    case 0x2D:
        if (Unk7F0C7660() != 0 || (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084624() == 2)
            Unk7F1C0C58(0x2D, 0);
        return;
    case 0x34:
        (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F0C15AC(0);
        if (Unk7F0C7660() != 0) {
            Unk7F1C0C58(0x34, 0);
            return;
        }
        (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F0C3568();
        if (!(a_fUnk > g_pUnk80195AFC->m_pUnkC->m_fUnk38 * g_pUnk80195AFC->m_pUnkC->m_fUnk38))
            (static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BCC7C(1);
        if ((TUINT)((static_cast<AAINavigator *>(m_pUnk24))->GetStateUnk18() - 1) <= 1U)
            Unk7F1C1A70(a_fUnk);
        return;
    case 9:
    case 0x2E:
    case 0x30:
    case 0x31:
    case 0x36:
        if (Unk7F0C7660() != 0)
            Unk7F1C0C58(a_iUnk, 0);
        return;
    case 0x32:
        if (Unk7F0C7660() != 0)
            Unk7F1C0C58(a_iUnk, 0);
        return;
    case 0x33:
        if (Unk7F0C7660() != 0) {
            Unk7F1C0C58(0x33, 0);
            return;
        }
        {
            // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
            ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pUnk0C - 0x10);
            pEnemy->Unk7F0BE57C(m_pUnk18->m_fUnkC, m_pUnk18->Unk7F0E8424());
        }
        return;
    case 0x35: {
        // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
        ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pUnk0C - 0x10);
        TUnk7F0D2468Entity *pEntity = static_cast<TUnk7F0D2468Entity *>(m_pUnk0C);
        if (pEnemy->Unk7F0D0ADC() != 0)
            return;
        pEntity->m_iUnk3AC = -1;
        pEntity->m_iUnk280 = 0;
        pEntity->m_iUnk430 = 0;
        pEntity->m_fUnk42C = 0.0f;
        Unk7F1C0C58(0x35, 0);
        return;
    }
    case 0x1D: {
        (static_cast<AEnemyBehaviour *>(m_pUnk20))->Unk7F0C3568();
        if (!(a_fUnk > g_pUnk80195AFC->m_pUnkC->m_fUnk38 * g_pUnk80195AFC->m_pUnkC->m_fUnk38) || Unk7F0C7660() != 0)
            Unk7F1C0C58(0x1D, 0);
        return;
    }
    default:
        return AEnemySchedule::Unk7F1C0358(a_iUnk, a_fUnk);
    }
}

void ADoomsdayTrooperSchedule::Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk == 0x1D) {
        (static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BCC7C(1);
        Unk7F1C0C58(0x1D, 0);
        return;
    }
    if (a_iUnk == 0x2C) {
        (static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BCC7C(1);
        // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
        ((ADoomsdayTrooper *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0D0260(0);
    }
    Unk7F0C6F68(a_iUnk);
}

void ADoomsdayTrooperSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    ADoomsdayTrooperSchedule *pThis = this;
    // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
    ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pUnk0C - 0x10);
    switch (a_iUnk) {
    case 0x2C: {
        ADoomsdayTrooper *pTarget = m_pUnk0C != TNULL ? pEnemy : TNULL;
        pTarget->Unk7F0D0260(0);
        AGndMotorComponent *pMotor = ((ANTWorldEntity *)pThis->m_pUnk0C)->FindComponent<AGndMotorComponent>();
        pMotor->Unk19(10.0f);
        break;
    }
    case 0x33:
        pEnemy->Unk7F0C07D8();
        break;
    }
    AEnemySchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

TFLOAT ADoomsdayTrooperSchedule::Unk7F0C7600()
{
    // Enemy component's owner adjust: AEnemy starts 0x10 before m_pUnk0C.
    ADoomsdayTrooper *pEnemy = (ADoomsdayTrooper *)((TUINT8 *)m_pUnk0C - 0x10);
    switch (pEnemy->m_iUnk174) {
    case 9:
        return g_pUnk80195AFC->m_pUnk8->m_afUnk0[0];
    case 8:
        return g_pUnk80195AFC->m_pUnk8->m_afUnk0[2];
    case 10:
        return g_pUnk80195AFC->m_pUnk8->m_afUnk0[1];
    default:
        return 0.5f;
    }
}

void *ADoomsdayTrooperSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80128438.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80128438.m_iUnk0 + 8);
    if (bInRange)
        return g_oUnk80128438.Get(a_iUnk);
    return AEnemySchedule::Unk7F1C1D6C(a_iUnk);
}

TFLOAT ADoomsdayTrooperSchedule::UnkStrippedNegOne()
{
    return -1.0f;
}

inline ADoomsdayTrooperSchedule::~ADoomsdayTrooperSchedule() {}

TUnk7F1C27E4Table<8> g_oUnk80128438;

TClass ADoomsdayTrooperSchedule::ms_oClass("ADoomsdayTrooperSchedule", &AEnemySchedule::ms_oClass,
                                           ADoomsdayTrooperSchedule::CreateTObject,
                                           ADoomsdayTrooperSchedule::CreateTObjectInPlace,
                                           ADoomsdayTrooperSchedule::InitialiseClass,
                                           ADoomsdayTrooperSchedule::DeinitialiseClass,
                                           0x10000, sizeof(ADoomsdayTrooperSchedule), 4);

// Unit 0x7F0C5534-0x7F0C7748 (to become game/AEnemySchedule.cpp):
// AEnemySchedule (include/game/AEnemySchedule.h).

#include <new>
#include "game/AEnemySchedule.h"
#include "game/ARandom.h"
#include "game/AAIBehaviour.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemy.h"
#include "game/AAINavigator.h"

// The schedules' allowed interrupts, shared by the constructor and the
// initialiser. The second table is used by the two stun schedules.
extern const TINT s_aiAEnemyScheduleInterrupts[10] = {
    0x14, 0x15, 0x13, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB,
};
extern const TINT s_aiAEnemyScheduleStunInterrupts[4] = {
    0x13, 0x10, 0x17, 0x16,
};

extern TUnk7F1C27E4Table<11> g_oAEnemyScheduleSchedules;

// The one-pair interrupt tables in .sdata2, defined after InitialiseClass
// (declared without a size, InitialiseClass passes them with lis/addi).
extern const TUnk7F1C2378Pair s_aAEnemyScheduleSurroundIdleInterrupts[];
extern const TUnk7F1C2378Pair s_aAEnemyScheduleLookAtEntityInterrupts[];
// The original stores the integer 0x37 in this pair's float field (its
// bytes are 00 00 00 37); 7.7071415e-44f is the float with those bytes.
extern const TUnk7F1C2378Pair s_aAEnemyScheduleSpawnInterrupts[1] = {{0x10, 7.7071415e-44f}};

// The task lists, in the original's .rodata order.
extern const TUnk7F1C2378Pair s_aAEnemyScheduleSurroundTasks[2] = {{0x1B, 0.0f}, {5, 1.0f}};
extern const TUnk7F1C2378Pair s_aAEnemySchedulePatrolTasks[3] = {{1, 0.0f}, {5, 1.5f}, {0xF, 2.3f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleDeathTasks[3] = {{7, 0.0f}, {0x10, 2.5f}, {0x22, 1.5f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleSpawnTasks[2] = {{7, 0.0f}, {0x1E, 0.5f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleRetreatTasks[2] = {{0x19, 0.0f}, {4, 0.0f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleRepositionTasks[2] = {{0, 0.0f}, {5, 1.0f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleGetEntityTasks[3] = {{0x24, 0.0f}, {4, 0.0f}, {0x25, 1.63f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleFreezeTasks[2] = {{7, 0.0f}, {0x23, 0.0f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleStunnedTasks[4] = {{7, 0.0f}, {0x27, 0.0f}, {0x26, 0.0f}, {0x29, 0.0f}};

// Functions of other units.
void Unk7F0210AC(void *) __asm__("fn_7F0210AC");

TClass *AEnemySchedule::GetClass() const { return &ms_oClass; }
TObject *AEnemySchedule::CreateTObject() { return new AEnemySchedule(); }
TObject *AEnemySchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AEnemySchedule(); }

AEnemySchedule::AEnemySchedule() : m_fUnk40(0.0f), m_iUnk54(0)
{
    Unk7F1C17FC(0, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(1, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(3, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(4, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(9, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(0xA, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(0xB, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(5, s_aiAEnemyScheduleInterrupts, 10);
    Unk7F1C17FC(6, s_aiAEnemyScheduleInterrupts, 10);
}

void AEnemySchedule::InitialiseClass()
{
    const TINT *pList = s_aiAEnemyScheduleInterrupts;
    g_oAEnemyScheduleSchedules.m_iUnk0 = 0xD;
    g_oAEnemyScheduleSchedules.Get(0xD)->Unk7F1C27E4(0xD, s_aAEnemyScheduleSurroundTasks, 2, pList, 10, "EnemySchedule_Surround");
    g_oAEnemyScheduleSchedules.Get(0xE)->Unk7F1C27E4(0xE, s_aAEnemyScheduleSurroundIdleInterrupts, 1, pList, 10, "EnemySchedule_SurroundIdle");
    g_oAEnemyScheduleSchedules.Get(0xF)->Unk7F1C27E4(0xF, s_aAEnemySchedulePatrolTasks, 3, pList, 10, "ENEMYSCHEDULE_Patrol");
    g_oAEnemyScheduleSchedules.Get(0x11)->Unk7F1C27E4(0x11, s_aAEnemyScheduleRetreatTasks, 2, pList, 10, "EnemySchedule_Retreat");
    g_oAEnemyScheduleSchedules.Get(0x12)->Unk7F1C27E4(0x12, s_aAEnemyScheduleRepositionTasks, 2, pList, 10, "EnemySchedule_Reposition");
    g_oAEnemyScheduleSchedules.Get(0x14)->Unk7F1C27E4(0x14, s_aAEnemyScheduleGetEntityTasks, 3, pList, 10, "EnemySchedule_GetEntity");
    g_oAEnemyScheduleSchedules.Get(0x15)->Unk7F1C27E4(0x15, s_aAEnemyScheduleLookAtEntityInterrupts, 1, pList, 10, "EnemySchedule_LookAtEntity");
    g_oAEnemyScheduleSchedules.Get(0x10)->Unk7F1C27E4(0x10, s_aAEnemyScheduleDeathTasks, 3, TNULL, 0, "EnemySchedule_Death");
    g_oAEnemyScheduleSchedules.Get(0x13)->Unk7F1C27E4(0x13, s_aAEnemyScheduleSpawnTasks, 2, s_aAEnemyScheduleSpawnInterrupts, 1, "EnemySchedule_Spawn");
    g_oAEnemyScheduleSchedules.Get(0x16)->Unk7F1C27E4(0x16, s_aAEnemyScheduleFreezeTasks, 2, s_aAEnemyScheduleSpawnInterrupts, 1, "EnemySchedule_Freeze");
    g_oAEnemyScheduleSchedules.Get(0x17)->Unk7F1C27E4(0x17, s_aAEnemyScheduleStunnedTasks, 4, s_aiAEnemyScheduleStunInterrupts, 4, "EnemySchedule_Stunned");
}

extern const TUnk7F1C2378Pair s_aAEnemyScheduleSurroundIdleInterrupts[1] = {{0x1C, 0.0f}};
extern const TUnk7F1C2378Pair s_aAEnemyScheduleLookAtEntityInterrupts[1] = {{0x25, 1.0f}};

void AEnemySchedule::DeinitialiseClass() {}

void AEnemySchedule::Unk7F0C591C(const void *a_pUnk)
{
    for (TINT i = 0xD; i <= 0x17; i++)
        Unk7F1C17FC(i, (const TINT *)a_pUnk, 1);
}

void AEnemySchedule::Unk8()
{
    if (m_iUnk1C != 0)
        Unk7F1C0B78(m_pUnk18->GetCurrentTask());
    AAISchedule::Unk8();
}

AEnemy *AEnemySchedule::GetEnemy() const
{
    // m_pUnk0C points at the owner's ANTCharEntity base; AEnemy starts 0x10
    // bytes before it (its first base is a 0x10-byte list node).
    return (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10);
}

AEnemyBehaviour *AEnemySchedule::Unk7F0C59F8()
{
    return (AEnemyBehaviour *)m_pUnk20;
}

TBOOL AEnemySchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;
    AAINavigator *pNav = (AAINavigator *)m_pUnk24;
    AEnemyBehaviour *pBehaviour = Unk7F0C59F8();
    switch (a_iUnk) {
    case 0:
    case 0x18: {
        TVector4 oVec;
        pBehaviour->Unk7F1B8A80();
        return pNav->Unk7F1BD1FC(oVec, 0, 0.01f, 0) == 0;
    }
    case 1: {
        if (static_cast<ANTWorldEntity *>(m_pUnk0C)->GetClass()->IsA(&AEnemy::ms_oClass)) {
            TVector4 oVec;
            pBehaviour->Unk7F1B8A80();
            if (!oVec.IsEqual(TVector4::VEC_ZERO)) {
                if (pNav->Unk7F1BD1FC(oVec, 0, 0.01f, 0) != 0) {
                    pBehaviour->Unk7F0C1960(0.0f, TNULL);
                    return 0;
                }
                if (pNav->IsNearEndGoal(0.2f) != 0)
                    pBehaviour->Unk7F0C35C8();
                return 0;
            }
        }
        TVector4 oVec;
        pBehaviour->Unk7F1B8A80();
        return pNav->Unk7F1BD1FC(oVec, 0, 0.01f, 0) == 0;
    }
    case 0x10:
    case 0x1E:
    case 0x26:
    case 0x28: {
        TINT iTask = m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1;
        return pBehaviour->Unk7F1B9C20(iTask, a_iUnk);
    }
    case 0x27:
        if (Unk7F0C7190() != 0)
            return pBehaviour->Unk7F1B9C20(m_iUnk54, a_iUnk);
        return 0;
    case 0x22:
        pBehaviour->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x22);
        // Fall through: task 0x22 succeeds when the target search succeeded.
    case 0x23:
        return 1;
    case 0x1A: {
        pBehaviour->Unk7F0C1960(0.0f, TNULL);
        Unk7F1C0C58(0x1A, 0);
        return 1;
    }
    case 0x19: {
        TVector4 oPos;
        if (pBehaviour->Unk7F1B7F84(&oPos)) {
            pBehaviour->Unk7F1B7858(1.5f);
            TVector4 oDelta = oPos - static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation;
            oDelta.NormaliseXZ();
            TVector4 oGoal = static_cast<ANTWorldEntity *>(m_pUnk0C)->m_vTranslation + oDelta * 3.0f;
            return pNav->Unk7F1BD1FC(oGoal, 0, 0.01f, 0) == 0;
        }
        return 0;
    }
    case 0x1B:
        pBehaviour->Unk7F1B9C38();
        m_fUnk44 = pBehaviour->Unk7F0C3568();
        return pBehaviour->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
    case 0x1C:
    case 0x21:
        pBehaviour->Unk7F1B9C38();
        return pBehaviour->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x1D);
    case 0x2A:
        pBehaviour->Unk7F1B9338();
        if (pBehaviour->Unk7F0C2D58(0, 0, 3.5f)) {
            TINT iTask = m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1;
            return pBehaviour->Unk7F1B9C20(iTask, 0x2A);
        }
        return 0;
    case 0x24: {
        TVector4 oVec;
        if (GetEnemy()->Unk7F0BFD58(&oVec))
            return pNav->Unk7F1BD1FC(oVec, 0, 0.01f, 0) == 0;
        return 0;
    }
    case 0x25:
        GetEnemy()->Unk7F0BE268(0);
        return pBehaviour->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x25);
    case 0x20: {
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        TUINT32 iRand = pRandom->RandRaw();
        m_fUnk40 = (TFLOAT)(TINT)(iRand >> 1) * 4.6566129E-10f;
        TINT iTask = m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1;
        return pBehaviour->Unk7F1B9C20(iTask, a_iUnk);
    }
    case 0x1F:
        pNav->Unk7F1BCC7C(1);
        m_fUnk40 = Unk7F0C7600();
        return pBehaviour->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x1F);
    case 0x29:
        GetEnemy()->Unk7F0BE268(0);
        return pBehaviour->Unk7F1B9C20(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0x29);
    default:
        return AAISchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void AEnemySchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    AEnemyBehaviour *pBehaviour = Unk7F0C59F8();
    switch (a_iUnk) {
    case 0x25:
        if (Unk7F0C7660() == 0)
            break;
        Unk7F1C0C58(a_iUnk, 0);
        break;
    case 0x26:
        if (Unk7F0C7660() == 0 && !(static_cast<ANTWorldEntity *>(m_pUnk0C)->m_ucUnkB8 & 0x10))
            break;
        Unk7F1C0C58(a_iUnk, 0);
        break;
    case 0x27: {
        TFLOAT fTime = m_fUnk48 - a_fDeltaTime;
        m_fUnk48 = fTime;
        if (fTime > 0.0f)
            break;
        TVector4 oVec;
        pBehaviour->Unk7F0C2F40();
        return;
    }
    case 0x10:
        if (Unk7F0C7660() != 0 || !(static_cast<ANTWorldEntity *>(m_pUnk0C)->m_ucUnkB8 & 0x10))
            Unk7F1C0C58(0x10, 0);
        break;
    case 0x18:
    case 0x19:
    case 0x1B:
    case 0x1C:
    case 0x21:
    case 0x23:
    case 0x24:
        Unk7F1C0C58(a_iUnk, 0);
        break;
    case 0x1E:
        if (Unk7F0C72B4(a_fDeltaTime)) {
            m_iUnk54 = 0;
            Unk7F1C0C58(0x27, 0);
        }
        break;
    case 0x22: {
        TFLOAT fLimit = static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084614();
        if (fLimit <= m_pUnk18->m_fUnkC) {
            TFLOAT f1 = pBehaviour->Unk7F0C3568();
            pBehaviour->Unk7F0C35C8();
            TFLOAT f2 = 0.0f;
            if (f1 <= f2) {
                Unk7F1C0C58(a_iUnk, 0);
                break;
            }
        } else {
            pBehaviour->Unk7F0C35C8();
        }
        break;
    }
    case 0x29:
        if (static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084624() <= m_pUnk18->m_fUnkC)
            Unk7F1C0C58(0x29, 0);
        break;
    case 0x2A: {
        TFLOAT fRand = pBehaviour->Unk7F0C186C();
        TFLOAT fLimit = pBehaviour->Unk7F0C3568();
        TFLOAT fLimit2 = pBehaviour->Unk7F0C3568();
        fLimit2 *= fLimit2;
        if (fRand <= fLimit2 || Unk7F0C7660() != 0)
            Unk7F1C0C58(0x2A, 0);
        break;
    }
    case 0x9:
        if (Unk7F0C7660() == 0 || static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084624() != 3)
            Unk7F1C0C58(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0);
        break;
    case 0xA:
        if (Unk7F0C7660() == 0 || static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084624() != 0x81)
            Unk7F1C0C58(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0);
        break;
    case 0xB:
        if (Unk7F0C7660() == 0 || static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084624() != 0xB)
            Unk7F1C0C58(m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1, 0);
        break;
    }
    Unk7F1C1A70(a_fDeltaTime);
}

void AEnemySchedule::Unk7F1C0B78(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1D:
        m_pUnk24->Unk7F1BCC7C(1);
        static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084810(2, -1.0f);
        break;
    case 0x1B:
    case 0x1C:
    case 0x20:
    case 0x21:
        static_cast<ANTWorldEntity *>(m_pUnk0C)->Unk7F084810(2, -1.0f);
        break;
    case 0x19:
        Unk7F1C0C58(0x19, 0);
        break;
    }
    ANTCharEntity &rOwner = *static_cast<ANTCharEntity *>(m_pUnk0C);
    static_cast<AEnemy &>(rOwner).Unk7F0BE428();
    if (GetEnemy()->m_oUnk3D4.IsSet(3)) {
        m_iUnk1C = 0;
        m_pUnk20->Unk7F1B7740(m_pUnk18->GetSchedule(), (void *)TTRUE);
    } else {
        AAISchedule::Unk7F1C0B78(a_iUnk);
    }
}

// Forgets the enemy's last attack.
static inline void ClearAttack(AEnemy *a_pEnemy)
{
    a_pEnemy->m_iUnk3BC = -1;
    a_pEnemy->m_iUnk280 = 0;
}

void AEnemySchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    // Four case groups with the same code (the original's switch tree keeps
    // them apart; the compiler merges the copies).
    switch (a_iUnk) {
    case 9:
    case 0xA:
    case 0xB:
        ClearAttack(GetEnemy());
        break;
    case 0xC:
    case 0xD:
    case 0xE:
        ClearAttack(GetEnemy());
        break;
    case 0x27:
        ClearAttack(GetEnemy());
        break;
    case 0x28:
    case 0x29:
        ClearAttack(GetEnemy());
        break;
    case 0x1A:
        m_pUnk24->Unk7F1BCC7C(1);
        break;
    case 0x22:
        GetEnemy()->Unk7F0C07D8();
        break;
    case 0x1D:
        m_pUnk24->Unk7F1BCC7C(1);
        break;
    }
    AAISchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

TBOOL AEnemySchedule::Unk7F0C7190()
{
    TINT iUnk = GetEnemy()->m_iUnk280;
    GetEnemy()->Unk7F07F1A4(iUnk);
    switch (iUnk) {
    case 0:
        m_iUnk54 = 0xF;
        break;
    case 1:
        m_iUnk54 = 9;
        break;
    case 2:
        m_iUnk54 = 0xA;
        break;
    case 3:
        m_iUnk54 = 0xB;
        break;
    case 4:
    case 7:
        m_iUnk54 = 0xC;
        break;
    case 5:
    case 8:
        m_iUnk54 = 0xD;
        break;
    case 6:
    case 9:
        m_iUnk54 = 0xE;
        break;
    default:
        return 0;
    }
    return 1;
}

// The owner's motor component.
static inline TUnk7F074AB4 *OwnerMotor(const AEnemySchedule *a_pSchedule)
{
    return static_cast<ANTWorldEntity *>(a_pSchedule->m_pUnk0C)->m_oComponents.GetMotor();
}

TBOOL AEnemySchedule::Unk7F0C72B4(TFLOAT a_fDeltaTime)
{
    TBOOL bDone;
    switch (m_iUnk54) {
    case 9: {
        bDone = TFALSE;
        TFLOAT fTime = m_pUnk18->m_fUnkC;
        if (!(fTime < Unk7F0C763C()))
            bDone = OwnerMotor(this)->Unk15() == TTRUE;
        return bDone;
    }
    case 0xA:
    case 0xB:
        bDone = TFALSE;
        if (GetEnemy()->Unk7F0BE44C() == 0)
            bDone = OwnerMotor(this)->Unk15() == TTRUE;
        return bDone;
    case 0xC:
    case 0xD:
    case 0xE:
        if (GetEnemy()->Unk7F0BE44C() == 0 && OwnerMotor(this)->Unk15() == TTRUE) {
            OwnerMotor(this)->Unk39(TTRUE);
            OwnerMotor(this)->Unk7F0BB174(1);
            return TTRUE;
        }
        return TFALSE;
    }
    return TTRUE;
}

TBOOL AEnemySchedule::Unk7F1C1548(TINT a_iUnk)
{
    if (m_iUnk1C != 0 && Unk7F1C168C(a_iUnk))
        Unk7F1C0B78(m_pUnk18->GetCurrentTask());
    return AAISchedule::Unk7F1C1548(a_iUnk);
}

void *AEnemySchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oAEnemyScheduleSchedules.m_iUnk0)
        bInRange = a_iUnk < g_oAEnemyScheduleSchedules.m_iUnk0 + 0xB;
    if (bInRange)
        return g_oAEnemyScheduleSchedules.Get(a_iUnk);
    return AAISchedule::Unk7F1C1D6C(a_iUnk);
}

TClass AEnemySchedule::ms_oClass("AEnemySchedule", &AAISchedule::ms_oClass,
                                 AEnemySchedule::CreateTObject,
                                 AEnemySchedule::CreateTObjectInPlace,
                                 AEnemySchedule::InitialiseClass,
                                 AEnemySchedule::DeinitialiseClass,
                                 0x10000, sizeof(AEnemySchedule), 4);

// The schedule definitions built by InitialiseClass (its constructor sets
// the first id to -1, after the TClass in the static initialiser).
TUnk7F1C27E4Table<11> g_oAEnemyScheduleSchedules;

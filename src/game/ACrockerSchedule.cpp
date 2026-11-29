// Unit 0x7F1125A0-0x7F11399C (was game/Unk7F1125A0.cpp):
// ACrockerSchedule (include/game/ACrockerSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its "[ERROR]"
// message after "bad_alloc", so the file includes the header that emits it.
#include "toshi/TRenderName.h"
#include "game/ACrockerSchedule.h"
#include "game/AAIBehaviour.h"
#include "game/ACrockerBehaviour.h"
#include "game/ACrocker.h"

// The task table at 0x80197ECC is built by another unit; these two small
// constants are defined here, as the original's sda21 accesses show.
extern const TUnk7F1C2378Pair lbl_80197ECC[] __asm__("lbl_80197ECC");
extern const TUnk7F1C2378Pair lbl_80197ED4[] __asm__("lbl_80197ED4");
extern const TINT lbl_80197EDC[] __asm__("lbl_80197EDC");

// The task tables for the fourteen schedules, in .rodata order.
static const TUnk7F1C2378Pair s_aCrockerFallTasks[5] = {
    {0x9A, 0.0f}, {0x9B, 1.0f}, {0xA4, 0.0f}, {0xA5, 0.0f}, {0xA6, 4.0f},
};
static const TUnk7F1C2378Pair s_aCrockerFallTasks2[3] = {
    {0xA4, 0.0f}, {0xA5, 0.0f}, {0xA6, 4.0f},
};
static const TUnk7F1C2378Pair s_aCrockerSpawnTasks[2] = {
    {0x9D, 0.0f}, {0xA2, 2.0f},
};
static const TUnk7F1C2378Pair s_aCrockerPattern3Tasks[2] = {
    {0x9D, 0.0f}, {0xA0, 2.0f},
};
static const TUnk7F1C2378Pair s_aCrockerPattern1Tasks[8] = {
    {0xA4, 0.0f}, {0xA7, 0.0f}, {0xA9, 0.0f}, {0xA7, 0.0f},
    {0xA2, 2.0f}, {0xA9, 0.0f}, {0xA8, 0.0f}, {0x9E, 0.0f},
};
static const TUnk7F1C2378Pair s_aCrockerStage1Tasks[8] = {
    {0xA4, 0.0f}, {0xA7, 0.0f}, {0xA2, 2.0f}, {0xA9, 0.0f},
    {0xA7, 0.0f}, {0xA2, 2.0f}, {0xA9, 0.0f}, {0xA8, 0.0f},
};
static const TUnk7F1C2378Pair s_aCrockerRecoilTasks[2] = {
    {7, 0.0f}, {9, 1.0f},
};
static const TUnk7F1C2378Pair s_aCrockerStage1Tasks2[2] = {
    {0x9D, 0.0f}, {0xA0, 2.0f},
};
static const TUnk7F1C2378Pair s_aCrockerStage1Tasks3[6] = {
    {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
    {0x9D, 0.0f}, {0x9F, 3.0f},
};
static const TUnk7F1C2378Pair s_aCrockerStage2Tasks[6] = {
    {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
    {0x9D, 0.0f}, {0xA1, 2.0f},
};
static const TUnk7F1C2378Pair s_aCrockerStage2Tasks2[12] = {
    {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
    {0x9D, 0.0f}, {0x9F, 3.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
    {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA1, 2.0f},
};
static const TUnk7F1C2378Pair s_aCrockerStage3Tasks[8] = {
    {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0xA0, 2.0f},
    {0x9D, 0.0f}, {0xA0, 2.0f}, {0x9D, 0.0f}, {0x9F, 3.0f},
};
static const TUnk7F1C2378Pair s_aCrockerStage3Tasks2[2] = {
    {0x9D, 0.0f}, {0xA0, 2.0f},
};
// The 13 interrupt ids the constructor registers (lbl_8007133C).
static const TINT s_aCrockerInterruptTasks[13] = {
    0x90, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D,
};

// The schedule names, each with its original label so that the compiler
// emits one address per name (not a common .rodata base register).
static const char s_szCrockerFall[] = "Crocker_Fall";
static const char s_szCrockerSpawnGrunts[] = "Crocker_SpawnGrunts";
static const char s_szCrockerPattern1[] = "Crocker_Pattern1";
static const char s_szCrockerPattern2[] = "Crocker_Pattern2";
static const char s_szCrockerPattern3[] = "Crocker_Pattern3";
static const char s_szCrockerRecoil[] = "Crocker_Recoil";
static const char s_szCrockerStage1A[] = "Crocker_Stage1PatternA";
static const char s_szCrockerStage1B[] = "Crocker_Stage1PatternB";
static const char s_szCrockerStage2A[] = "Crocker_Stage2PatternA";
static const char s_szCrockerStage2B[] = "Crocker_Stage2PatternB";
static const char s_szCrockerStage3A[] = "Crocker_Stage3PatternA";
static const char s_szCrockerStage3B[] = "Crocker_Stage3PatternB";

TClass *ACrockerSchedule::GetClass() const { return &ms_oClass; }
TObject *ACrockerSchedule::CreateTObject() { return new ACrockerSchedule(); }
TObject *ACrockerSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACrockerSchedule(); }

void ACrockerSchedule::InitialiseClass()
{
    g_oUnkCrockerScheduleTable.m_iUnk0 = 0x90;
    g_oUnkCrockerScheduleTable.Get(0x90)->Unk7F1C27E4(0x90, s_aCrockerFallTasks, 5, TNULL, 0, s_szCrockerFall);
    g_oUnkCrockerScheduleTable.Get(0x91)->Unk7F1C27E4(0x91, s_aCrockerFallTasks2, 3, TNULL, 0, s_szCrockerFall);
    g_oUnkCrockerScheduleTable.Get(0x92)->Unk7F1C27E4(0x92, s_aCrockerSpawnTasks, 2, lbl_80197ED4, 2, s_szCrockerSpawnGrunts);
    g_oUnkCrockerScheduleTable.Get(0x93)->Unk7F1C27E4(0x93, s_aCrockerPattern1Tasks, 8, lbl_80197ED4, 2, s_szCrockerPattern1);
    g_oUnkCrockerScheduleTable.Get(0x94)->Unk7F1C27E4(0x94, s_aCrockerPattern3Tasks, 2, lbl_80197ED4, 2, s_szCrockerPattern1);
    g_oUnkCrockerScheduleTable.Get(0x95)->Unk7F1C27E4(0x95, lbl_80197ECC, 1, TNULL, 0, s_szCrockerPattern2);
    g_oUnkCrockerScheduleTable.Get(0x96)->Unk7F1C27E4(0x96, s_aCrockerStage1Tasks, 8, TNULL, 0, s_szCrockerPattern3);
    g_oUnkCrockerScheduleTable.Get(0x97)->Unk7F1C27E4(0x97, s_aCrockerRecoilTasks, 2, lbl_80197EDC, 1, s_szCrockerRecoil);
    g_oUnkCrockerScheduleTable.Get(0x98)->Unk7F1C27E4(0x98, s_aCrockerStage1Tasks2, 2, lbl_80197ED4, 2, s_szCrockerStage1A);
    g_oUnkCrockerScheduleTable.Get(0x99)->Unk7F1C27E4(0x99, s_aCrockerStage1Tasks3, 6, lbl_80197ED4, 2, s_szCrockerStage1B);
    g_oUnkCrockerScheduleTable.Get(0x9A)->Unk7F1C27E4(0x9A, s_aCrockerStage2Tasks, 6, lbl_80197ED4, 2, s_szCrockerStage2A);
    g_oUnkCrockerScheduleTable.Get(0x9B)->Unk7F1C27E4(0x9B, s_aCrockerStage2Tasks2, 12, lbl_80197ED4, 2, s_szCrockerStage2B);
    g_oUnkCrockerScheduleTable.Get(0x9C)->Unk7F1C27E4(0x9C, s_aCrockerStage3Tasks, 8, lbl_80197ED4, 2, s_szCrockerStage3A);
    g_oUnkCrockerScheduleTable.Get(0x9D)->Unk7F1C27E4(0x9D, s_aCrockerStage3Tasks2, 2, lbl_80197ED4, 2, s_szCrockerStage3B);
}

void ACrockerSchedule::DeinitialiseClass() {}

ACrockerSchedule::ACrockerSchedule()
{
    Unk7F1C17FC(1, s_aCrockerInterruptTasks, 13);
}

ACrockerSchedule::~ACrockerSchedule() {}

void ACrockerSchedule::Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk)
{
    AEnemySchedule::Unk7F0C6F68(a_iUnk);
}

void ACrockerSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk >= 0x9D && a_iUnk <= 0x9E)
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(2, -1.0f);
    AEnemySchedule::Unk7F1C0C58(a_iUnk, TFALSE);
}

TBOOL ACrockerSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)m_pUnk20;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;

    switch (a_iUnk) {
    case 0x9D: {
        TVector4 vUnk(0.0f, 0.0f, 0.0f);
        pBehaviour->Unk7F111BB4(&vUnk);
        if (pBehaviour->Unk7F111EDC()) {
            Unk7F1C0C58(a_iUnk, TFALSE);
            return TTRUE;
        }
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, -1))
            pEntity->Unk7F084810(1, -1.0f);
        return TTRUE;
    }
    case 0x9E: {
        TVector4 vUnk(0.0f, 0.0f, 0.0f, -1.0f);
        pBehaviour->Unk7F111BB4(&vUnk);
        if (pBehaviour->Unk7F111EDC()) {
            Unk7F1C0C58(0x9E, TFALSE);
            return TTRUE;
        }
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0x9E))
            pEntity->Unk7F084810(1, -1.0f);
        return TTRUE;
    }
    case 0xA8: {
        TVector4 vUnk(0.0f, 0.0f, 0.0f, -1.0f);
        pBehaviour->Unk7F111CBC(&vUnk);
        if (pBehaviour->Unk7F111EDC()) {
            Unk7F1C0C58(0xA8, TFALSE);
            return TTRUE;
        }
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA8))
            pEntity->Unk7F084810(1, -1.0f);
        return TTRUE;
    }
    case 0x9A: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0x9A))
            pEntity->Unk7F084810(0x93, -1.0f);
        return TTRUE;
    }
    case 0x9B: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0x9B))
            pEntity->Unk7F084810(0x94, -1.0f);
        return TTRUE;
    }
    case 0x9C: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0x9C))
            pEntity->Unk7F084810(0x95, -1.0f);
        return TTRUE;
    }
    case 0x9F: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0x9F))
            pEntity->Unk7F084810(0x96, -1.0f);
        return TTRUE;
    }
    case 0xA0: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA0))
            pEntity->Unk7F084810(0x97, -1.0f);
        return TTRUE;
    }
    case 0xA1: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA1))
            pEntity->Unk7F084810(0x98, -1.0f);
        return TTRUE;
    }
    case 0xA2: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, a_iUnk))
            pEntity->Unk7F084810(0x99, -1.0f);
        return TTRUE;
    }
    case 0xA3: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA3))
            pEntity->Unk7F084810(0x9A, -1.0f);
        return TTRUE;
    }
    case 0xF: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xF))
            pEntity->Unk7F084810(2, -1.0f);
        return TTRUE;
    }
    case 0x9: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 9))
            pEntity->Unk7F084810(0x81, -1.0f);
        return TTRUE;
    }
    case 0xA4: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA4))
            pEntity->Unk7F084810(0x9B, -1.0f);
        return TTRUE;
    }
    case 0xA5: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA5))
            pEntity->Unk7F084810(0x9C, -1.0f);
        return TTRUE;
    }
    case 0xA6: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA6))
            pEntity->Unk7F084810(0x9D, -1.0f);
        return TTRUE;
    }
    case 0xA7: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, a_iUnk))
            pEntity->Unk7F084810(0x9E, -1.0f);
        return TTRUE;
    }
    case 0xA9: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xA9))
            pEntity->Unk7F084810(0x9F, -1.0f);
        return TTRUE;
    }
    case 0xAA: {
        TINT iTask = -1;
        if (m_pUnk18->m_pUnk4 != TNULL)
            iTask = m_pUnk18->m_iUnk8;
        if (!((AAIBehaviour *)m_pUnk20)->Unk7F1B9C20(iTask, 0xAA))
            pEntity->Unk7F084810(0xA0, -1.0f);
        return TTRUE;
    }
    default:
        return AEnemySchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void ACrockerSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    ACrocker *pBoss = (ACrocker *)((char *)m_pUnk0C - 0x10);
    ACrockerBehaviour *pBehaviour = (ACrockerBehaviour *)m_pUnk20;

    switch (a_iUnk) {
    case 9:
    case 0xF:
    case 0xA6:
    case 0xAA:
        if (m_pUnk18->Unk7F0E8424() <= 0.0f)
            return;
        if (m_pUnk18->m_fUnkC <= m_pUnk18->Unk7F0E8424())
            return;
        break;
    case 0x9A:
        if (m_pUnk18->Unk7F0E8424() <= 0.0f ||
            m_pUnk18->m_fUnkC <= m_pUnk18->Unk7F0E8424()) {
            if (m_pUnk18->m_fUnkC <= Unk7F110898())
                return;
        }
        break;
    case 0xA4:
        if (pBoss->Unk7F10EBA8())
            Unk7F1C0C58(a_iUnk, TFALSE);
        if (m_pUnk18->Unk7F0E8424() <= 0.0f)
            return;
        if (m_pUnk18->m_fUnkC <= m_pUnk18->Unk7F0E8424())
            return;
        Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    case 0xA5:
        if (pBoss->Unk7F10EBC4())
            Unk7F1C0C58(a_iUnk, TFALSE);
        if (m_pUnk18->Unk7F0E8424() <= 0.0f)
            return;
        if (m_pUnk18->m_fUnkC <= m_pUnk18->Unk7F0E8424())
            return;
        Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    case 0xA7:
        if (pBoss->Unk7F10F0B0())
            Unk7F1C0C58(a_iUnk, TFALSE);
        if (m_pUnk18->Unk7F0E8424() <= 0.0f)
            return;
        if (m_pUnk18->m_fUnkC <= m_pUnk18->Unk7F0E8424())
            return;
        Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    case 0xA9:
        if (pBoss->Unk7F10F14C())
            Unk7F1C0C58(a_iUnk, TFALSE);
        if (m_pUnk18->Unk7F0E8424() <= 0.0f)
            return;
        if (m_pUnk18->m_fUnkC <= m_pUnk18->Unk7F0E8424())
            return;
        Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    case 0xA8:
        if (pBehaviour->Unk7F111EDC())
            Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    default:
        AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    }
    Unk7F1C0C58(a_iUnk, TFALSE);
}

void *ACrockerSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = TFALSE;
    if (a_iUnk >= g_oUnkCrockerScheduleTable.m_iUnk0)
        bInRange = (a_iUnk < g_oUnkCrockerScheduleTable.m_iUnk0 + 14);
    if (bInRange)
        return g_oUnkCrockerScheduleTable.Get(a_iUnk);
    return AEnemySchedule::Unk7F1C1D6C(a_iUnk);
}

TBOOL ACrockerSchedule::Unk7F1C1548(TINT a_iUnk)
{
    return AEnemySchedule::Unk7F1C1548(a_iUnk);
}

void ACrockerSchedule::Unk7F113820()
{
    TINT iTask = -1;
    if (m_pUnk18->m_pUnk4 != TNULL)
        iTask = (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_iUnk0;
    Unk7F1C0B78(iTask, TFALSE);
}

TClass ACrockerSchedule::ms_oClass("ACrockerSchedule", &AEnemySchedule::ms_oClass,
                                    ACrockerSchedule::CreateTObject,
                                    ACrockerSchedule::CreateTObjectInPlace,
                                    ACrockerSchedule::InitialiseClass,
                                    ACrockerSchedule::DeinitialiseClass,
                                    0x10000, sizeof(ACrockerSchedule), 4);

TUnk7F1C27E4Table<14> g_oUnkCrockerScheduleTable;

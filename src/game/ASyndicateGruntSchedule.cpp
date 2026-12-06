// Unit 0x7F0CC704-0x7F0CD198: ASyndicateGruntSchedule
// (include/game/ASyndicateGruntSchedule.h).

#include <new>
// The original's .rodata has this header's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TVector4.h"
#include "game/AAINavigator.h"
#include "game/AEnemyBehaviour.h"
#include "game/ANTWorldEntity.h"
#include "game/ASyndicateGrunt.h"
#include "game/ASyndicateGruntBehaviour.h"
#include "game/ASyndicateGruntSchedule.h"
#include "game/TUnk80195B7C.h"

// The follow schedule uses a task list built by another unit.
extern const TUnk7F1C2378Pair lbl_80197DE0[1] __asm__("lbl_80197DE0");

// The two interrupt lists after the class name.
static const TINT s_aiASyndicateGruntScheduleFollowTasks[11] = {
    0x26, 0x27, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};
static const TINT s_aiASyndicateGruntScheduleKnockTasks[9] = {
    0x26, 0x27, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB,
};

TClass *ASyndicateGruntSchedule::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntSchedule::CreateTObject() { return (TObject *)new ASyndicateGruntSchedule(); }
TObject *ASyndicateGruntSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASyndicateGruntSchedule(); }

ASyndicateGruntSchedule::ASyndicateGruntSchedule()
{
    Unk7F1C17FC(0, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
    Unk7F1C17FC(1, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
    Unk7F1C17FC(0xD, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
    Unk7F1C17FC(0xE, s_aiASyndicateGruntScheduleFollowTasks, 0xB);
}

void ASyndicateGruntSchedule::InitialiseClass()
{
    static const TUnk7F1C2378Pair s_aASyndicateGruntScheduleFleeTasks[5] = {
        {0x38, 0.0f}, {0x39, 2.0f}, {0x3A, 0.0f}, {0x21, 0.0f}, {0x0F, 1.0f},
    };
    static const TUnk7F1C2378Pair s_aASyndicateGruntScheduleShockTasks[4] = {
        {0x1A, 2.0f}, {0x21, 0.0f}, {0x3B, 1.47f}, {0x1F, 0.0f},
    };
    static const TUnk7F1C2378Pair s_aASyndicateGruntScheduleSparkTasks[4] = {
        {0x1A, 2.0f}, {0x21, 0.0f}, {0x3C, 2.0f}, {0x1F, 0.0f},
    };
    static const TUnk7F1C2378Pair s_aASyndicateGruntScheduleRecoilTasks[2] = {
        {7, 0.0f}, {9, 0.2f},
    };
    static const TUnk7F1C2378Pair s_aASyndicateGruntScheduleKnockDownTasks[2] = {
        {7, 0.0f}, {0xB, 1.0f},
    };

    const void *pList = s_aiASyndicateGruntScheduleFollowTasks;
    g_oUnk80128100.m_iUnk0 = 0x22;
    g_oUnk80128100.Get(0x22)->Unk7F1C27E4(0x22, lbl_80197DE0, 1, pList, 0xB, "GruntSchedule_FollowMobSequence");
    g_oUnk80128100.Get(0x23)->Unk7F1C27E4(0x23, s_aASyndicateGruntScheduleFleeTasks, 5, pList, 0xB, "GruntSchedule_FleeSequence");
    g_oUnk80128100.Get(0x24)->Unk7F1C27E4(0x24, s_aASyndicateGruntScheduleShockTasks, 4, pList, 0xB, "GruntSchedule_ShockSequence");
    g_oUnk80128100.Get(0x25)->Unk7F1C27E4(0x25, s_aASyndicateGruntScheduleSparkTasks, 4, pList, 0xB, "GruntSchedule_SparkSequence");
    g_oUnk80128100.Get(0x26)->Unk7F1C27E4(0x26, s_aASyndicateGruntScheduleRecoilTasks, 2, s_aiASyndicateGruntScheduleKnockTasks, 9, "GruntSchedule_Recoil");
    g_oUnk80128100.Get(0x27)->Unk7F1C27E4(0x27, s_aASyndicateGruntScheduleKnockDownTasks, 2, s_aiASyndicateGruntScheduleKnockTasks, 9, "GruntSchedule_KnockDown");
}

void ASyndicateGruntSchedule::DeinitialiseClass() {}

TBOOL ASyndicateGruntSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.01f;
    switch (a_iUnk) {
    case 0x38: {
        if (Unk7F0CCEA0())
            return TFALSE;
        TVector4 oPoint;
        ((ASyndicateGruntBehaviour *)m_pUnk20)->Unk67(&oPoint, 0);
        if (((AAINavigator *)m_pUnk24)->Unk7F1BD1FC(oPoint, TNULL, -1.0f, 0))
            return TFALSE;
        ((AEnemyBehaviour *)m_pUnk20)->Unk7F1B9C20(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
        ((ASyndicateGrunt *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk40C = 1;
        return TTRUE;
    }
    case 0x3A: {
        ((ASyndicateGrunt *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk40C = 0;
        return TTRUE;
    }
    case 0x3B:
    case 0x3C:
        ((AEnemyBehaviour *)m_pUnk20)->Unk7F1B9C20(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
        return TTRUE;
    case 0x39: {
        TINT iResult = AEnemySchedule::Unk7F1C0EC0(5);
        if (iResult == 1)
            ((AEnemyBehaviour *)m_pUnk20)->Unk7F1B9C20(m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1, a_iUnk);
        return iResult;
    }
    }
    return AEnemySchedule::Unk7F1C0EC0(a_iUnk);
}

void ASyndicateGruntSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x38:
    case 0x3A:
        Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    case 0x9:
    case 0x3C:
        if (Unk7F0C7660())
            Unk7F1C0C58(a_iUnk, 0);
        else
            ((AEnemyBehaviour *)m_pUnk20)->Unk7F0C15AC(0);
        return;
    case 0x3B: {
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
        if (pEntity->Unk7F084624() != 0x21 || (pEntity->m_ucUnkB8 & 1))
            Unk7F1C0C58(0x3B, TFALSE);
        return;
    }
    case 0x39:
        if (Unk7F0C7660())
            Unk7F1C0C58(a_iUnk, 0);
        // Fall through: both tasks hand the delta time to the base class.
    case 0x37:
        AEnemySchedule::Unk7F1C1A70(a_fDeltaTime);
        return;
    case 0xF: {
        TFLOAT fTime = ((AEnemyBehaviour *)m_pUnk20)->Unk7F0C3568();
        TFLOAT fLimit = g_pUnk80195B7C->m_pUnkC->m_fUnk4;
        TBOOL bDone = (fTime <= fLimit * fLimit && fTime >= 0.5f);
        if (!bDone) {
            TUnk7F1C2810 *pManager = m_pUnk18;
            if (!(pManager->Unk7F0E8424() > 0.5f && pManager->m_fUnkC > pManager->Unk7F0E8424()))
                return;
        }
        TINT iTask = m_pUnk18->m_pUnk4 ? (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_iUnk0 : -1;
        Unk7F1C0C58(iTask, 0);
        return;
    }
    default:
        AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
    }
}

void ASyndicateGruntSchedule::Unk7F1C0B78(TINT a_iUnk)
{
    if (a_iUnk == 0x38)
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(2, -1.0f);
    AEnemySchedule::Unk7F1C0B78(a_iUnk);
}

TBOOL ASyndicateGruntSchedule::Unk7F0CCEA0()
{
    TUnk80195B7C *pData = g_pUnk80195B7C;
    TFLOAT fRadius = pData->m_pUnk10->m_fUnk8;
    TVector4 oPoint;
    if (((AAIBehaviour *)m_pUnk20)->Unk7F1B7F84(&oPoint)) {
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
        TFLOAT fDx = oPoint.x - pEntity->m_vTranslation.x;
        TFLOAT fDz = oPoint.z - pEntity->m_vTranslation.z;
        return (fDx * fDx + fDz * fDz) >= fRadius * fRadius;
    }
    return TTRUE;
}

TFLOAT ASyndicateGruntSchedule::Unk7F0C7600()
{
    ASyndicateGrunt *pGrunt = (ASyndicateGrunt *)((TUINT8 *)m_pUnk0C - 0x10);
    ANTCharEntity *pChar = (ANTCharEntity *)m_pUnk0C;
    switch (pGrunt->m_iUnk400) {
    case 0:
        switch (pChar->m_iUnk174) {
        case 6:
            return g_pUnk80195B7C->m_pUnk8->m_fUnk4;
        case 7:
            return g_pUnk80195B7C->m_pUnk8->m_fUnk0;
        }
        break;
    case 1:
        switch (pChar->m_iUnk174) {
        case 6:
            return g_pUnk80195B7C->m_pUnk8->m_fUnk14;
        case 7:
            return g_pUnk80195B7C->m_pUnk8->m_fUnk0;
        }
        break;
    case 2:
        switch (pChar->m_iUnk174) {
        case 6:
            return g_pUnk80195B7C->m_pUnk8->m_fUnk4;
        case 7:
            return g_pUnk80195B7C->m_pUnk8->m_fUnk8;
        }
        break;
    }
    return -1.0f;
}

void *ASyndicateGruntSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80128100.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80128100.m_iUnk0 + 6);
    if (bInRange)
        return g_oUnk80128100.Get(a_iUnk);
    return AEnemySchedule::Unk7F1C1D6C(a_iUnk);
}

TFLOAT ASyndicateGruntSchedule::StrippedHalf() { return 0.5f; }

TUnk7F1C27E4Table<6> g_oUnk80128100;

TClass ASyndicateGruntSchedule::ms_oClass("ASyndicateGruntSchedule", &AEnemySchedule::ms_oClass,
                                          ASyndicateGruntSchedule::CreateTObject,
                                          ASyndicateGruntSchedule::CreateTObjectInPlace,
                                          ASyndicateGruntSchedule::InitialiseClass,
                                          ASyndicateGruntSchedule::DeinitialiseClass,
                                          0x10000, sizeof(ASyndicateGruntSchedule), 4);

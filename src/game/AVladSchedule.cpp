// Unit 0x7F0F1E5C-0x7F0F25A8 (was game/Unk7F0F1E5C.cpp): AVladSchedule
// (include/game/AVladSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's
// "[ERROR]" string after "bad_alloc" (at 0x8006A758).
#include "toshi/TRenderName.h"
#include "toshi/TPString8Static.h"
#include "game/AApplication.h"
#include "game/ABikiniBottomRebelSchedule.h"
#include "game/AEnemy.h"
#include "game/ANTWorldEntity.h"
#include "game/ASSeqState.h"
#include "game/AVlad.h"
#include "game/AVladSchedule.h"

// The task lists, in the order they appear in .rodata. A pair is 8 bytes
// (TUnk7F1C2378Pair), as in ABikiniBottomRebelSchedule.
extern const TUnk7F1C2378Pair s_aVladSummonTasks[2] = {
    {7, 0.0f}, {0x77, 2.67f},
};
extern const TUnk7F1C2378Pair s_aVladShieldTasks[2] = {
    {7, 0.0f}, {0x78, 2.07f},
};
extern const TUnk7F1C2378Pair s_aVladMissileTasks[3] = {
    {7, 0.0f}, {0x79, 3.4f}, {0x0F, 1.0f},
};
extern const TUnk7F1C2378Pair s_aVladClusterTasks[3] = {
    {7, 0.0f}, {0x7A, 3.8f}, {0x0F, 1.0f},
};

// A pair of task lists from a stripped inline member: the original linker
// removed the member but left its constants in this unit's .rodata.
void AVladSchedule::StrippedTasks()
{
    static const TUnk7F1C2378Pair s_aUnkTasks[2] = {
        {0x7B, 1.9f}, {0x7C, 2.9f},
    };
    (void)s_aUnkTasks;
}

extern const TUnk7F1C2378Pair s_aVladTeleportTasks[3] = {
    {7, 0.0f}, {0x7B, 1.9f}, {0x7C, 2.9f},
};

// The default interrupt list at lbl_8006A958, which InitialiseClass uses
// for three of the schedules. It sits between this unit's class name and its
// own table in .rodata.
static const TINT s_aiDefaultTasks[11] = {
    0x53, 0x50, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};

// The schedules to which the constructor lets schedules 0 and 1 interrupt.
static const TINT s_aiUnk8006A984[14] = {
    0x52, 0x51, 0x53, 0x4F, 0x50, 4, 0x16, 0x17, 0x10, 9, 0xA, 0xB, 0x13, 0x14,
};


// Defined after the static objects below so that their constructors run first.
extern TPString8Static s_strL4CS2;

TClass *AVladSchedule::GetClass() const { return &ms_oClass; }
TObject *AVladSchedule::CreateTObject() { return new AVladSchedule(); }
TObject *AVladSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AVladSchedule(); }

void AVladSchedule::InitialiseClass()
{
    const TINT *pList = s_aiDefaultTasks;
    g_oUnk8012913C.m_iUnk0 = 0x4F;
    g_oUnk8012913C.Get(0x4F)->Unk7F1C27E4(0x4F, s_aVladSummonTasks, 2, pList, 11, "Vlad_Summon");
    g_oUnk8012913C.Get(0x50)->Unk7F1C27E4(0x50, s_aVladShieldTasks, 2, TNULL, 0, "Vlad_Shield");
    g_oUnk8012913C.Get(0x53)->Unk7F1C27E4(0x53, s_aVladTeleportTasks, 3, &lbl_80197E40, 1, "Vlad_Teleport");
    g_oUnk8012913C.Get(0x52)->Unk7F1C27E4(0x52, s_aVladClusterTasks, 5, pList, 11, "Vlad_Cluster");
    g_oUnk8012913C.Get(0x51)->Unk7F1C27E4(0x51, s_aVladMissileTasks, 3, pList, 11, "Vlad_Missile");
}

void AVladSchedule::DeinitialiseClass() {}

AVladSchedule::AVladSchedule()
{
    Unk7F1C17FC(0, s_aiUnk8006A984, 14);
    Unk7F1C17FC(1, s_aiUnk8006A984, 14);
}

void AVladSchedule::Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk)
{
    switch (a_iUnk) {
    case 0x77:
    case 0x78:
    case 0x79:
        break;
    case 0x7A:
        ((AVlad *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0F12C0();
        break;
    }
    AEnemySchedule::Unk7F1C0B78(a_iUnk, a_bUnk);
}

void AVladSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk == 0x10) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10);
        pEnemy->Unk7F0C07D8();
        TUnk7F0115C4 *pSingleton = TUnk7F0115C4::ms_pSingleton;
        pSingleton->Unk7F011918(new ASSeqState(
            *(s_strL4CS2.m_oString.m_pPtr
                  ? &s_strL4CS2.m_oString.m_pPtr->m_oString : &TPString8::ms_sEmpty),
            1));
    } else {
        AEnemySchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
    }
}

TBOOL AVladSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x77:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x4E, -1.0f);
        return TTRUE;
    case 0x78:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x53, -1.0f);
        return TTRUE;
    case 0x79:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x4F, -1.0f);
        return TTRUE;
    case 0x7A:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x50, -1.0f);
        return TTRUE;
    case 0x7B:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x51, -1.0f);
        return TTRUE;
    case 0x7C:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x52, -1.0f);
        return TTRUE;
    case 0x10:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x83, -1.0f);
        return TTRUE;
    default:
        return AEnemySchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void AVladSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    TFLOAT fDelta = 0.0f;
    switch (a_iUnk) {
    case 0x7A: {
        TUnk7F1C2810 *pManager = m_pUnk18;
        TFLOAT fTime = pManager->m_fUnkC;
        fDelta = pManager->m_pUnk4 != TNULL
            ? (*pManager->m_pUnk4)[pManager->m_iUnk0].m_fUnk4 : 0.0f;
        if (fTime > fDelta * ((AVlad *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0F12F0())
            Unk7F1C0C58(a_iUnk, 0);
        if (Unk7F0C7660() != 0)
            Unk7F1C0C58(a_iUnk, 0);
        break;
    }
    case 9:
        if (((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8 & 1) {
            Unk7F1C0C58(9, 0);
        } else if (Unk7F0C7660() != 0) {
            Unk7F1C0C58(9, 0);
        } else {
            AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        }
        break;
    case 0x10:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7B:
    case 0x7C:
        if (Unk7F0C7660() != 0)
            Unk7F1C0C58(a_iUnk, 0);
        break;
    }
}

void *AVladSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk8012913C.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk8012913C.m_iUnk0 + 5);
    if (bInRange)
        return g_oUnk8012913C.Get(a_iUnk);
    return AEnemySchedule::Unk7F1C1D6C(a_iUnk);
}

TFLOAT AVladSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass AVladSchedule::ms_oClass("AVladSchedule", &AEnemySchedule::ms_oClass,
                                AVladSchedule::CreateTObject,
                                AVladSchedule::CreateTObjectInPlace,
                                AVladSchedule::InitialiseClass,
                                AVladSchedule::DeinitialiseClass,
                                0x10000, sizeof(AVladSchedule), 4);

TPString8Static s_strL4CS2 = "L4_CS2";

TUnk7F1C27E4Table<5> g_oUnk8012913C;

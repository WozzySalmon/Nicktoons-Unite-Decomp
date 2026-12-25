// Unit 0x7F0E2164-0x7F0E25F8 (was game/AGiantClamSchedule.cpp):
// AGiantClamSchedule (include/game/AGiantClamSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes the header that emits them.
#include "toshi/TRenderName.h"
#include "game/AGiantClamSchedule.h"

// Globals built by other units.
extern const AAITask g_aClamScareTasks[];
extern const AAITask g_aClamIdleTasks[];

// The constants the original holds in this unit's .rodata, in emission order.
extern const AAITask s_aSnapTasks[4] = {
    {7, 0.0f}, {0x5C, 1.53f}, {0x5D, 2.1f}, {0x0F, 0.3f},
};
extern const AAITask s_aTrampolineTasks[2] = {
    {7, 0.0f}, {0x5E, 0.8f},
};
// The int table after the vtable and the class name.
static const TINT s_aiUnkTasks[13] = {
    0x3F, 0x3D, 0x3C, 0x3E, 4, 0x16, 0x17, 0x10, 9, 10, 11, 0x13, 0x14,
};

TClass *AGiantClamSchedule::GetClass() const { return &ms_oClass; }
TObject *AGiantClamSchedule::CreateTObject() { return new AGiantClamSchedule(); }
TObject *AGiantClamSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGiantClamSchedule(); }

void AGiantClamSchedule::InitialiseClass()
{
    const void *pList = s_aiUnkTasks;
    g_oGiantClamSchedules.m_iFirstId = 0x3C;
    g_oGiantClamSchedules.Get(0x3C)->SetSchedule(0x3C, g_aClamScareTasks, 1, pList, 13, "GClamSchedule_Scare");
    g_oGiantClamSchedules.Get(0x3D)->SetSchedule(0x3D, s_aSnapTasks, 4, TNULL, 0, "GClamSchedule_Snap");
    g_oGiantClamSchedules.Get(0x3E)->SetSchedule(0x3E, s_aTrampolineTasks, 2, TNULL, 0, "GClamSchedule_Trampoline");
    g_oGiantClamSchedules.Get(0x3F)->SetSchedule(0x3F, g_aClamIdleTasks, 1, pList, 13, "GClamSchedule_Idle");
}

void AGiantClamSchedule::DeinitialiseClass() {}

AGiantClamSchedule::AGiantClamSchedule() {}

TBOOL AGiantClamSchedule::StartTask(TINT a_iTask)
{
    switch (a_iTask) {
    case 0x5E:
        m_pOwner->SetState(0x3F, -1.0f);
        return TTRUE;
    case 0x5B:
        m_pOwner->SetState(0x3C, -1.0f);
        return TTRUE;
    case 0x5C:
        m_pOwner->m_ucEntityBits |= 0x40;
        m_pOwner->SetState(0x3D, -1.0f);
        return TTRUE;
    case 0x5D:
        m_pOwner->m_ucEntityBits &= ~0x40;
        m_pOwner->SetState(0x3E, -1.0f);
        return TTRUE;
    default:
        return AEnemySchedule::StartTask(a_iTask);
    }
}

void AGiantClamSchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x5E:
        if (IsTaskTimeUp() != 0)
            OnTaskFinished(a_iTask, 0);
        return;
    default:
        AEnemySchedule::UpdateTask(a_iTask, a_fDeltaTime);
    }
}

void *AGiantClamSchedule::GetScheduleData(TINT a_iSchedule)
{
    TBOOL bInRange = 0;
    if (a_iSchedule >= g_oGiantClamSchedules.m_iFirstId)
        bInRange = (a_iSchedule < g_oGiantClamSchedules.m_iFirstId + 4);
    if (bInRange)
        return g_oGiantClamSchedules.Get(a_iSchedule);
    return AEnemySchedule::GetScheduleData(a_iSchedule);
}

TFLOAT AGiantClamSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

TClass AGiantClamSchedule::ms_oClass("AGiantClamSchedule", &AEnemySchedule::ms_oClass,
                                      AGiantClamSchedule::CreateTObject,
                                      AGiantClamSchedule::CreateTObjectInPlace,
                                      AGiantClamSchedule::InitialiseClass,
                                      AGiantClamSchedule::DeinitialiseClass,
                                      0x10000, sizeof(AGiantClamSchedule), 4);

AAIScheduleTable<4> g_oGiantClamSchedules;

// Declared at the top without a size: the code loads their full address.
extern const AAITask g_aClamScareTasks[1] = { {0x5B, 0.9f} };
extern const AAITask g_aClamIdleTasks[1] = { {0xF, 1.0f} };

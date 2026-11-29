// Unit 0x7F0E2164-0x7F0E25F8 (was game/Unk7F0E2164.cpp):
// AGiantClamSchedule (include/game/AGiantClamSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes the header that emits them.
#include "toshi/TRenderName.h"
#include "game/AGiantClamSchedule.h"

// Globals built by other units.
extern const TUnk7F1C2378Pair lbl_80197E18[] __asm__("lbl_80197E18");
extern const TUnk7F1C2378Pair lbl_80197E20[] __asm__("lbl_80197E20");

// The constants the original holds in this unit's .rodata, in emission order.
extern const TUnk7F1C2378Pair s_aSnapTasks[4] = {
    {7, 0.0f}, {0x5C, 1.53f}, {0x5D, 2.1f}, {0x0F, 0.3f},
};
extern const TUnk7F1C2378Pair s_aTrampolineTasks[2] = {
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
    g_oUnk80128BBC.m_iUnk0 = 0x3C;
    g_oUnk80128BBC.Get(0x3C)->Unk7F1C27E4(0x3C, lbl_80197E18, 1, pList, 13, "GClamSchedule_Scare");
    g_oUnk80128BBC.Get(0x3D)->Unk7F1C27E4(0x3D, s_aSnapTasks, 4, TNULL, 0, "GClamSchedule_Snap");
    g_oUnk80128BBC.Get(0x3E)->Unk7F1C27E4(0x3E, s_aTrampolineTasks, 2, TNULL, 0, "GClamSchedule_Trampoline");
    g_oUnk80128BBC.Get(0x3F)->Unk7F1C27E4(0x3F, lbl_80197E20, 1, pList, 13, "GClamSchedule_Idle");
}

void AGiantClamSchedule::DeinitialiseClass() {}

AGiantClamSchedule::AGiantClamSchedule() {}

TBOOL AGiantClamSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x5E:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x3F, -1.0f);
        return TTRUE;
    case 0x5B:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x3C, -1.0f);
        return TTRUE;
    case 0x5C:
        ((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8 |= 0x40;
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x3D, -1.0f);
        return TTRUE;
    case 0x5D:
        // ProDG clears the bit in a 32-bit temporary, then stores the byte.
        {
            TINT iFlags = ((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8;
            iFlags &= ~0x40;
            ((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8 = (TUINT8)iFlags;
        }
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x3E, -1.0f);
        return TTRUE;
    default:
        return AEnemySchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void AGiantClamSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x5E:
        if (Unk7F0C7660() != 0)
            Unk7F1C0C58(a_iUnk, 0);
        return;
    default:
        AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
    }
}

void *AGiantClamSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80128BBC.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80128BBC.m_iUnk0 + 4);
    if (bInRange)
        return g_oUnk80128BBC.Get(a_iUnk);
    return AEnemySchedule::Unk7F1C1D6C(a_iUnk);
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

TUnk7F1C27E4Table<4> g_oUnk80128BBC;


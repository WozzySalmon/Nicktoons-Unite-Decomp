// Unit 0x7F0D5A14-0x7F0D6434 (was game/Unk7F0D5A14.cpp):
// AJellyFishSchedule (include/game/AJellyFishSchedule.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or
// a header that does.
#include "toshi/TRenderName.h"
#include "game/AJellyFishSchedule.h"
#include "game/AJellyFish.h"
#include "game/AAIBehaviour.h"
#include "game/TUnk8019599C.h"
#include "toshi/TVector4.h"

// A task list built by another unit, used as the task override list of two
// of this unit's schedules.
extern const TUnk7F1C2378Pair lbl_80197DF0 __asm__("lbl_80197DF0");

// The int tables after the class name. The first is the constructor's
// interrupt list, the other two are the task lists of the last two schedules.
static const TINT s_aiAJellyFishScheduleTasks[3] = { 0x2B, 0x2A, 0x29 };
static const TINT s_aiAJellyFishScheduleMoveToTasks[5] = { 0x2A, 0x2B, 0x29, 0x2E, 0x2D };
static const TINT s_aiAJellyFishScheduleMoveToEntityTasks[4] = { 0x2A, 0x2B, 0x29, 0x2E };

TClass *AJellyFishSchedule::GetClass() const { return &ms_oClass; }
TObject *AJellyFishSchedule::CreateTObject() { return new AJellyFishSchedule(); }
TObject *AJellyFishSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishSchedule(); }

AJellyFish *AJellyFishSchedule::Unk7F0D5D20() const
{
    return (AJellyFish *)m_pUnk0C;
}


AJellyFishSchedule::AJellyFishSchedule()
{
    Unk7F1C17FC(1, s_aiAJellyFishScheduleMoveToTasks, 5);
}

void AJellyFishSchedule::InitialiseClass()
{
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleZapTasks[2] = { {7, 0.0f}, {0x3D, 0.2f} };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleRecoilTasks[2] = { {7, 0.0f}, {9, 0.3f} };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleStunTasks[6] = {
        {7, 0.0f}, {0x3E, 2.3f}, {0x3F, 8.0f}, {0x40, 1.5f}, {0x41, 1.5f}, {0x45, 0.2f},
    };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleTrampolineTasks[6] = {
        {7, 0.0f}, {0x44, 0.2f}, {0x3F, 3.0f}, {0x40, 1.5f}, {0x41, 1.5f}, {0x45, 0.2f},
    };
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleMoveTasks[2] = { {0x42, 0.0f}, {0x43, 0.0f} };
    // The third pair is unused; the fourth belongs to a stripped inline function.
    static const TUnk7F1C2378Pair s_aAJellyFishScheduleMoveEntityTasks[4] = {
        {0x42, 0.0f}, {0x43, 0.0f}, {0, 0.0f}, {0x0F, 10.0f},
    };

    const void *pList = s_aiAJellyFishScheduleTasks;
    g_oUnk801286BC.m_iUnk0 = 0x29;
    g_oUnk801286BC.Get(0x29)->Unk7F1C27E4(0x29, s_aAJellyFishScheduleZapTasks, 2, pList, 3, "JellySchedule_ZapAttack");
    g_oUnk801286BC.Get(0x2A)->Unk7F1C27E4(0x2A, s_aAJellyFishScheduleRecoilTasks, 2, "JellySchedule_Recoil", 3, "JellySchedule_Recoil");
    g_oUnk801286BC.Get(0x2B)->Unk7F1C27E4(0x2B, s_aAJellyFishScheduleStunTasks, 6, &lbl_80197DF0, 1, "JellySchedule_Stun");
    g_oUnk801286BC.Get(0x2C)->Unk7F1C27E4(0x2C, s_aAJellyFishScheduleTrampolineTasks, 6, &lbl_80197DF0, 1, "JellySchedule_Trampoline");
    g_oUnk801286BC.Get(0x2D)->Unk7F1C27E4(0x2D, s_aAJellyFishScheduleMoveTasks, 2, s_aiAJellyFishScheduleMoveToTasks, 4, "JELLYSCHEDULE_MoveTo");
    g_oUnk801286BC.Get(0x2E)->Unk7F1C27E4(0x2E, s_aAJellyFishScheduleMoveEntityTasks, 3, s_aiAJellyFishScheduleMoveToEntityTasks, 5, "JELLYSCHEDULE_MoveToEntity");
}

void AJellyFishSchedule::DeinitialiseClass() {}

void AJellyFishSchedule::Unk8()
{
    m_pUnk20 = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAIBehaviour>();
    ((TINT *)m_aUnk1C)[0] = 0;
}

void *AJellyFishSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = TFALSE;
    if (a_iUnk >= g_oUnk801286BC.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk801286BC.m_iUnk0 + 6);
    if (bInRange)
        return g_oUnk801286BC.Get(a_iUnk);
    return AAISchedule::Unk7F1C1D6C(a_iUnk);
}

TBOOL AJellyFishSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;

    switch (a_iUnk) {
    case 0x3D:
        Unk7F0D5D20()->Unk7F0D4058(0);
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(0x2D, -1.0f);
        return TTRUE;
    case 0x3E:
        Unk7F0D5D20()->Unk7F0D4058(1);
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(0x2E, -1.0f);
        return TTRUE;
    case 0x3F:
        Unk7F0D5D20()->Unk7F0D4058(2);
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(2, -1.0f);
        return TTRUE;
    case 0x40:
        Unk7F0D5D20()->Unk7F0D4058(4);
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(2, -1.0f);
        return TTRUE;
    case 0x41:
        Unk7F0D5D20()->Unk7F0D4058(3);
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(2, -1.0f);
        return TTRUE;
    case 0x45:
        Unk7F0D5D20()->Unk7F0D4058(5);
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(0x2F, -1.0f);
        return TTRUE;
    case 0x44:
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(0x30, -1.0f);
        return TTRUE;
    case 0x42:
        Unk7F0D5D20()->Unk7F0D4B14();
        return TTRUE;
    case 0x43: {
        Unk7F0D5D20()->Unk7F0D4B14();
        AJellyFish *pOwner = (AJellyFish *)m_pUnk0C;
        TVector4 oFrom = pOwner->m_vTranslation;
        TVector4 oTo = Unk7F0D5D20()->m_vTranslation1C0;
        TVector4 oOut;
        Unk7F0D5D20()->Unk7F0D4780(oFrom, oTo, oOut);
        TINT iArg = m_pUnk18->m_pUnk4 ? m_pUnk18->m_iUnk8 : -1;
        if (m_pUnk20->Unk7F1B9C20(iArg, 0x43) == TFALSE)
            pOwner->Unk7F084810(0x31, -1.0f);
        return TTRUE;
    }
    case 0x07:
        Unk7F0D5D20()->Unk7F0D4D1C(0);
        return TTRUE;
    case 0x0F:
        Unk7F0D5D20()->Unk7F0D4058(2);
        ((AJellyFish *)m_pUnk0C)->Unk7F084810(2, -1.0f);
        return TTRUE;
    default:
        return AAISchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void AJellyFishSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    AJellyFish *pOwner = (AJellyFish *)m_pUnk0C;
    TUnk7F1C2810 *pUnk = (TUnk7F1C2810 *)pOwner;

    switch (a_iUnk) {
    case 0x09:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x44:
    case 0x45: {
        TFLOAT fValue = pUnk->Unk7F0E8424();
        if (!(fValue <= 0.0f))
            return;
        if (!(pUnk->Unk7F0E8438() <= fValue))
            return;
        Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    }
    case 0x0F:
        if (!(pUnk->Unk7F0E8438() < TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk94))
            Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    case 0x43: {
        AJellyFish *pJelly = (AJellyFish *)((ANTEntityComponent *)m_pUnk0C);
        TVector4 oTo = pJelly->m_vTranslation1C0;
        if (TVector4::VEC_ZERO.IsEqual(oTo)) {
            Unk7F1C0B78(a_iUnk, TTRUE);
            return;
        }
        if (!(TVector4::DistanceSq(pOwner->m_vTranslation, oTo) > 0.01f))
            Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    }
    default:
        AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
    }
}

void AJellyFishSchedule::Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk)
{
    switch (a_iUnk) {
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x42:
    case 0x45:
        return;
    default:
        AAISchedule::Unk7F1C0B78(a_iUnk, a_bUnk);
    }
}

void AJellyFishSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk != 0x43) {
        if (a_iUnk > 0x43) {
            if (a_iUnk == 0x44) {
            } else if (a_iUnk == 0x45) {
                Unk7F0D5D20()->Unk7F0D4058(0);
            }
        }
    } else {
        Unk7F0D5D20()->Unk7F0D4D1C(1);
    }
    AAISchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

TClass AJellyFishSchedule::ms_oClass("AJellyFishSchedule", &AAISchedule::ms_oClass,
                                     AJellyFishSchedule::CreateTObject,
                                     AJellyFishSchedule::CreateTObjectInPlace,
                                     AJellyFishSchedule::InitialiseClass,
                                     AJellyFishSchedule::DeinitialiseClass,
                                     0x10000, sizeof(AJellyFishSchedule), 4);

TUnk7F1C27E4Table<6> g_oUnk801286BC;

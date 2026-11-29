// Unit 0x7F0DEA30-0x7F0DF328: AGhostPirateSchedule
// (include/game/AGhostPirateSchedule.h).

#include <new>
#include "game/AGhostPirateSchedule.h"
#include "toshi/TSkeleton.h"

static const TUnk7F1C2378Pair s_aAGhostPirateScheduleTasks[11] = {
    {0x4B, 0.0f}, {0x1A, 3.0f}, {0x21, 0.0f}, {0x56, 0.77f}, {0x4A, 0.0f},
    {0x57, 4.24f}, {0x4B, 0.0f}, {0x58, 1.2f}, {0x59, 2.5f}, {0x5A, 0.1f},
    {0x1F, 0.0f},
};

static const TINT s_aAGhostPirateScheduleIds[4] = {4, 0x16, 0x17, 0x10};

TClass *AGhostPirateSchedule::GetClass() const { return &ms_oClass; }

TObject *AGhostPirateSchedule::CreateTObject() { return new AGhostPirateSchedule(); }

TObject *AGhostPirateSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostPirateSchedule(); }

TClass AGhostPirateSchedule::ms_oClass("AGhostPirateSchedule", &AGhostSchedule::ms_oClass,
                                       AGhostPirateSchedule::CreateTObject,
                                       AGhostPirateSchedule::CreateTObjectInPlace,
                                       AGhostPirateSchedule::InitialiseClass,
                                       AGhostPirateSchedule::DeinitialiseClass, 0x10000,
                                       sizeof(AGhostPirateSchedule), 16);

static TUnk7F1C27E4Table<1> s_oAGhostPirateScheduleTable;

AGhostPirateSchedule::AGhostPirateSchedule()
{
    Unk7F1C17FC(0, s_aAGhostPirateScheduleIds, 4);
    Unk7F1C17FC(1, s_aAGhostPirateScheduleIds, 4);
    Unk7F1C17FC(4, s_aAGhostPirateScheduleIds, 4);
    Unk7F1C17FC(0xD, s_aAGhostPirateScheduleIds, 4);
    Unk7F1C17FC(0x11, s_aAGhostPirateScheduleIds, 4);
    Unk7F0C591C(s_aAGhostPirateScheduleIds);
}

void AGhostPirateSchedule::InitialiseClass()
{
    s_oAGhostPirateScheduleTable.m_iUnk0 = 0x3A;
    s_oAGhostPirateScheduleTable.m_aRecords[0].Unk7F1C27E4(0x3A, s_aAGhostPirateScheduleTasks, 0xB, s_aAGhostPirateScheduleIds, 4,
                                                 "GHOSTPIRATESCHEDULE_RageAttack");
}

void AGhostPirateSchedule::DeinitialiseClass() {}



TINT AGhostPirateSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    (m_pUnk18)->m_fUnkC = 0.0f;

    // The schedule is a component; its owner's AEnemy subobject is at -0x10.
    switch (a_iUnk) {
    case 0x56:
    case 0x5A:
        return static_cast<AGhostPirateBehaviour *>(m_pUnk20)->Unk7F1B9C20((m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1), a_iUnk);
    case 0x58: {
        (static_cast<TUnk7F0DB188Motor *>(static_cast<ANTWorldEntity *>(m_pUnk0C)->m_pMotor))->Unk18(TVector4::VEC_ZERO);
        TUnk7F0DB188Motor *pMotor = static_cast<TUnk7F0DB188Motor *>(static_cast<ANTWorldEntity *>(m_pUnk0C)->m_pMotor);
        pMotor->m_fUnk64 = pMotor->m_vUnk30.MagnitudeXZ();
        return static_cast<AGhostPirateBehaviour *>(m_pUnk20)->Unk7F1B9C20((m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1), 0x58);
    }
    case 0x59:
        ((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0DDEF0(1);
        return static_cast<AGhostPirateBehaviour *>(m_pUnk20)->Unk7F1B9C20((m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1), 0x59);
    case 0x57: {
        ((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0DD9E4(1);
        (static_cast<TUnk7F0DAF60Entity *>(m_pUnk0C))->m_iUnk468 = 1;
        (static_cast<TUnk7F0DAF60Entity *>(m_pUnk0C))->m_fUnk15C = TUnk80195B34::ms_pSingleton->m_fUnk14;
        TUINT8 aUnk[16];
        AGhostPirateBehaviour *pTarget = static_cast<AGhostPirateBehaviour *>(m_pUnk20);
        if (pTarget->Unk7F0C2374(aUnk, -1, 0, 1, 0, 0, pTarget, TUnk80195B34::ms_pSingleton->m_fUnk1C) != 0) {
            m_fUnk44 = Unk7F0C7624();
            return pTarget->Unk7F1B9C20((m_pUnk18->m_pUnk4 != TNULL ? m_pUnk18->m_iUnk8 : -1), a_iUnk);
        }
        return 0;
    }
    case 0x2A:
        ((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0DD9E4(1);
        return AGhostSchedule::Unk7F1C0EC0(0x2A);
    default:
        return AGhostSchedule::Unk7F1C0EC0(a_iUnk);
    }
}

void AGhostPirateSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    TINT iUnk = a_iUnk;
    switch (iUnk) {
    case 0x57: {
        if (Unk7F0C7660() != 0) {
            Unk7F1C0C58(0x57, 0);
            break;
        }
        m_fUnk44 -= a_fDeltaTime;
        if (m_fUnk44 > -1.0f) {
            m_fUnk44 = Unk7F0C7624();
            TUINT8 aUnk[16];
            if (static_cast<AGhostPirateBehaviour *>(m_pUnk20)->Unk7F0C2374(aUnk, -1, 0, 1, 0, 0, m_pUnk20, TUnk80195B34::ms_pSingleton->m_fUnk1C) != 0)
                static_cast<AGhostPirateBehaviour *>(m_pUnk20)->Unk7F1B9C20(-1, 0x57);
            else
                Unk7F1C0B78(0x57, 0);
            break;
        }
        static_cast<AGhostPirateBehaviour *>(m_pUnk20)->Unk7F0C3568();
        if (static_cast<AGhostPirateBehaviour *>(m_pUnk20)->Unk7F1B9350(0xF) == 0)
            Unk7F1C1A70(a_fDeltaTime);
        break;
    }
    case 0x56:
    case 0x5A:
        if (Unk7F0C7660() != 0)
            Unk7F1C0C58(iUnk, 0);
        break;
    default:
        AGhostSchedule::Unk7F1C0358(iUnk, a_fDeltaTime);
        break;
    }
}

void AGhostPirateSchedule::Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk)
{
    TINT iAttack = a_iUnk;

    if (a_iUnk > 0x57) {
        AGhostSchedule::Unk7F1C0B78(a_iUnk, a_bUnk);
        return;
    }
    if (a_iUnk == 0x57)
        iAttack = 0x57;
    else if (a_iUnk == 0x2A)
        iAttack = 0x2A;
    else {
        AGhostSchedule::Unk7F1C0B78(a_iUnk, a_bUnk);
        return;
    }
    Unk7F1C0C58(iAttack, a_bUnk);
}

void AGhostPirateSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    switch (a_iUnk) {
    case 0x57:
        if (Unk7F0C7660() == 0)
            return;
        static_cast<AAINavigator *>(m_pUnk24)->Unk7F1BCC7C(1);
        ((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0DD9E4(0);
        break;
    case 0x2A:
        ((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0DD9E4(0);
        break;
    case 0x59:
        ((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0DDEF0(0);
        break;
    }
    AGhostSchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

TFLOAT AGhostPirateSchedule::Unk7F0C7600()
{
    TUnk7F0DAF60Entity *pEntity = static_cast<TUnk7F0DAF60Entity *>(m_pUnk0C);
    if (pEntity->m_iUnk174 == 0xF)
        return TUnk80195B34::ms_pSingleton->m_fUnk10;
    return AGhostSchedule::Unk7F0C7600();
}

void *AGhostPirateSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TINT iBase = s_oAGhostPirateScheduleTable.m_iUnk0;
    TBOOL bFound = a_iUnk >= iBase && a_iUnk < iBase + 1;
    if (bFound)
        return &s_oAGhostPirateScheduleTable.m_aRecords[a_iUnk - iBase];
    return AGhostSchedule::Unk7F1C1D6C(a_iUnk);
}


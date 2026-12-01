// Unit 0x7F0F86F8-0x7F0F8F28 (will be game/AGhostRatSchedule.cpp):
// AGhostRatSchedule (include/game/AGhostRatSchedule.h).

#include <new>
// The original's .rodata has TRenderName's two strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AGhostRatSchedule.h"
#include "game/AAINavigator.h"
#include "game/AAIBehaviour.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/TUnk80195B40.h"
#include "toshi/TRandom.h"
#include "toshi/TVector4.h"

extern const TINT lbl_80197E4C __asm__("lbl_80197E4C");
extern const TUnk7F1C2378Pair lbl_80197E44[] __asm__("lbl_80197E44");

TClass *AGhostRatSchedule::GetClass() const { return &ms_oClass; }
TObject *AGhostRatSchedule::CreateTObject() { return new AGhostRatSchedule(); }
TObject *AGhostRatSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostRatSchedule(); }

AGhostRatSchedule::AGhostRatSchedule()
{
    Unk7F1C17FC(1, &lbl_80197E4C, 1);
    Unk7F1C17FC(4, &lbl_80197E4C, 1);
    Unk7F1C17FC(0, &lbl_80197E4C, 1);
}

void AGhostRatSchedule::InitialiseClass()
{
    // The task lists, in the original's .rodata order.
    static const TUnk7F1C2378Pair s_aIdleTasks[3] = {
        {0x6F, 0.0f}, {4, 0.0f}, {0x0F, 0.0f},
    };
    static const TUnk7F1C2378Pair s_aWanderTasks[2] = {
        {0x6C, 0.0f}, {4, 0.0f},
    };
    static const TUnk7F1C2378Pair s_aDeathTasks[3] = {
        {7, 0.0f}, {0x10, 1.33f}, {0x22, 1.5f},
    };
    static const TUnk7F1C2378Pair s_aHideTasks[3] = {
        {0x6D, 0.0f}, {4, 0.0f}, {0x6E, 0.0f},
    };
    g_oUnk80129390.m_iUnk0 = 0x5B;
    g_oUnk80129390.Get(0x5B)->Unk7F1C27E4(0x5B, lbl_80197E44, 1, &lbl_80197E4C, 1, "GhostRatSchedule_Idle");
    g_oUnk80129390.Get(0x5C)->Unk7F1C27E4(0x5C, s_aIdleTasks, 3, &lbl_80197E4C, 1, "GhostRatSchedule_Wander");
    g_oUnk80129390.Get(0x5D)->Unk7F1C27E4(0x5D, s_aWanderTasks, 2, &lbl_80197E4C, 1, "GhostRatSchedule_WanderBack");
    g_oUnk80129390.Get(0x5F)->Unk7F1C27E4(0x5F, s_aHideTasks, 3, &lbl_80197E4C, 1, "GhostRatSchedule_Hide");
    g_oUnk80129390.Get(0x5E)->Unk7F1C27E4(0x5E, s_aDeathTasks, 3, TNULL, 0, "GhostRatSchedule_Death");
}

void AGhostRatSchedule::DeinitialiseClass() {}

void *AGhostRatSchedule::Unk7F0F87D8()
{
    return (void *)((TUINT8 *)m_pUnk0C - 0x10);
}

TBOOL AGhostRatSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    TFLOAT fZero = 0.0f;
    m_pUnk18->m_fUnkC = fZero;
    switch (a_iUnk) {
    case 0x6C: {
        TVector4 oDir = ((ANTCharEntity *)m_pUnk0C)->Unk7F084050();
        oDir.Multiply(-3.0f);
        oDir.w = fZero;
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
        TVector4 oTarget = pEntity->m_vTranslation + oDir;
        return !((AAINavigator *)m_pUnk24)->Unk7F1BD1FC(oTarget, 0, 0, 0.01f);
    }
    case 0x6D: {
        void *pRat = Unk7F0F87D8();
        ANTWorldEntity *pGhost = ((AGhostRat *)pRat)->m_pUnk400;
        return !((AAINavigator *)m_pUnk24)->Unk7F1BD1FC(pGhost->m_vTranslation, 0, 0,
                            pGhost->m_fUnk80);
    }
    case 0x6E:
        ((AGhostRat *)Unk7F0F87D8())->Unk7F0F7F00();
        return TTRUE;
    case 0x6F: {
        m_fUnk5C = g_pUnk80195B40->m_fUnk10;
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);
        TVector4 oVector = ((AAIBehaviour *)m_pUnk20)->Unk7F1B7858(g_pUnk80195B40->m_fUnk14);
        return !((AAINavigator *)m_pUnk24)->Unk7F1BD1FC(oVector, 0, 0, 0.01f);
    }
    case 0x0F: {
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        TFLOAT fMax = g_pUnk80195B40->m_fUnk20;
        TFLOAT fMin = g_pUnk80195B40->m_fUnk1C;
        m_fUnk58 = pRandom->GetFloat() * (fMax - fMin) + fMin;
        ((ANTCharEntity *)((TUINT8 *)Unk7F0F87D8() + 0x10))->Unk7F07F5BC(0);
        break;
    }
    default:
        break;
    }
    return AEnemySchedule::Unk7F1C0EC0(a_iUnk);
}

void AGhostRatSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    TFLOAT fDeltaTime = g_pUnk80195B40->m_fUnk14;
    switch (a_iUnk) {
    case 0x6F: {
        TFLOAT fTime = m_fUnk5C - fDeltaTime;
        m_fUnk5C = fTime;
        if (fTime > 0.0f) {
            AEnemySchedule::Unk7F1C1A70(a_fDeltaTime);
            return;
        }
        TVector4 oVector = ((AAIBehaviour *)m_pUnk20)->Unk7F1B7858(g_pUnk80195B40->m_fUnk14);
        if (((AAINavigator *)m_pUnk24)->Unk7F1BD1FC(oVector, 0, 0, 0.01f) != 0)
            Unk7F1C0C58(0x6F, TFALSE);
        else
            m_fUnk5C = g_pUnk80195B40->m_fUnk10;
        return;
    }
    case 0x0F: {
        if (m_pUnk18->Unk7F0E8424() != 0.0f) {
            AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
            return;
        }
        TFLOAT fTime = m_fUnk58 - fDeltaTime;
        m_fUnk58 = fTime;
        if (fTime <= 0.0f)
            Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    }
    case 0x6C:
    case 0x6D:
    case 0x6E:
        Unk7F1C0C58(a_iUnk, TFALSE);
        return;
    default:
        AEnemySchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    }
}

void AGhostRatSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk == 0x0F) {
        TUINT32 uiRat = (TUINT32)Unk7F0F87D8() + 0x10;
        ((ANTCharEntity *)uiRat)->Unk7F07F5BC(1);
    }
    AEnemySchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

void *AGhostRatSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TBOOL bInRange = 0;
    if (a_iUnk >= g_oUnk80129390.m_iUnk0)
        bInRange = (a_iUnk < g_oUnk80129390.m_iUnk0 + 5);
    if (bInRange)
        return g_oUnk80129390.Get(a_iUnk);
    return AEnemySchedule::Unk7F1C1D6C(a_iUnk);
}

TClass AGhostRatSchedule::ms_oClass("AGhostRatSchedule", &AEnemySchedule::ms_oClass,
                                     AGhostRatSchedule::CreateTObject,
                                     AGhostRatSchedule::CreateTObjectInPlace,
                                     AGhostRatSchedule::InitialiseClass,
                                     AGhostRatSchedule::DeinitialiseClass, 0x10000,
                                     sizeof(AGhostRatSchedule), 4);

TUnk7F1C27E4Table<6> g_oUnk80129390;

// Stand-in for an inline member removed by the original linker: it leaves
// the -1.0f after Unk7F1C0358's 0.01f in this unit's .rodata (TSTRIPPED).
TFLOAT AGhostRatSchedule::StrippedConstant()
{
    static const TFLOAT s_fNegOne[1] = {-1.0f};
    return s_fNegOne[0];
}

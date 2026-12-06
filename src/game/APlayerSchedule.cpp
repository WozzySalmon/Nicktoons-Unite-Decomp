// Unit 0x7F0B2868-0x7F0B48CC (to become game/APlayerSchedule.cpp):
// APlayerSchedule (include/game/APlayerSchedule.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is to long..." string
// between "bad_alloc" and the schedule tables.
#include "toshi/TRenderName.h"
#include "game/APlayerSchedule.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/AAINavigator.h"
#include "game/AAIMoveProbe.h"
#include "game/ARandom.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk7F0B475CList.h"
#include "game/TUnk7F2913C4.h"
#include "game/ANTCharEntity.h"
#include "game/AConsoleVar.h"

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");


// The game's square-in-a-box intersection test (game/Unk7F28F5D8.cpp).
extern const TINT s_aAPlayerScheduleInterruptIds[6];
extern TUnk7F1C27E4Table<6> g_oAPlayerScheduleDefinitions;

// The two one-task tables are declared without a size here and defined
// below: the original reaches them with lis/addi although they sit in
// .sdata2.
extern const TUnk7F1C2378Pair s_aAPlayerScheduleShieldTasks[];
extern const TUnk7F1C2378Pair s_aAPlayerScheduleChainedStruggleTasks[];
static const TINT s_aAPlayerScheduleEndInterrupts[1] = {0x74};
static const TINT s_aAPlayerScheduleAttackInterrupts[1] = {2};
static const TINT s_aAPlayerScheduleDeathInterrupts[1] = {0x71};
static const TUnk7F1C2378Pair s_aAPlayerScheduleAttackTasks[6] = {
    {0x11, 0.0f}, {0x0F, 0.01f}, {0x12, 0.3f},
    {0x13, 0.1f}, {0x14, 0.1f}, {0x0F, 0.1f},
};
static const TUnk7F1C2378Pair s_aAPlayerScheduleSeeSawTasks[4] = {
    {4, 0.0f}, {0xBD, 10.0f}, {0xBC, 0.0f}, {4, 0.0f},
};
static const TUnk7F1C2378Pair s_aAPlayerScheduleBoulderTasks[2] = {
    {0x16, 0.0f}, {4, 0.0f},
};
static const TUnk7F1C2378Pair s_aAPlayerSchedulePlayerDeathTasks[2] = {
    {7, 0.0f}, {0x10, 8.0f},
};

TClass *APlayerSchedule::GetClass() const { return &ms_oClass; }

const TUnk7F1C2378Pair s_aAPlayerScheduleChainedStruggleTasks[1] = {{0x15, 1.5f}};
const TUnk7F1C2378Pair s_aAPlayerScheduleShieldTasks[1] = {{0x17, 1.0f}};
TObject *APlayerSchedule::CreateTObject() { return new APlayerSchedule(); }
TObject *APlayerSchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APlayerSchedule(); }

void APlayerSchedule::InitialiseClass()
{
    const TINT *pInts = s_aAPlayerScheduleInterruptIds;
    g_oAPlayerScheduleDefinitions.m_iUnk0 = 0x70;
    g_oAPlayerScheduleDefinitions.Get(0x70)->Unk7F1C27E4(0x70, s_aAPlayerScheduleAttackTasks, 6, pInts, 6,
                                         "PlayerSchedule_AttackSequence");
    g_oAPlayerScheduleDefinitions.Get(0x71)->Unk7F1C27E4(0x71, s_aAPlayerScheduleSeeSawTasks, 4, TNULL, 0,
                                         "PlayerSchedule_SeeSawAssist");
    g_oAPlayerScheduleDefinitions.Get(0x72)->Unk7F1C27E4(0x72, s_aAPlayerScheduleBoulderTasks, 2, TNULL, 0,
                                         "PlayerSchedule_BoulderRun");
    g_oAPlayerScheduleDefinitions.Get(0x73)->Unk7F1C27E4(0x73, s_aAPlayerScheduleShieldTasks, 1, TNULL, 0,
                                         "PlayerSchedule_Shield");
    g_oAPlayerScheduleDefinitions.Get(0x74)->Unk7F1C27E4(0x74, s_aAPlayerScheduleChainedStruggleTasks, 1, pInts, 6,
                                         "PlayerSchedule_ChainedStruggle");
    g_oAPlayerScheduleDefinitions.Get(0x75)->Unk7F1C27E4(0x75, s_aAPlayerSchedulePlayerDeathTasks, 2, TNULL, 0,
                                         "PlayerSchedule_PlayerDeath");
}

void APlayerSchedule::DeinitialiseClass() {}

APlayerSchedule::APlayerSchedule()
{
    m_pUnk40 = TNULL;
    Unk7F1C17FC(1, s_aAPlayerScheduleAttackInterrupts, 1);
    Unk7F1C17FC(0x70, s_aAPlayerScheduleAttackInterrupts, 1);
    Unk7F1C17FC(1, s_aAPlayerScheduleDeathInterrupts, 1);
    Unk7F1C17FC(0x70, s_aAPlayerScheduleDeathInterrupts, 1);
    Unk7F1C17FC(2, s_aAPlayerScheduleDeathInterrupts, 1);
    Unk7F1C17FC(1, s_aAPlayerScheduleEndInterrupts, 1);
}

void APlayerSchedule::Unk7F1C0B78(TINT a_iUnk)
{
    // A local, not a literal: the original compares >= 0x11 (cmpwi 0x11;
    // blt), which GCC would fold into > 0x10 for a literal.
    TINT iFirst = 0x11;
    if (a_iUnk <= 0x15) {
        if (a_iUnk >= iFirst)
            (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(2, -1.0f);
    }
    AAISchedule::Unk7F1C0B78(a_iUnk);
}

void APlayerSchedule::Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk)
{
    switch (a_iUnk) {
    case 0x12:
    case 0x13:
        break;
    case 0x14:
    case 0x15:
        (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(2, -1.0f);
        break;
    case 6:
        (static_cast<ANTCharEntity *>(m_pUnk0C))->m_fUnk160 = 0.0f;
        break;
    case 0x17:
        (static_cast<APlayerEntity *>(m_pUnk0C))->Unk7F09D14C(1, 0);
        break;
    }
    AAISchedule::Unk7F1C0C58(a_iUnk, a_bUnk);
}

void TUnk7F0B475CList::AddImpl(ANTWorldEntity **a_ppEntity)
{
    TINT iCount = ++m_iCount;
    if (iCount <= 4) {
        ANTWorldEntity *pEntity = *a_ppEntity;
        m_apEntities[iCount] = pEntity;
    }
}
TINT TUnk7F0B475CList::Count() const { return m_iCount + 1; }
ANTWorldEntity **TUnk7F0B475CList::Get(TINT a_iIndex) { return &m_apEntities[a_iIndex]; }

TBOOL APlayerSchedule::Unk7F0B2C40()
{
    if ((static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B9338() == TNULL)
        return 0;
    TVector4 vec;
    (static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B7F84(&vec);
    TFLOAT fDist = TVector4::Distance((static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation, vec);
    TFLOAT f1, f2;
    (static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B7F64(&f1, &f2);
    TBOOL bResult = 0;
    if (!(fDist + 1.44f < f1 * f1))
        bResult = fDist - 1.44f <= f2 * f2;
    return bResult;
}

TBOOL APlayerSchedule::Unk7F0B3E24(const TVector4 &a_rDirection, TFLOAT *a_pfRadius,
                                   TFLOAT a_fLimit)
{
    ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pUnk0C);
    AAIMoveProbe *pProbe = pOwner->m_oComponents.m_pMoveProbe;
    TVector4 vStart;
    vStart.Multiply(a_rDirection, *a_pfRadius);
    TVector4 vGoal;
    vGoal.x = pOwner->m_vTranslation.x + vStart.x;
    vGoal.y = pOwner->m_vTranslation.y + vStart.y;
    vGoal.z = pOwner->m_vTranslation.z + vStart.z;
    vGoal.w = pOwner->m_vTranslation.w;
    TINT iResult = pProbe->CheckGroundMove(pOwner->m_vTranslation, vGoal, 1);
    if (iResult <= 4) {
        if (iResult >= 3) {
        } else if (iResult >= 0 && TVector4::DistanceSq(pOwner->m_vTranslation, vGoal) < a_fLimit * a_fLimit)
            return 0;
        else {
            TVector4 vHit;
            vHit.x = vGoal.x;
            vHit.y = vGoal.y;
            vHit.z = vGoal.z;
            vHit.w = vGoal.w;
            *a_pfRadius = TVector4::Distance(pOwner->m_vTranslation, vHit);
            return 1;
        }
    } else if (iResult == 5) {
        *a_pfRadius = TVector4::Distance(vGoal, pOwner->m_vTranslation);
        return 1;
    }
    TVector4 vFar;
    vFar.Multiply(a_rDirection, *a_pfRadius);
    TVector4 vGoal2;
    vGoal2.x = pOwner->m_vTranslation.x + vFar.x;
    vGoal2.y = pOwner->m_vTranslation.y + vFar.y;
    vGoal2.z = pOwner->m_vTranslation.z + vFar.z;
    vGoal2.w = pOwner->m_vTranslation.w;
    return pProbe->CheckJumpMove(pOwner->m_vTranslation, vGoal2, 1) == 5;
}

TBOOL APlayerSchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x11: {
        TVector4 vUnk;
        TBOOL bResult = TTRUE;
        (static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B97F0(&vUnk);
        ANTWorldEntity *pTarget = static_cast<ANTWorldEntity *>(static_cast<AAIBehaviour *>(m_pUnk20)->Unk7F1B9338());
        if (pTarget == TNULL)
            bResult = 0;
        if (bResult == 0)
            return 0;
        pTarget = static_cast<ANTWorldEntity *>(static_cast<AAIBehaviour *>(m_pUnk20)->Unk7F1B9338());
        TVector4 vDelta;
        vDelta.x = pTarget->m_vTranslation.x - (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.x;
        vDelta.y = pTarget->m_vTranslation.y - (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.y;
        vDelta.z = pTarget->m_vTranslation.z - (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.z;
        vDelta.w = pTarget->m_vTranslation.w;
        vDelta.NormaliseXZ();
        TFLOAT dx = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.x - vUnk.x;
        TFLOAT dz = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.z - vUnk.z;
        if (!(dx * dx + dz * dz > 0.05f)) {
            static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk25(vDelta);
            Unk7F1C0C58(0x11, 0);
            return bResult;
        }
        if ((static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BD1FC(vUnk, 0, 0.1f, 0) != 0)
            return 0;
        (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(1, -1.0f);
        return bResult;
    }
    case 0x12: {
        (static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BCC7C(1);
        TVector4 vec;
        if ((static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B7F84(&vec) == 0)
            return 0;
        TVector4 vDelta;
        vDelta.x = vec.x - (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.x;
        vDelta.y = vec.y - (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.y;
        vDelta.z = vec.z - (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.z;
        vDelta.w = vec.w;
        vDelta.NormaliseXZ();
        (static_cast<AAINavigator *>(m_pUnk24))->FaceDirection(vDelta);
        static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk25(vDelta);
        return 1;
    }
    case 0x13:
        (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(2, -1.0f);
        if (Unk7F0B2C40() == 0)
            return 0;
        if ((static_cast<APlayerEntity *>(m_pUnk0C))->m_iUnk174 != 0) {
            (static_cast<APlayerEntity *>(m_pUnk0C))->Unk7F0803D4();
            TUnk80195C40::ms_pSingleton->Unk7F19526C((static_cast<APlayerEntity *>(m_pUnk0C))->m_pUnk318);
        }
        (static_cast<APlayerEntity *>(m_pUnk0C))->Unk7F0A2D5C();
        return 1;
    case 0x14:
        (static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B9C64(TNULL);
        return 1;
    case 0x15:
        (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(0x11, -1.0f);
        return 1;
    case 0x10:
        (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(0x83, -1.0f);
        return 1;
    case 6: {
        (static_cast<ANTCharEntity *>(m_pUnk0C))->m_fUnk160 = g_cvAIFollowspeedBoost.m_fValue;
        if (static_cast<APlayerBehaviour *>(m_pUnk20)->Unk7F0AFDF0() == 2)
            return 0;
        TVector4 vec = (static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B79E8(TNULL, TNULL);
        if (!(TVector4::DistanceSq((static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation, vec) > 0.0225f)) {
            Unk7F1C0C58(6, 1);
            return 1;
        }
        TBOOL bFound = 0;
        if ((static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BD1FC(vec, 0, 0.01f, 0) == 0)
            bFound = 1;
        else {
            TFLOAT fDistance = 1.0f;
            vec = (static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B79E8(TNULL, &fDistance);
            bFound = (static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BD1FC(vec, 0, 0.01f, 0) == 0;
        }
        if (bFound == 0)
            return 0;
        TVector4 vec3;
        if ((static_cast<AAINavigator *>(m_pUnk24))->GetEndGoal(vec3) == 0)
            return 0;
        if (!(TVector4::DistanceSq((static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation, vec3) > 0.0225f)) {
            Unk7F1C0C58(a_iUnk, 1);
            return bFound;
        }
        TINT iFallback = -1;
        if (m_pUnk18->m_iUnk0 != 0)
            iFallback = m_pUnk18->m_iUnk8;
        if ((static_cast<AAIBehaviour *>(m_pUnk20))->Unk7F1B9C20(iFallback, a_iUnk) == 0)
            (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(Unk7F1C1D20(), -1.0f);
        return bFound;
    }
    case 0xBC: {
        T2DynamicVector<AAILink *>::Iterator oBegin = m_pUnk40->m_oLinks.Begin();
        AAILink *pRecord = oBegin.Value();
        AAINode *pWanted = pRecord->m_pNodeA;
        if (m_pUnk40 == pWanted)
            pWanted = pRecord->m_pNodeB;
        if ((static_cast<AAINavigator *>(m_pUnk24))->BuildPathNetwork(m_pUnk40, pWanted, TNULL, 0.01f, TNULL) != 0) {
            m_pUnk40 = TNULL;
            return 0;
        }
        (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(1, -1.0f);
        return 1;
    }
    case 0xBD:
        (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084810(2, -1.0f);
        m_fUnk50 = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.x;
        m_fUnk58 = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.z;
        return 1;
    case 0x16: {
        TVector4 vec;
        if ((static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BD1FC(static_cast<APlayerBehaviour *>(m_pUnk20)->m_vUnk110, 0, 0.5f, 0) != 0)
            return 0;
        if ((static_cast<AAINavigator *>(m_pUnk24))->GetStateUnk18() == 2)
            Unk7F1C0C58(0x16, 1);
        return 1;
    }
    case 1: {
        TFLOAT fPI = lbl_801984C8;
        TFLOAT fNegPI = -fPI;
        TINT iTries = 0;
        for (;;) {
            TVector4 vec = TVector4::VEC_POSZ;
            TUINT32 uiRandom = ARandom::ms_pSingleton->m_oRandom.RandRaw();
            TFLOAT fAngle = (TFLOAT)(TINT)(uiRandom >> 1) * 4.6566129E-10f * 2.5f + fNegPI;
            vec.RotateY(fAngle);
            TFLOAT fRadius = 2.5f;
            if (Unk7F0B3E24(vec, &fRadius, 0.5f) != 0) {
                TVector4 vDir;
                vDir.Multiply(vec, fRadius);
                TVector4 vGoal;
                vGoal.x = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.x + vDir.x;
                vGoal.y = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.y + vDir.y;
                vGoal.z = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.z + vDir.z;
                vGoal.w = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.w;
                return (static_cast<AAINavigator *>(m_pUnk24))->Unk7F1BD1FC(vGoal, 0, 0.01f, 0) == 0;
            }
            if (++iTries > 7)
                return 0;
        }
    }
    case 0x17:
        static_cast<ANTWorldEntity *>(m_pUnk0C)->m_oComponents.m_pMotor->Unk26();
        (static_cast<APlayerEntity *>(m_pUnk0C))->Unk7F09D14C(0, 0);
        return 1;
    default:
        return AAISchedule::Unk7F1C0EC0(a_iUnk);
    }
}

TBOOL APlayerSchedule::Unk7F0B4024(const TVector4 &a_rFrom, ANTWorldEntity *a_pTarget,
                                   TVector4 *a_pOut)
{
    TVector4 vAxis;
    vAxis.CrossProduct(a_rFrom, TVector4::VEC_POSY);
    ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(m_pUnk0C);
    TVector4 vDelta;
    vDelta.x = pOwner->m_vTranslation.x - a_pTarget->m_vTranslation.x;
    vDelta.y = pOwner->m_vTranslation.y - a_pTarget->m_vTranslation.y;
    vDelta.z = pOwner->m_vTranslation.z - a_pTarget->m_vTranslation.z;
    vDelta.w = pOwner->m_vTranslation.w;
    TVector4 vCross;
    vCross.CrossProduct(vDelta, a_rFrom);
    if (vCross.z > 0.0f) {
        vAxis.x = -vAxis.x;
        vAxis.y = -vAxis.y;
        vAxis.z = -vAxis.z;
    }
    TVector4 vGoal;
    vGoal.x = pOwner->m_vTranslation.x + vAxis.x;
    vGoal.y = pOwner->m_vTranslation.y + vAxis.y;
    vGoal.z = pOwner->m_vTranslation.z + vAxis.z;
    vGoal.w = pOwner->m_vTranslation.w;
    TVector4 *pRadius1 = a_pTarget->Unk7F084640();
    TVector4 *pRadius2 = a_pTarget->Unk7F084640();
    TFLOAT fMax = (pRadius1->x > pRadius2->z) ? pRadius1->x : pRadius2->z;
    AAIMoveProbe *pProbe = pOwner->m_oComponents.m_pMoveProbe;
    if (!(pProbe->CheckGroundMove(pOwner->m_vTranslation, vGoal, 1) <= 4) ||
        (pProbe->CheckGroundMove(pOwner->m_vTranslation, vGoal, 1) >= 0 &&
         TVector4::DistanceSq(pOwner->m_vTranslation, vGoal) >= fMax * fMax)) {
        TVector4 vOther;
        vOther.x = pOwner->m_vTranslation.x - vAxis.x;
        vOther.y = pOwner->m_vTranslation.y - vAxis.y;
        vOther.z = pOwner->m_vTranslation.z - vAxis.z;
        vOther.w = pOwner->m_vTranslation.w;
        if (pProbe->CheckGroundMove(pOwner->m_vTranslation, vOther, 1) <= 4 &&
            (pProbe->CheckGroundMove(pOwner->m_vTranslation, vOther, 1) >= 0 &&
             TVector4::DistanceSq(pOwner->m_vTranslation, vOther) < fMax * fMax)) {
            *a_pOut = vOther;
            return 1;
        }
        return 0;
    }
    *a_pOut = vGoal;
    return 1;
}

TBOOL APlayerSchedule::Unk7F0B4350(TVector4 *a_pOut, ANTWorldEntity **a_ppTarget)
{
    TUnk7F0B475CList oItems;
    oItems.m_iCount = -1;
    for (TINT iPlayer = 0; iPlayer < 4; iPlayer++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers[iPlayer];
        if (pPlayer != TNULL && pPlayer->Unk7F080388() != 0) {
            ANTWorldEntity *p44C = TNULL;
            if (pPlayer->m_pUnk44C != TNULL)
                p44C = pPlayer->m_pUnk44C;
            oItems.AddImpl(&p44C);
            ANTWorldEntity *pEntity = pPlayer;
            oItems.AddImpl(&pEntity);
        }
    }
    for (TINT i = 0; i < oItems.Count(); i++) {
        ANTWorldEntity *pPlayer = *oItems.Get(i);
        TUnk7F074AB4 *pMotor = pPlayer->m_oComponents.m_pMotor;
        TVector4 vForward;
        pMotor->Unk17(vForward);
        TVector4 vPos;
        pPlayer->Unk7F083758(vPos);
        TVector4 *pRadius = pPlayer->Unk7F084640();
        TVector4 vScaled;
        vScaled.x = pRadius->x * 1.1f;
        vScaled.y = pRadius->y * 1.1f;
        vScaled.z = pRadius->z * 1.1f;
        vScaled.w = pRadius->w * 1.1f;
        TFLOAT fDist = 0.0f;
        for (;;) {
            fDist += 0.1f;
            TVector4 vTest;
            vTest.Multiply(vForward, fDist);
            vTest.x += vPos.x;
            vTest.y += vPos.y;
            vTest.z += vPos.z;
            vTest.w += vPos.w;
            TVector4 vTestPos;
            vTestPos.x = vTest.x; vTestPos.y = vTest.y; vTestPos.z = vTest.z; vTestPos.w = vTest.w;
            (static_cast<ANTCharEntity *>(pPlayer))->Unk7F083758(vTestPos);
            TVector4 *pTestRadius = (static_cast<ANTCharEntity *>(pPlayer))->Unk7F084640();
            if (Unk7F2913C4(&vTest, &vScaled, &vTestPos, pTestRadius, 0) != 0) {
                *a_pOut = vForward;
                a_pOut->Normalise();
                *a_ppTarget = pPlayer;
                return 1;
            }
            if (!(fDist < 1.0f))
                break;
        }
    }
    return 0;
}

TBOOL APlayerSchedule::Unk7F0B4634(AAINode *a_pUnk)
{
    if (Unk7F1C168C(0x71)) {
        TBOOL bResult = 0;
        m_pUnk40 = TNULL;
        if ((static_cast<AAINavigator *>(m_pUnk24))->BuildPathLocal(a_pUnk, TNULL, 0.01f, TNULL) == 0) {
            bResult = Unk7F1C1548(0x71);
            if (bResult != 0)
                m_pUnk40 = a_pUnk;
        }
        return bResult;
    }
    return 0;
}

void *APlayerSchedule::Unk7F1C1D6C(TINT a_iUnk)
{
    TINT iBase = g_oAPlayerScheduleDefinitions.m_iUnk0;
    TBOOL bInRange = 0;
    if (a_iUnk >= iBase)
        bInRange = a_iUnk < iBase + 6;
    if (bInRange != 0)
        return g_oAPlayerScheduleDefinitions.Get(a_iUnk);
    return AAISchedule::Unk7F1C1D6C(a_iUnk);
}

void APlayerSchedule::Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    if (a_iUnk == 0x13) {
        TFLOAT fTaskDuration = (m_pUnk18->m_pUnk4 != TNULL) ?
            (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
        if (m_pUnk18->m_fUnkC <= fTaskDuration)
            return;
        if ((static_cast<APlayerEntity *>(m_pUnk0C))->Unk7F0803D4() != 0)
            return;
        Unk7F1C0C58(a_iUnk, 0);
        return;
    }
    if (a_iUnk > 0x13) {
        if (a_iUnk == 0x16 || a_iUnk == 0xBC) {
            TINT iTask = (m_pUnk18->m_pUnk4 != TNULL) ?
                (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_iUnk0 : -1;
            Unk7F1C0C58(iTask, 0);
            return;
        }
        if (a_iUnk < 0x16) {
            TFLOAT fTaskDuration = (m_pUnk18->m_pUnk4 != TNULL) ?
                (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
            if (fTaskDuration <= 0.0f)
                return;
            if (m_pUnk18->m_fUnkC <= fTaskDuration)
                return;
            Unk7F1C0C58(a_iUnk, 0);
            return;
        }
        if (a_iUnk == 0x17) {
            TFLOAT fTaskDuration = (m_pUnk18->m_pUnk4 != TNULL) ?
                (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
            if (fTaskDuration <= 0.0f)
                return;
            if (m_pUnk18->m_fUnkC <= fTaskDuration)
                return;
            Unk7F1C0C58(a_iUnk, 0);
            return;
        }
        if (a_iUnk == 0xBD) {
            TFLOAT fTaskDuration = (m_pUnk18->m_pUnk4 != TNULL) ?
                (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
            if (fTaskDuration <= 0.0f || m_pUnk18->m_fUnkC <= fTaskDuration) {
                TVector4 vec;
                vec.x = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.x;
                vec.y = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.y;
                vec.z = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.z;
                vec.w = (static_cast<ANTWorldEntity *>(m_pUnk0C))->m_vTranslation.w;
                vec.x = m_fUnk50;
                vec.z = m_fUnk58;
                (static_cast<ANTWorldEntity *>(m_pUnk0C))->Unk7F084118(vec);
                return;
            }
            TINT iTask = (m_pUnk18->m_pUnk4 != TNULL) ?
                (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_iUnk0 : -1;
            Unk7F1C0C58(iTask, 0);
            return;
        }
        AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    }
    if (a_iUnk == 0x10)
        return;
    if (a_iUnk < 0x10) {
        if (a_iUnk == 6) {
            TBOOL bTask = 0;
            TFLOAT fTaskDuration = (m_pUnk18->m_pUnk4 != TNULL) ?
                (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
            if (!(fTaskDuration <= 0.0f) && !(m_pUnk18->m_fUnkC <= fTaskDuration))
                bTask = 1;
            TBOOL bNear = (static_cast<AAINavigator *>(m_pUnk24))->IsNearEndGoal(0.5f);
            APlayerBehaviour *pBehaviour = static_cast<APlayerBehaviour *>(m_pUnk20);
            TBOOL bCan = pBehaviour->Unk7F0B10E8(1);
            TINT iState = pBehaviour->Unk7F0AFDF0();
            if (iState != 2) {
                TINT iTask = (m_pUnk18->m_pUnk4 != TNULL) ?
                    (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_iUnk0 : -1;
                Unk7F1C0C58(iTask, 0);
                return;
            }
            if (bCan != 0 && (bTask != 0 || bNear != 0)) {
                TINT iTask = (m_pUnk18->m_pUnk4 != TNULL) ?
                    (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_iUnk0 : -1;
                if (Unk7F1C0EC0(iTask) == 0) {
                    Unk7F1C0B78(iTask);
                    return;
                }
            } else {
                TFLOAT fSpeed = ((static_cast<ANTCharEntity *>(m_pUnk0C))->m_ucUnkB8 & 0x10) ? g_cvAIFollowspeedBoost.m_fValue : 1.0f;
                (static_cast<ANTCharEntity *>(m_pUnk0C))->m_fUnk160 = fSpeed;
                Unk7F1C1A70(a_fDeltaTime);
                return;
            }
            TFLOAT fSpeed = ((static_cast<ANTCharEntity *>(m_pUnk0C))->m_ucUnkB8 & 0x10) ? g_cvAIFollowspeedBoost.m_fValue : 1.0f;
            (static_cast<ANTCharEntity *>(m_pUnk0C))->m_fUnk160 = fSpeed;
            Unk7F1C1A70(a_fDeltaTime);
            return;
        }
        if (a_iUnk == 0xF) {
            TINT iNext = (m_pUnk18->m_pUnk4 != TNULL) ? m_pUnk18->m_iUnk8 : -1;
            if (iNext != 1) {
                AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
                return;
            }
            ANTWorldEntity *pTarget = TNULL;
            TVector4 vec;
            if (Unk7F0B4350(&vec, &pTarget) != 0) {
                Unk7F1C0C58(0xF, 1);
                TVector4 vPos;
                if (Unk7F0B4024(vec, pTarget, &vPos) != 0) {
                    TVector4 vDelta;
                    vDelta.x = pTarget->m_vTranslation.x - vPos.x;
                    vDelta.y = pTarget->m_vTranslation.y - vPos.y;
                    vDelta.z = pTarget->m_vTranslation.z - vPos.z;
                    vDelta.w = pTarget->m_vTranslation.w;
                    vDelta.NormaliseXZ();
                    if ((static_cast<ANTWorldEntity *>(m_pUnk0C))->m_oComponents.m_pNavigator->Unk7F1BD1FC(vPos, 0, 0.01f, &vDelta) == 0) {
                        Unk7F1C1548(3);
                    }
                }
                return;
            }
            if ((static_cast<AAIBehaviour *>(m_pUnk20))->m_oFlags20.m_Values[0] & 0x20) {
                Unk7F1C0C58(0xF, 1);
                return;
            }
            AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
            return;
        }
        AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
        return;
    }
    if (a_iUnk == 0x11) {
        Unk7F1C1A70(a_fDeltaTime);
        return;
    }
    if (a_iUnk == 0x12) {
        TFLOAT fTaskDuration = (m_pUnk18->m_pUnk4 != TNULL) ?
            (*m_pUnk18->m_pUnk4)[m_pUnk18->m_iUnk0].m_fUnk4 : 0.0f;
        if (fTaskDuration <= 0.0f)
            return;
        if (m_pUnk18->m_fUnkC <= fTaskDuration)
            return;
        Unk7F1C0C58(a_iUnk, 0);
        return;
    }
    AAISchedule::Unk7F1C0358(a_iUnk, a_fDeltaTime);
}

TClass APlayerSchedule::ms_oClass("APlayerSchedule", &AAISchedule::ms_oClass,
                                  APlayerSchedule::CreateTObject,
                                  APlayerSchedule::CreateTObjectInPlace,
                                  APlayerSchedule::InitialiseClass,
                                  APlayerSchedule::DeinitialiseClass,
                                  0x10000, sizeof(APlayerSchedule), 16);

TUnk7F1C27E4Table<6> g_oAPlayerScheduleDefinitions;

const TINT s_aAPlayerScheduleInterruptIds[6] = {4, 5, 6, 9, 10, 11};

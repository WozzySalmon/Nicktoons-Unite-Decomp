// Unit 0x7F1A6730-0x7F1A6F54 (was game/AZombieBehaviour.cpp): AZombieBehaviour
// (include/game/AZombieBehaviour.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its "" and "[ERROR] %s
// is to long..." message (at +0x10) directly after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AZombieBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AEnemy.h"
#include "game/ANTEntityComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/AZombieBase.h"
#include "game/AZombieData.h"
#include "toshi/TVector4.h"

TDEFINE_CLASS(AZombieBehaviour, AAIBehaviour, 0x10000, 16);

AZombieBehaviour::AZombieBehaviour() {}

AZombieBase *AZombieBehaviour::GetZombie()
{
    return (AZombieBase *)m_pOwner;
}

void AZombieBehaviour::SelectSchedule()
{
    // m_pUnk0C is the zombie that owns this behaviour. Its slot 24 gives a
    // state; 3 restarts the timer. AAIBehaviour's slot 36 runs afterwards.
    if (m_fThinkDelay <= 0.0f) {
        if (((AZombieBase *)m_pOwner)->GetState() == 3)
            m_fThinkDelay = 0.2f;
        UpdateEnvironment();
        TBOOL bBusy = ((AZombieBase *)m_pOwner)->m_oSpawn.m_iType != -1 ||
                      ((AZombieBase *)m_pOwner)->m_pGhost != TNULL;
        TINT iUnk;
        if (bBusy)
            iUnk = ChoosePossessedSchedule();
        else
            iUnk = ChooseFreeSchedule();

        ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(iUnk);
    }
}

TINT AZombieBehaviour::ChoosePossessedSchedule()
{
    if ((ANTWorldEntity *)GetSelectedEnemy() == TNULL) {
        TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(10);
        return iRoll <= 3;
    }
    AZombieBase *pOwner = GetZombie();
    if (pOwner->CanSummonNow() == 0)
        return 1;
    return 0x85;
}

TINT AZombieBehaviour::ChooseFreeSchedule()
{
    if ((ANTWorldEntity *)GetSelectedEnemy() != TNULL) {
        TFLOAT fDistance = GetSelectedEnemyDistanceSq();
        TFLOAT fRange = AZombieData::ms_pSingleton->m_fRange;
        if (fDistance <= fRange * fRange)
            return 0x84;
    }
    TINT iResult;
    TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(10);
    if (iRoll <= 4)
        iResult = 1;
    else if (iRoll <= 5)
        iResult = 0x83;
    else if (iRoll <= 6)
        iResult = 0x82;
    else
        iResult = 0x81;
    return iResult;
}
TINT AZombieBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x26:
    case 0xF:
        ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
        break;
    case 0x6:
    case 0x9:
        ((ANTWorldEntity *)m_pOwner)->SetState(3, -1.0f);
        break;
    case 0x95:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x72, -1.0f);
        break;
    case 0x96:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x71, -1.0f);
        break;
    case 0x98:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x4E, -1.0f);
        break;
    case 0x97:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x73, -1.0f);
        break;
    case 0x4: {
        AZombieBase *pZombie = GetZombie();
        TBOOL bBusy = pZombie->m_oSpawn.m_iType != -1 || pZombie->m_pGhost != TNULL;
        TINT iState;
        if (bBusy) {
            iState = 0;
        } else {
            TFLOAT fDistance = GetSelectedEnemyDistanceSq();
            iState = 0;
            if (fDistance != -1.0f) {
                TFLOAT fRange = AZombieData::ms_pSingleton->m_fRange;
                iState = fDistance <= fRange * fRange;
            }
        }
        ((ANTWorldEntity *)m_pOwner)->SetState(iState, -1.0f);
        break;
    }
    }
    return 1;
}

TFLOAT AZombieBehaviour::GetSelectedEnemyDistanceSq()
{
    if ((ANTWorldEntity *)GetSelectedEnemy() != TNULL)
        return TVector4::DistanceSq(((ANTWorldEntity *)m_pOwner)->m_vTranslation,
                                    ((ANTWorldEntity *)GetSelectedEnemy())->m_vTranslation);
    return -1.0f;
}

// Stand-in for an inline member whose code the linker removed: its 0.0f
// constant is the last float in the original's .rodata.
TFLOAT AZombieBehaviour::UnkStripped()
{
    return 0.0f;
}

AAIEnemyNode *AZombieBehaviour::ChooseEnemy()
{
    return (AAIEnemyNode *)FindBestEnemy();
}

TINT AZombieBehaviour::IsTargetValid(ANTCharEntity *a_pEntity)
{
    AZombieBase *pOwner = GetZombie();
    TBOOL bBusy = pOwner->m_oSpawn.m_iType != -1 || pOwner->m_pGhost != TNULL;
    if (bBusy) {
        if (a_pEntity->IsA(&APlayerEntity::ms_oClass))
            return 1;
        if (a_pEntity->IsA(&AEnemy::ms_oClass))
            return static_cast<AEnemy *>(a_pEntity)->m_iPossessed;
    } else {
        if (a_pEntity->IsA(&AEnemy::ms_oClass))
            return static_cast<AEnemy *>(a_pEntity)->m_iPossessed ^ 1;
    }
    return 0;
}

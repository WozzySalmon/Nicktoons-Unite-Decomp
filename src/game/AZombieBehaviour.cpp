// Unit 0x7F1A6730-0x7F1A6F54 (was game/Unk7F1A6730.cpp): AZombieBehaviour
// (include/game/AZombieBehaviour.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its "[ERROR] %s is to
// long..." message directly after "bad_alloc".
#include "toshi/TSkeleton.h"
#include "game/AZombieBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AEnemy.h"
#include "game/ANTEntityComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/AZombieBase.h"
#include "game/TUnk80195B88.h"
#include "toshi/TVector4.h"

TDEFINE_CLASS(AZombieBehaviour, AAIBehaviour, 0x10000, 16);

AZombieBehaviour::AZombieBehaviour() {}

AZombieBase *AZombieBehaviour::Unk7F1A67DC()
{
    return (AZombieBase *)m_pUnk0C;
}

void AZombieBehaviour::Unk7F1B7760()
{
    // m_pUnk0C is the zombie that owns this behaviour. Its slot 24 gives a
    // state; 3 restarts the timer. AAIBehaviour's slot 36 runs afterwards.
    if (!(m_fUnk18 > 0.0f)) {
        if (((AZombieBase *)m_pUnk0C)->Unk7F084624() == 3)
            m_fUnk18 = 0.2f;
        Unk7F1B8028();
        TBOOL bBusy = ((AZombieBase *)m_pUnk0C)->m_oSpawn.m_iType != -1 ||
                      ((AZombieBase *)m_pUnk0C)->m_pGhost != TNULL;
        TINT iUnk;
        if (bBusy)
            iUnk = Unk7F1A696C();
        else
            iUnk = Unk7F1A69F4();

        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(iUnk);
    }
}

TINT AZombieBehaviour::Unk7F1A696C()
{
    if ((ANTWorldEntity *)Unk7F1B9338() == TNULL) {
        TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(10);
        return iRoll <= 3;
    }
    AZombieBase *pOwner = Unk7F1A67DC();
    if (pOwner->Unk7F1A5858() == 0)
        return 1;
    return 0x85;
}

TINT AZombieBehaviour::Unk7F1A69F4()
{
    TBOOL bRoll = (ANTWorldEntity *)Unk7F1B9338() == TNULL;
    TINT iResult;
    if (!bRoll) {
        TFLOAT fDistance = Unk7F1A6C54();
        TFLOAT fRange = TUnk80195B88::ms_pSingleton->m_fUnk14;
        iResult = 0x84;
        bRoll = !(fDistance <= fRange * fRange);
    }
    if (bRoll) {
        TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(10);
        if (iRoll <= 4)
            iResult = 1;
        else if (iRoll <= 5)
            iResult = 0x83;
        else if (iRoll <= 6)
            iResult = 0x82;
        else
            iResult = 0x81;
    }
    return iResult;
}
TINT AZombieBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x26:
    case 0xF:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(2, -1.0f);
        break;
    case 0x6:
    case 0x9:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(3, -1.0f);
        break;
    case 0x95:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x72, -1.0f);
        break;
    case 0x96:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x71, -1.0f);
        break;
    case 0x98:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x4E, -1.0f);
        break;
    case 0x97:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x73, -1.0f);
        break;
    case 0x4: {
        AZombieBase *pZombie = Unk7F1A67DC();
        TBOOL bBusy = pZombie->m_oSpawn.m_iType != -1 || pZombie->m_pGhost != TNULL;
        TINT iState;
        if (bBusy) {
            iState = 0;
        } else {
            TFLOAT fDistance = Unk7F1A6C54();
            iState = 0;
            if (fDistance != -1.0f) {
                TFLOAT fRange = TUnk80195B88::ms_pSingleton->m_fUnk14;
                iState = fDistance <= fRange * fRange;
            }
        }
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(iState, -1.0f);
        break;
    }
    }
    return 1;
}

TFLOAT AZombieBehaviour::Unk7F1A6C54()
{
    if ((ANTWorldEntity *)Unk7F1B9338() != TNULL)
        return TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
                                    ((ANTWorldEntity *)Unk7F1B9338())->m_vTranslation);
    return -1.0f;
}

// Stand-in for an inline member whose code the linker removed: its 0.0f
// constant is the last float in the original's .rodata.
TFLOAT AZombieBehaviour::UnkStripped()
{
    return 0.0f;
}

TUnk7F0AEBDCNode *AZombieBehaviour::Unk7F1B9C6C()
{
    return (TUnk7F0AEBDCNode *)Unk7F1B9280();
}

TINT AZombieBehaviour::Unk7F1B833C(ANTCharEntity *a_pEntity)
{
    AZombieBase *pOwner = Unk7F1A67DC();
    TBOOL bBusy = pOwner->m_oSpawn.m_iType != -1 || pOwner->m_pGhost != TNULL;
    if (bBusy) {
        if (a_pEntity->IsA(&APlayerEntity::ms_oClass))
            return 1;
        if (a_pEntity->IsA(&AEnemy::ms_oClass))
            return static_cast<AEnemy *>(a_pEntity)->m_iUnk2B4;
    } else {
        if (a_pEntity->IsA(&AEnemy::ms_oClass))
            return static_cast<AEnemy *>(a_pEntity)->m_iUnk2B4 ^ 1;
    }
    return 0;
}

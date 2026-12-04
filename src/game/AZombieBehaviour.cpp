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

        // The owner's component list contains schedules; the first schedule
        // gets the value computed above.
        ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
        T2GenericSList::Node *pNode = pEntity->m_oComponentList.m_oRoot.Next();
        T2GenericSList::Node *pEnd = &pEntity->m_oComponentList.m_oRoot;
        AAISchedule *pFound = TNULL;
        TClass *pClass = &AAISchedule::ms_oClass;
        while (pNode != pEnd) {
            pFound = static_cast<AAISchedule *>(pNode);
            if (pFound->GetClass()->IsA(pClass))
                break;
            pNode = pNode->Next();
        }
        pFound->Unk7F1C1548(iUnk);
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
    ANTWorldEntity *pOwner;
    TINT iState;
    TFLOAT fTime;
    switch (a_iArg2) {
    case 0x26:
    case 0xF:
        pOwner = (ANTWorldEntity *)m_pUnk0C;
        iState = 2;
        fTime = -1.0f;
        break;
    case 0x6:
    case 0x9:
        pOwner = (ANTWorldEntity *)m_pUnk0C;
        iState = 3;
        fTime = -1.0f;
        break;
    case 0x95:
        pOwner = (ANTWorldEntity *)m_pUnk0C;
        iState = 0x72;
        fTime = -1.0f;
        break;
    case 0x96:
        pOwner = (ANTWorldEntity *)m_pUnk0C;
        iState = 0x71;
        fTime = -1.0f;
        break;
    case 0x98:
        pOwner = (ANTWorldEntity *)m_pUnk0C;
        iState = 0x4E;
        fTime = -1.0f;
        break;
    case 0x97:
        pOwner = (ANTWorldEntity *)m_pUnk0C;
        iState = 0x73;
        fTime = -1.0f;
        break;
    case 0x4: {
        AZombieBase *pZombie = Unk7F1A67DC();
        TBOOL bBusy = pZombie->m_oSpawn.m_iType != -1 || pZombie->m_pGhost != TNULL;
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
        pOwner = (ANTWorldEntity *)m_pUnk0C;
        fTime = -1.0f;
        break;
    }
    default:
        return 1;
    }
    pOwner->Unk7F084810(iState, fTime);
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
    TObject *pObject = static_cast<TObject *>(a_pEntity);
    TClass *pClass;
    if (bBusy) {
        pClass = &APlayerEntity::ms_oClass;
        if (pObject->GetClass()->IsA(pClass))
            return 1;
        pClass = &AEnemy::ms_oClass;
        if (pObject->GetClass()->IsA(pClass))
            return a_pEntity->m_iUnk2B4;
    } else {
        pClass = &AEnemy::ms_oClass;
        if (pObject->GetClass()->IsA(pClass))
            return a_pEntity->m_iUnk2B4 ^ 1;
    }
    return 0;
}

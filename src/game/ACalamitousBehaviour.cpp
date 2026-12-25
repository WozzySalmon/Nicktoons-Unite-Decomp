// Unit 0x7F11A790-0x7F11B138 (to become game/ACalamitousBehaviour.cpp):
// ACalamitousBehaviour (include/game/ACalamitousBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and slot 14's floats; nothing in the unit uses it.
#include "toshi/TRenderName.h"
#include "game/ACalamitousBehaviour.h"
#include "game/ARandom.h"
#include "game/ACalamitousSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/ACalamitous.h"
#include "game/ACalamitous.h"
#include "game/ANickToonsWorldState.h"
#include "game/APropShieldGenerator.h"
#include "toshi/TStringManager.h"

TClass *ACalamitousBehaviour::GetClass() const { return &ms_oClass; }
TObject *ACalamitousBehaviour::CreateTObject() { return new ACalamitousBehaviour(); }
TObject *ACalamitousBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitousBehaviour(); }

void ACalamitousBehaviour::InitialiseClass() {}
void ACalamitousBehaviour::DeinitialiseClass() {}

ACalamitousBehaviour::ACalamitousBehaviour()
    : m_iAttacksTried(0)
{
    m_iDefeated = 0;
}

ACalamitousBehaviour::~ACalamitousBehaviour() {}

void ACalamitousBehaviour::SelectSchedule()
{
    ((ANTWorldEntity *)m_pOwner)->SetState(0xAA, -1.0f);
    ACalamitous *pEntity = (ACalamitous *)((TUINT8 *)m_pOwner - 0x10);
    if (pEntity->m_fHealthFraction == 0.0f) {
        TINT iMask = 1 << pEntity->m_iCharacter;
        TBOOL bUsed = TTRUE;
        if (!(m_oUsedAttacks.m_Values[0] & iMask))
            bUsed = TFALSE;
        if (bUsed == TFALSE) {
            ((ANTWorldEntity *)m_pOwner)->FindComponent<ACalamitousSchedule>()->StartSchedule(0xA5);
            return;
        }
    }
    if (m_fThinkDelay > 0.0f)
        return;

    UpdateEnvironment();
    TINT iUsed = CountUnusedCharacters();
    TINT iSchedule = 1;
    switch (iUsed) {
    case 1:
        iSchedule = 0xA3;
        if (ARandom::GetSingleton()->m_oRandom.GetInt(100) <= 0x31)
            iSchedule = 0xA2;
        break;
    case 2:
        iSchedule = 0xA1;
        break;
    case 3:
        iSchedule = 0xA0;
        break;
    case 4:
        iSchedule = 0x9F;
        break;
    }
    m_iAttacksTried++;
    iUsed = CountUnusedCharacters();
    if (iUsed <= 1)
        iUsed++;
    if (m_iAttacksTried >= iUsed) {
        iSchedule = 0xA6;
        m_iAttacksTried = 0;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<ACalamitousSchedule>()->StartSchedule(iSchedule);
}

// NonMatching (1 instruction): the original reads and writes the used-attack
// word with `lwzx`/`stwx` and registers known to be 0 as the index (the
// m_iUnk128 value and the IsBitSet result); ProDG folds the index here.
void ACalamitousBehaviour::HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition)
{
    ACalamitous *pEntity = (ACalamitous *)((TUINT8 *)m_pOwner - 0x10);
    ANTCharEntity *pChar = (ANTCharEntity *)m_pOwner;
    if (m_iDefeated != 0)
        return;
    if (pChar->m_iHealth + pChar->m_iPendingLife > 0)
        return;

    if (m_oUsedAttacks.IsBitSet(pEntity->m_iCharacter))
        return;
    m_oUsedAttacks.SetBit(pEntity->m_iCharacter, TTRUE);
    TINT iIndex = -1;
    switch (pEntity->m_iCharacter) {
    case 0:
        iIndex = 3;
        break;
    case 1:
        iIndex = 2;
        break;
    case 2:
        iIndex = 1;
        break;
    }
    if (iIndex != -1) {
        TString8 oName((T2Allocator *)TNULL);
        oName.Format("barrier%.2d", iIndex);
        ANTWorldEntity *pBarrier = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        if (pBarrier != TNULL)
            pBarrier->OnTriggered((ANTWorldEntity *)m_pOwner, TNULL);
    }

    iIndex = -1;
    switch (pEntity->m_iCharacter) {
    case 0:
        iIndex = 3;
        break;
    case 1:
        iIndex = 1;
        break;
    case 2:
        iIndex = 2;
        break;
    case 3:
        iIndex = 4;
        break;
    }
    if (iIndex != -1) {
        TString8 oName((T2Allocator *)TNULL);
        oName.Format("generator_%.2d", iIndex);
        ANTWorldEntity *pGenerator = ANTWorldEntity::FindEntity(
            TPString8::Create(TStringPools::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        ((APropShieldGenerator *)pGenerator)->Overload();
    }

    if (CountUnusedCharacters() == 0) {
        ANickToonsWorldState::ms_pSingleton->m_fEndDelay = 1.0f;
        m_iDefeated = 1;
    }
    pEntity->PlayTurretDestroyed();
    pEntity->FindComponent<ACalamitousSchedule>()->StartSchedule(0xA6);
    m_iAttacksTried = 0;
}

TFLOAT ACalamitousBehaviour::UnkStripped() { return -1.0f; }

TINT ACalamitousBehaviour::PickNextCharacter()
{
    ACalamitous *pEntity = (ACalamitous *)((TUINT8 *)m_pOwner - 0x10);
    TINT iTries = 0;
    TINT iCandidate = pEntity->m_iCharacter;

    // Pick a random attack other than the current one that hasn't been used
    // yet (up to 10 tries for used ones).
    while (iCandidate == pEntity->m_iCharacter || (m_oUsedAttacks.IsBitSet(iCandidate) && iTries <= 9)) {
        iTries++;
        iCandidate = ARandom::GetSingleton()->m_oRandom.GetInt(4);
    }
    // Otherwise take the first unused one.
    if (iCandidate == pEntity->m_iCharacter || m_oUsedAttacks.IsBitSet(iCandidate)) {
        for (TINT i = 0; i < 4; i++) {
            iCandidate = i;
            if (i == pEntity->m_iCharacter)
                continue;
            if (!m_oUsedAttacks.IsBitSet(i))
                break;
        }
    }
    // All used: keep the current one.
    if (m_oUsedAttacks.IsBitSet(iCandidate))
        iCandidate = pEntity->m_iCharacter;
    return iCandidate;
}

TINT ACalamitousBehaviour::CountUnusedCharacters()
{
    TINT iUnused;
    TINT i;
    for (i = 0, iUnused = 0; i < 4; i++) {
        TINT iMask = 1 << i;
        TBOOL bUsed = TTRUE;
        if (!(m_oUsedAttacks.m_Values[0] & iMask))
            bUsed = TFALSE;
        if (bUsed == TFALSE)
            iUnused++;
    }
    return iUnused;
}

TClass ACalamitousBehaviour::ms_oClass("ACalamitousBehaviour", &AEnemyBehaviour::ms_oClass,
                                       ACalamitousBehaviour::CreateTObject,
                                       ACalamitousBehaviour::CreateTObjectInPlace,
                                       ACalamitousBehaviour::InitialiseClass,
                                       ACalamitousBehaviour::DeinitialiseClass, 0x10000,
                                       sizeof(ACalamitousBehaviour), 16);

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
#include "game/TUnk7F11BAB0.h"
#include "game/ACalamitous.h"
#include "game/TUnk80195958.h"
#include "game/APropShieldGenerator.h"
#include "toshi/TStringManager.h"

TClass *ACalamitousBehaviour::GetClass() const { return &ms_oClass; }
TObject *ACalamitousBehaviour::CreateTObject() { return new ACalamitousBehaviour(); }
TObject *ACalamitousBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitousBehaviour(); }

ACalamitousBehaviour::ACalamitousBehaviour()
    : m_iUnk120(0)
{
    m_iUnk128 = 0;
}

ACalamitousBehaviour::~ACalamitousBehaviour() {}

void ACalamitousBehaviour::InitialiseClass() {}
void ACalamitousBehaviour::DeinitialiseClass() {}

void ACalamitousBehaviour::Unk7F1B7760()
{
    ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0xAA, -1.0f);
    TUnk7F11BAB0 *pEntity = (TUnk7F11BAB0 *)((TUINT8 *)m_pUnk0C - 0x10);
    if (pEntity->m_fUnk858 == 0.0f) {
        TINT iMask = 1 << pEntity->m_iUnk41C;
        TBOOL bUsed = TTRUE;
        if (!(m_oUnk124.m_Values[0] & iMask))
            bUsed = TFALSE;
        if (bUsed == TFALSE) {
            ((ANTWorldEntity *)m_pUnk0C)->FindComponent<ACalamitousSchedule>()->Unk7F1C1548(0xA5);
            return;
        }
    }
    if (m_fUnk18 > 0.0f)
        return;

    Unk7F1B8028();
    TINT iUsed = Unk7F11B004();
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
    m_iUnk120++;
    iUsed = Unk7F11B004();
    if (iUsed <= 1)
        iUsed++;
    if (m_iUnk120 >= iUsed) {
        iSchedule = 0xA6;
        m_iUnk120 = 0;
    }
    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<ACalamitousSchedule>()->Unk7F1C1548(iSchedule);
}

// NonMatching (1 instruction): the original reads and writes the used-attack
// word with `lwzx`/`stwx` and registers known to be 0 as the index (the
// m_iUnk128 value and the IsBitSet result); ProDG folds the index here.
void ACalamitousBehaviour::Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    ACalamitous *pEntity = (ACalamitous *)((TUINT8 *)m_pUnk0C - 0x10);
    ANTCharEntity *pChar = (ANTCharEntity *)m_pUnk0C;
    if (m_iUnk128 != 0)
        return;
    if (pChar->m_iUnk180 + pChar->m_iUnk294 > 0)
        return;

    if (m_oUnk124.IsBitSet(pEntity->m_iUnk41C))
        return;
    m_oUnk124.SetBit(pEntity->m_iUnk41C, TTRUE);
    TINT iIndex = -1;
    switch (pEntity->m_iUnk41C) {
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
        ANTWorldEntity *pBarrier = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        if (pBarrier != TNULL)
            pBarrier->Unk7F08467C((ANTWorldEntity *)m_pUnk0C, TNULL);
    }

    iIndex = -1;
    switch (pEntity->m_iUnk41C) {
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
        ANTWorldEntity *pGenerator = ANTWorldEntity::Unk7F0835F0(
            TPString8::Create(TUnk80196050::GetTPString8Pool(), oName, (TBOOL *)TNULL));
        ((APropShieldGenerator *)pGenerator)->Unk7F137470();
    }

    if (Unk7F11B004() == 0) {
        TUnk80195958::ms_pSingleton->m_fUnk9C = 1.0f;
        m_iUnk128 = 1;
    }
    pEntity->Unk7F117F2C();
    pEntity->FindComponent<ACalamitousSchedule>()->Unk7F1C1548(0xA6);
    m_iUnk120 = 0;
}

TFLOAT ACalamitousBehaviour::UnkStripped() { return -1.0f; }

// NonMatching: same control flow as the original, but the original reloads
// the used-attack word at each test (in the scan loop through `lwzx` with a
// zero index kept in a register) where ProDG keeps it in a register here.
TINT ACalamitousBehaviour::Unk7F11AECC()
{
    ACalamitous *pEntity = (ACalamitous *)((TUINT8 *)m_pUnk0C - 0x10);
    TINT iTries = 0;
    TINT iCandidate = pEntity->m_iUnk41C;

    // Pick a random attack other than the current one that hasn't been used
    // yet (up to 10 tries for used ones).
    while (iCandidate == pEntity->m_iUnk41C || (m_oUnk124.IsBitSet(iCandidate) && iTries <= 9)) {
        iTries++;
        iCandidate = ARandom::GetSingleton()->m_oRandom.GetInt(4);
    }
    // Otherwise take the first unused one.
    if (iCandidate == pEntity->m_iUnk41C || m_oUnk124.IsBitSet(iCandidate)) {
        for (TINT i = 0; i < 4; i++) {
            iCandidate = i;
            if (i == pEntity->m_iUnk41C)
                continue;
            if (!m_oUnk124.IsBitSet(i))
                break;
        }
    }
    // All used: keep the current one.
    if (m_oUnk124.IsBitSet(iCandidate))
        iCandidate = pEntity->m_iUnk41C;
    return iCandidate;
}

TINT ACalamitousBehaviour::Unk7F11B004()
{
    TINT iUnused;
    TINT i;
    for (i = 0, iUnused = 0; i < 4; i++) {
        TINT iMask = 1 << i;
        TBOOL bUsed = TTRUE;
        if (!(m_oUnk124.m_Values[0] & iMask))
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

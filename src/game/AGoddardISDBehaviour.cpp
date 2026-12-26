// Unit 0x7F0EAAFC-0x7F0EB25C: AGoddardISDBehaviour.
// Goddard's enemy behaviour, an AEnemyBehaviour with seven overrides.

#include <new>
// The original's .rodata has these headers' strings after "bad_alloc".
#include "toshi/TRenderName.h"
// The original has these two inline functions' strings between "[ERROR]"
// and the constructor/functions' floats.
#include "toshi/TTextureFactory.h"
#include "game/AGoddardISDBehaviour.h"
#include "game/AGoddardISDSchedule.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/AAIEnemyNode.h"
#include "game/AGhostData.h"

// Written out instead of TDEFINE_CLASS: the original has the empty
// initialise/deinitialise functions before the constructor and the
// (out of line, empty) destructor.
TClass *AGoddardISDBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGoddardISDBehaviour::CreateTObject() { return new AGoddardISDBehaviour(); }
TObject *AGoddardISDBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGoddardISDBehaviour(); }

void AGoddardISDBehaviour::InitialiseClass() {}
void AGoddardISDBehaviour::DeinitialiseClass() {}

AGoddardISDBehaviour::AGoddardISDBehaviour() {}
AGoddardISDBehaviour::~AGoddardISDBehaviour() {}

void AGoddardISDBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;
    {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        if (pOwner->m_oComponents.m_pMotor->IsOnGround() == 0) {
            m_fThinkDelay = 0.2f;
            return;
        }
    }
    {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        if (pOwner->GetState() == 0x83)
            return;
    }

    UpdateEnvironment();
    TINT iSchedule = 1;
    if (GetSelectedEnemy() != 0) {
        TBOOL bInRange = 0;
        if (m_pSelectedEnemy != TNULL)
            bInRange = m_pSelectedEnemy->m_fTimeSinceSeen == 0.0f;
        if (bInRange) {
            switch (ChooseWeapon(GetSelectedEnemyDistanceSq())) {
            case 0x19:
                iSchedule = 0x4D;
                break;
            case 0x17:
                iSchedule = 0x4B;
                break;
            case 0x18:
                iSchedule = 0x4C;
                break;
            }
        }
    }
    ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
    pOwner->FindComponent<AGoddardISDSchedule>()->StartSchedule(iSchedule);
}

TBOOL AGoddardISDBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x71: {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        pOwner->SetState(0x49, -1.0f);
        break;
    }
    case 0x72: {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        pOwner->SetState(0x4a, -1.0f);
        break;
    }
    case 0x73: {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        pOwner->SetState(0x4b, -1.0f);
        break;
    }
    case 0x74: {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        pOwner->SetState(0x4c, -1.0f);
        break;
    }
    case 0x75: {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        pOwner->SetState(0x4d, -1.0f);
        break;
    }
    case 0x10: {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        pOwner->SetState(0x83, -1.0f);
        break;
    }
    default:
        return AEnemyBehaviour::HandleTaskStart(a_iArg1, a_iArg2);
    }
    return 1;
}

TFLOAT AGoddardISDBehaviour::UnkStripped() { return -1.0f; }

void AGoddardISDBehaviour::OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed)
{
    AEnemyBehaviour::OnScheduleFinished(a_iSchedule, a_bFailed);
}

TBOOL AGoddardISDBehaviour::NeedsNewEnemy()
{
    AGoddardISDRanges *pFloats;
    if (m_oEnemies.IsEmpty())
        return 0;
    if (GetSelectedEnemy() != 0) {
        AAIEnemyNode *pNode = (AAIEnemyNode *)FindBestEnemy();
        pFloats = g_pGoddardISDData->m_pRanges;
        if (pNode != TNULL) {
            ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
            TFLOAT fDist = TVector4::DistanceSq(pOwner->m_vTranslation, pNode->m_pEnemy->m_vTranslation);
            if (fDist <= pFloats->m_oWeapon25.m_fMaxDistance * pFloats->m_oWeapon25.m_fMaxDistance)
                return 1;
        }
        TFLOAT fOld = GetSelectedEnemyDistanceSq();
        if (fOld >= pFloats->m_oWeapon24.m_fPreferredMax * pFloats->m_oWeapon24.m_fPreferredMax)
            return 1;
    }
    return AEnemyBehaviour::NeedsNewEnemy();
}

TINT AGoddardISDBehaviour::ChooseWeapon(TFLOAT a_fDistSq)
{
    AGoddardISDRanges *pFloats = g_pGoddardISDData->m_pRanges;
    TINT iState;
    if (a_fDistSq <= pFloats->m_oWeapon25.m_fMaxDistance * pFloats->m_oWeapon25.m_fMaxDistance) {
        iState = 0x19;
    } else if (a_fDistSq <= pFloats->m_oWeapon23.m_fPreferredMax * pFloats->m_oWeapon23.m_fPreferredMax) {
        if (a_fDistSq <= pFloats->m_oWeapon24.m_fPreferredMin * pFloats->m_oWeapon24.m_fPreferredMin) {
            iState = 0x17;
        } else if (ARandom::GetSingleton()->m_oRandom.GetInt(10) <= 5) {
            iState = 0x18;
        } else {
            iState = 0x17;
        }
    } else {
        iState = 0x18;
    }
    ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
    pOwner->SetWeapon(iState);
    return iState;
}

TBOOL AGoddardISDBehaviour::GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon)
{
    if (a_iWeapon == -1) {
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
        a_iWeapon = pOwner->m_iWeapon;
    }
    AGoddardISDRanges *pFloats = g_pGoddardISDData->m_pRanges;
    switch (a_iWeapon) {
    case 0x19:
        *a_pf1 = pFloats->m_oWeapon25.m_fPreferredMin;
        *a_pf2 = pFloats->m_oWeapon25.m_fPreferredMax;
        *a_pf3 = pFloats->m_oWeapon25.m_fPreferredTolerance;
        return 1;
    case 0x17:
        *a_pf1 = pFloats->m_oWeapon23.m_fPreferredMin;
        *a_pf2 = pFloats->m_oWeapon23.m_fPreferredMax;
        *a_pf3 = pFloats->m_oWeapon23.m_fPreferredTolerance;
        return 1;
    case 0x18:
        *a_pf1 = pFloats->m_oWeapon24.m_fPreferredMin;
        *a_pf2 = pFloats->m_oWeapon24.m_fPreferredMax;
        *a_pf3 = pFloats->m_oWeapon24.m_fPreferredTolerance;
        return 1;
    default:
        return AEnemyBehaviour::GetPreferredRange(a_pf1, a_pf2, a_pf3, -1);
    }
}

TFLOAT AGoddardISDBehaviour::UnkStripped2() { return 0.0f; }

TClass AGoddardISDBehaviour::ms_oClass("AGoddardISDBehaviour", &AEnemyBehaviour::ms_oClass,
                                       AGoddardISDBehaviour::CreateTObject,
                                       AGoddardISDBehaviour::CreateTObjectInPlace,
                                       AGoddardISDBehaviour::InitialiseClass,
                                       AGoddardISDBehaviour::DeinitialiseClass, 0x10000,
                                       sizeof(AGoddardISDBehaviour), 16);

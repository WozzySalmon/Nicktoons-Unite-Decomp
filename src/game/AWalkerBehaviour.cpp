// Unit 0x7F0F5D60-0x7F0F69C8: AWalkerBehaviour.

#include <new>
// The two strings in this header and TTextureFactory.h's two HAL names are
// in this unit's .rodata after "bad_alloc"; no code here uses them.
#include "toshi/TTextureFactory.h"
#include "game/AWalkerBehaviour.h"
#include "game/AAINavigator.h"
#include "game/AGhostGuard.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/AWalkerSchedule.h"
#include "game/AEntityHash.h"
#include "game/ABossData.h"
#include "game/AExcludeEntityCallback.h"
#include "game/AWalker.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AActorComponent.h"

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// Written out instead of TDEFINE_CLASS: the original puts the constructor
// and the other members between the create functions and the initialisers.
TClass *AWalkerBehaviour::GetClass() const { return &ms_oClass; }
TObject *AWalkerBehaviour::CreateTObject() { return new AWalkerBehaviour(); }
TObject *AWalkerBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWalkerBehaviour(); }
void AWalkerBehaviour::InitialiseClass() {}
void AWalkerBehaviour::DeinitialiseClass() {}

AWalkerBehaviour::AWalkerBehaviour()
{
    m_fCountdown = -1.0f;
}

AWalkerBehaviour::~AWalkerBehaviour() {}

TClass AWalkerBehaviour::ms_oClass("AWalkerBehaviour", &AEnemyBehaviour::ms_oClass,
                                   AWalkerBehaviour::CreateTObject,
                                   AWalkerBehaviour::CreateTObjectInPlace,
                                   AWalkerBehaviour::InitialiseClass,
                                   AWalkerBehaviour::DeinitialiseClass, 0x10000,
                                   sizeof(AWalkerBehaviour), 16);

void AWalkerBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;

    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == 0) {
        m_fThinkDelay = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83 ||
        ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pActorComponent->m_iEnabled == 1)
        return;

    TINT iTask = 1;
    UpdateEnvironment();
    SetSelectedEnemy(ChooseEnemy());

    switch (((AWalker *)((TUINT8 *)m_pOwner - 0x10))->m_iPhase) {
    case 1:
        if (m_oFlags20.IsSet(0) && GetSelectedEnemy() != TNULL) {
            TVector4 oTarget;
            GetEnemyPosition(&oTarget);
            TFLOAT fDX = oTarget.x - ((ANTWorldEntity *)m_pOwner)->m_vTranslation.x;
            TFLOAT fDZ = oTarget.z - ((ANTWorldEntity *)m_pOwner)->m_vTranslation.z;
            TFLOAT fDistSq = fDX * fDX + fDZ * fDZ;
            TFLOAT fRadius = ABossData::ms_pSingleton->m_pAttackRanges->m_fWalkerGrabRange;
            if (fDistSq > fRadius * fRadius) {
                iTask = 0xD;
            } else {
                TFLOAT fFar = ABossData::ms_pSingleton->m_pAttackRanges->m_fWalkerNear;
                if (fDistSq < fFar * fFar || ((AWalker *)((TUINT8 *)m_pOwner - 0x10))->m_oChains.IsActive() || !IsFacingEnemy()) {
                    iTask = 0x56;
                } else {
                    iTask = 0x58;
                    if (((AWalker *)((TUINT8 *)m_pOwner - 0x10))->m_iHitCount >= ABossData::ms_pSingleton->m_pTuning->m_iWalkerMaxHits)
                        iTask = 0x56;
                }
            }
        } else {
            iTask = 0;
        }
        break;
    case 3:
        if (CountGhostGuards() <= 2 && m_iLastRoll == 0) {
            TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(2);
            if (iRoll == 1) {
                iTask = 0x55;
                m_iLastRoll = iRoll;
                break;
            }
        }
        iTask = 1;
        break;
    case 2:
        iTask = 0x59;
        m_iLastRoll = 0;
        break;
    case 4:
        iTask = 0x59;
        m_iLastRoll = 0;
        break;
    case 5:
        iTask = 0x57;
        break;
    case 6:
        break;
    default:
        iTask = 1;
        break;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<AWalkerSchedule>()->StartSchedule(iTask);
}

void AWalkerBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fCountdown > 0.0f)
        m_fCountdown -= a_fDeltaTime;
    AEnemyBehaviour::Tick(a_fDeltaTime);
}

TBOOL AWalkerBehaviour::IsFacingEnemy()
{
    if (m_fCountdown > 0.0f)
        return TFALSE;

    AWalkerBehaviour *pThis = this;
    TVector4 oDirection;
    pThis->GetEnemyPosition(&oDirection);
    TVector4 *pDir = &oDirection;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)pThis->m_pOwner;
    TFLOAT fX = pDir->x;
    TFLOAT fY = pDir->y;
    TFLOAT fZ = pDir->z;
    TVector4 *pTrans = &pOwner->m_vTranslation;
    pDir->x = fX - pTrans->x;
    pDir->y = fY - pTrans->y;
    pDir->z = fZ - pTrans->z;
    pDir->NormaliseXZ();

    TVector4 oFacingCopy;
    TVector4 *pCopy = &oFacingCopy;
    TVector4 oFacing = ((ANTWorldEntity *)pThis->m_pOwner)->GetFacing();
    *pCopy = oFacing;
    pCopy->NormaliseXZ();
    TFLOAT fAngle = pCopy->GetAngleBetweenVector(*pDir);
    return fAngle < DegToRad(90.0f);
}

TVector4 AWalkerBehaviour::GetWanderPosition(TFLOAT a_fDeltaTime)
{
    TVector4 oStep;
    oStep = ((ANTWorldEntity *)m_pOwner)->GetFacing();
    oStep.NormaliseXZ();
    oStep.Multiply(a_fDeltaTime * ARandom::GetSingleton()->m_oRandom.GetFloat());
    oStep.RotateY(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-g_fHalfPi * 0.5f,
                                                                    g_fHalfPi * 0.5f));
    return ((ANTWorldEntity *)m_pOwner)->m_vTranslation + oStep;
}

void AWalkerBehaviour::MoveAwayFromEnemy(TFLOAT a_fMin, TFLOAT a_fMax)
{
    TVector4 oTarget;
    if (!GetEnemyPosition(&oTarget))
        return;

    TVector4 oDirection;
    oDirection = oTarget - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
    oDirection.NormaliseXZ();
    oDirection.y = 0.0f;
    oDirection.Multiply(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(a_fMin, a_fMax));
    oDirection.RotateY(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-g_fHalfPi * 0.5f,
                                                                         g_fHalfPi * 0.5f));
    // Walk to a point away from the target.
    ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pNavigator->BuildPath(
        ((ANTWorldEntity *)m_pOwner)->m_vTranslation - oDirection, 0, 0.01f, 0);
}

TINT AWalkerBehaviour::CountGhostGuards()
{
    TINT iCount = 0;
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
    AExcludeEntityCallback oCallback(pOwner);
    TUINT32 uiCount;
    AEntityHash *pHash = AEntityHash::ms_pSingleton;
    const TVector4 *pPos = &pOwner->m_vTranslation;
    TFLOAT fRange = GetSightRange() + 4.0f;
    AEntityHashResult *apFound = pHash->FindInRadius(pPos, fRange, &uiCount, &oCallback, 0, 0x1F4, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&AGhostGuard::ms_oClass))
            iCount++;
    }
    return iCount;
}

TBOOL AWalkerBehaviour::GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    *a_pf1 = ABossData::ms_pSingleton->m_pAttackRanges->m_fWalkerNear;
    *a_pf2 = ABossData::ms_pSingleton->m_pAttackRanges->m_fWalkerFar;
    return TTRUE;
}

// Stand-in for a function the original linker removed: its -1.0f follows
// the last function's constants, before the vtable.
static TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }

inline TFLOAT AWalkerBehaviour::GetSightRange()
{
    return ABossData::ms_pSingleton->m_pSightRanges->m_fWalker;
}

// Unit 0x7F0E76A0-0x7F0E7EE0: AJellyFishHarvesterBehaviour
// (include/game/AJellyFishHarvesterBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and the first float.
#include "toshi/TRenderName.h"
#include "game/AJellyFishHarvesterBehaviour.h"
#include "game/AJellyFishHarvesterSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/AWeaponShrinkGunTargets.h"

// A free function in game/AJellyFishHarvester.cpp: it tests whether the harvester
// (the entity at m_pUnk0C minus its 0x10-byte AEnemy list-node base) can be
// harpooned.

// Written out instead of TDEFINE_CLASS: the original puts the constructor
// and the destructor after the initialise functions.
TClass *AJellyFishHarvesterBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvesterBehaviour::CreateTObject() { return new AJellyFishHarvesterBehaviour(); }
TObject *AJellyFishHarvesterBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvesterBehaviour(); }

void AJellyFishHarvesterBehaviour::InitialiseClass() {}
void AJellyFishHarvesterBehaviour::DeinitialiseClass() {}

AJellyFishHarvesterBehaviour::AJellyFishHarvesterBehaviour()
{
    m_iHarvestState = 0;
}

AJellyFishHarvesterBehaviour::~AJellyFishHarvesterBehaviour() {}

TClass AJellyFishHarvesterBehaviour::ms_oClass("AJellyFishHarvesterBehaviour", &AEnemyBehaviour::ms_oClass,
                                               AJellyFishHarvesterBehaviour::CreateTObject,
                                               AJellyFishHarvesterBehaviour::CreateTObjectInPlace,
                                               AJellyFishHarvesterBehaviour::InitialiseClass,
                                               AJellyFishHarvesterBehaviour::DeinitialiseClass, 0x10000,
                                               sizeof(AJellyFishHarvesterBehaviour), 16);

void AJellyFishHarvesterBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    AEnemyBehaviour::OnScheduleFinished(a_iSchedule, a_pFailed);
}

void AJellyFishHarvesterBehaviour::UpdateGoal()
{
    TVector4 v = GetPathNodePosition();
    TVector4 *pV = &v;

    TBOOL bSame = pV->IsEqual(TVector4::VEC_ZERO);
    if (bSame)
        GetEnemyPosition(&m_vec130);
    else
        m_vec130 = *pV;
}

void AJellyFishHarvesterBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == 0) {
        m_fThinkDelay = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;
    if (((ANTWorldEntity *)m_pOwner)->IsDead() != 0)
        return;

    UpdateEnvironment();
    if (GetSelectedEnemy() == 0) {
        SetSelectedEnemy(ChooseEnemy());
    }

    TINT iStateId;
    if (((ANTWorldEntity *)m_pOwner)->IsResizing() != 0) {
        iStateId = 1;
        SetHarvestState(1);
    } else {
        const TVector4 &vPos = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        TVector4 v = vPos - GetPathNodePosition();
        v.y = 0.0f;
        TFLOAT fMagnitude = v.Magnitude();

        switch (m_iHarvestState) {
        case 1:
            SetHarvestState(2);
            iStateId = 0x42;
            UpdateGoal();
            if (NeedsToTurn())
                iStateId = 0x41;
            break;
        case 2:
                        if (fMagnitude < 1.4f) {
                if (((AJellyFishHarvester *)((TUINT8 *)m_pOwner - 0x10))->ShouldReleaseHeld() != 0) {
                    SetHarvestState(3);
                    iStateId = 0x43;
                } else {
                    iStateId = 0x41;
                    AdvancePathNode();
                    UpdateGoal();
                }
            } else {
                iStateId = 0x42;
                if (NeedsToTurn())
                    iStateId = 0x41;
            }
            break;
        case 3:
            if (((AJellyFishHarvester *)((TUINT8 *)m_pOwner - 0x10))->ShouldReleaseHeld() != 0) {
                iStateId = 0x43;
            } else {
                SetHarvestState(2);
                iStateId = 0x41;
                AdvancePathNode();
                UpdateGoal();
            }
            break;
        default:
            SetHarvestState(1);
            iStateId = 1;
            break;
        }
    }

    ((ANTWorldEntity *)m_pOwner)->FindComponent<AJellyFishHarvesterSchedule>()->StartSchedule(iStateId);
}

TVector4 AJellyFishHarvesterBehaviour::GetGoal()
{
    TVector4 v = m_vec130;
    v.y = ((ANTWorldEntity *)m_pOwner)->m_vTranslation.y;
    return v;
}

TBOOL AJellyFishHarvesterBehaviour::NeedsToTurn()
{
    TVector4 vFacing;
    TVector4 vDirection;
    vDirection = m_vec130 - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
    vDirection.NormaliseXZ();
    vFacing = ((ANTWorldEntity *)m_pOwner)->GetFacing();
    vFacing.NormaliseXZ();
    return vFacing.GetAngleBetweenVector(vDirection) >= 0.3f;
}


// Stand-in for an inline member the original linker stripped: its -1.0f
// follows the other float constants in this unit's .rodata.
TFLOAT AJellyFishHarvesterBehaviour::UnkStripped() { return -1.0f; }

void AJellyFishHarvesterBehaviour::HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition)
{
    AEnemyBehaviour::HandleMessage(a_pSender, a_iMessage, a_rcPosition);
    SetHarvestState(3);
}

void AJellyFishHarvesterBehaviour::SetHarvestState(TINT a_iState)
{
    m_iHarvestState = a_iState;
}

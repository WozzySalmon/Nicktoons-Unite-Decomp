// Unit 0x7F0F81E8-0x7F0F86F8 (was game/AGhostRatBehaviour.cpp):
// AGhostRatBehaviour.

#include <new>
// This header's "[ERROR] %s is to long..." (and its "") is in this unit's
// .rodata between "bad_alloc" and the constructor's floated constants.
#include "toshi/TRenderName.h"
#include "game/AGhostRatBehaviour.h"
#include "game/AGhostRat.h"
#include "game/AGhostRatSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"

// Written out instead of TDEFINE_CLASS: the constructor and destructor are
// between the create functions and the initialise functions in the original.
TClass *AGhostRatBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGhostRatBehaviour::CreateTObject() { return new AGhostRatBehaviour(); }
TObject *AGhostRatBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostRatBehaviour(); }

AGhostRatBehaviour::AGhostRatBehaviour()
{
    m_fNearDistance = 4.0f;
    m_fThinkDelay = 0.0f;
}

AGhostRatBehaviour::~AGhostRatBehaviour() {}

void AGhostRatBehaviour::InitialiseClass() {}
void AGhostRatBehaviour::DeinitialiseClass() {}

void AGhostRatBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;

    AMotorComponent *pMotor = ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor;
    if (pMotor->IsOnGround() == 0) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGhostRatSchedule>()->StartSchedule(0x5D);
        return;
    }

    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;

    AGhostRat *pRat = (AGhostRat *)((TUINT8 *)m_pOwner - 0x10);
    ANTCharEntity *pChar = (ANTCharEntity *)m_pOwner;
    if (pRat->CanSteal()) {
        pChar->m_iMoveProbeFlags = pRat->GetMoveProbeFlags() | 4;
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGhostRatSchedule>()->StartSchedule(0x5F);
    } else {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGhostRatSchedule>()->StartSchedule(0x5C);
    }
}

void AGhostRatBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    if (a_iSchedule == 0x5F && a_pFailed != TNULL)
        ((AGhostRat *)((TUINT8 *)m_pOwner - 0x10))->StartChase();
}

TClass AGhostRatBehaviour::ms_oClass("AGhostRatBehaviour", &AEnemyBehaviour::ms_oClass,
                                     AGhostRatBehaviour::CreateTObject,
                                     AGhostRatBehaviour::CreateTObjectInPlace,
                                     AGhostRatBehaviour::InitialiseClass,
                                     AGhostRatBehaviour::DeinitialiseClass, 0x10000,
                                     sizeof(AGhostRatBehaviour), 16);

TFLOAT AGhostRatBehaviour::UnkStripped() { return -1.0f; }

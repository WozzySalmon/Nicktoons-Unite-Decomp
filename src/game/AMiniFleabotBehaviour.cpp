// Unit 0x7F0FDE58-0x7F0FE490 (to be game/AMiniFleabotBehaviour.cpp):
// AMiniFleabotBehaviour (include/game/AMiniFleabotBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and the slot-14 floats.
#include "toshi/TRenderName.h"
#include "game/AMiniFleabotBehaviour.h"
#include "game/AAIBehaviourTarget.h"
#include "game/AMiniFleabotSchedule.h"
#include "game/AMiniFleabot.h"
#include "game/ANTWorldEntity.h"
#include "game/AMiniFleabotData.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAITargetRegistry.h"

TClass *AMiniFleabotBehaviour::GetClass() const { return &ms_oClass; }
TObject *AMiniFleabotBehaviour::CreateTObject() { return new AMiniFleabotBehaviour(); }
TObject *AMiniFleabotBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AMiniFleabotBehaviour(); }

AMiniFleabotBehaviour::AMiniFleabotBehaviour() : m_iUnk120(0) {}

AMiniFleabotBehaviour::~AMiniFleabotBehaviour() {}

void AMiniFleabotBehaviour::InitialiseClass() { g_oMiniFleabotTargets.CreatePool(); }

void AMiniFleabotBehaviour::DeinitialiseClass() { g_oMiniFleabotTargets.DestroyPool(); }

void AMiniFleabotBehaviour::SetSelectedEnemy(AAIEnemyNode *a_pTarget)
{
    if (m_pSelectedEnemy != TNULL)
        g_oMiniFleabotTargets.RemoveRef(m_pSelectedEnemy->m_pEnemy);
    if (a_pTarget != TNULL)
        g_oMiniFleabotTargets.AddRef(a_pTarget->m_pEnemy);
    m_pSelectedEnemy = a_pTarget;
}

void AMiniFleabotBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    AEnemyBehaviour::OnScheduleFinished(a_iSchedule, a_pFailed);
}

void AMiniFleabotBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;

    if (!((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround()) {
        m_fThinkDelay = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;

    UpdateEnvironment();
    TINT iSchedule;
    if (GetSelectedEnemy() != TNULL && CanSeeSelectedEnemy()) {
        if (m_iUnk120 == 1) {
            m_iUnk120 = 0;
            iSchedule = 0x63;
        } else {
            TVector4 oPos;
            GetEnemyPosition(&oPos);
            TFLOAT fDistance = TVector4::DistanceXZ(((ANTWorldEntity *)m_pOwner)->m_vTranslation, oPos);
            TVector4 vDir;
            TVector4 vForward;
            vDir = oPos - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
            vDir.NormaliseXZ();
            vForward = ((ANTWorldEntity *)m_pOwner)->GetFacing();
            vForward.NormaliseXZ();
            TFLOAT fAngle = vForward.GetAngleBetweenVector(vDir);
            AMiniFleabotTuning *pData = g_pMiniFleabotData->m_pRanges;
            if (fDistance >= pData->m_fUnk8 || fDistance < pData->m_fUnk4 || fAngle > 0.3f * g_fPi)
                iSchedule = 0x64;
            else
                iSchedule = 0x63;
        }
    } else {
        iSchedule = 1;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<AMiniFleabotSchedule>()->StartSchedule(iSchedule);
}

void AMiniFleabotBehaviour::OnLureStarted()
{
    AEnemyBehaviour::OnLureStarted();
    ((AMiniFleabot *)((TUINT8 *)m_pOwner - 0x10))->m_iJumpsToLure = 1;
}

inline TFLOAT AMiniFleabotBehaviour::GetSightRange()
{
    return g_pMiniFleabotData->m_pRanges->m_fUnk0;
}

TFLOAT AMiniFleabotBehaviour::StrippedNegOne() { return -1.0f; }

TClass AMiniFleabotBehaviour::ms_oClass("AMiniFleabotBehaviour", &AEnemyBehaviour::ms_oClass,
                                        AMiniFleabotBehaviour::CreateTObject,
                                        AMiniFleabotBehaviour::CreateTObjectInPlace,
                                        AMiniFleabotBehaviour::InitialiseClass,
                                        AMiniFleabotBehaviour::DeinitialiseClass, 0x10000,
                                        sizeof(AMiniFleabotBehaviour), 16);

AAITargetRegistry g_oMiniFleabotTargets;

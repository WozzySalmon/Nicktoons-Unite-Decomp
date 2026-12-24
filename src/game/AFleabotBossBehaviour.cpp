// Unit 0x7F102344-0x7F102A18: AFleabotBossBehaviour.

#include <new>
// This header's "[ERROR] %s is to long..." string is in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TVector4.h"
#include "game/AFleabotBossBehaviour.h"
#include "game/AFleabotBossSchedule.h"
#include "game/AFleabotBoss.h"
#include "game/AMiniFleabot.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/AExcludeEntityCallback.h"
#include "game/ABossData.h"
#include "game/AEntityHash.h"

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");

TClass *AFleabotBossBehaviour::GetClass() const { return &ms_oClass; }
TObject *AFleabotBossBehaviour::CreateTObject() { return new AFleabotBossBehaviour(); }
TObject *AFleabotBossBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFleabotBossBehaviour(); }

void AFleabotBossBehaviour::InitialiseClass() {}
void AFleabotBossBehaviour::DeinitialiseClass() {}

AFleabotBossBehaviour::AFleabotBossBehaviour() {}
AFleabotBossBehaviour::~AFleabotBossBehaviour() {}


TClass AFleabotBossBehaviour::ms_oClass("AFleabotBossBehaviour", &AEnemyBehaviour::ms_oClass,
                                        AFleabotBossBehaviour::CreateTObject,
                                        AFleabotBossBehaviour::CreateTObjectInPlace,
                                        AFleabotBossBehaviour::InitialiseClass,
                                        AFleabotBossBehaviour::DeinitialiseClass, 0x10000,
                                        sizeof(AFleabotBossBehaviour), 16);

void AFleabotBossBehaviour::SelectSchedule()
{
    TINT iSchedule;

    if (m_fUnk18 > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == 0) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;

    iSchedule = -1;
    UpdateEnvironment();
    AFleabotBoss *pBoss = (AFleabotBoss *)((TUINT8 *)m_pOwner - 0x10);
    if (pBoss->m_iUnk410 == 1 || pBoss->m_iUnk410 == 3) {
        AFleabotBossSchedule *pSchedule = ((ANTWorldEntity *)m_pOwner)->FindComponent<AFleabotBossSchedule>();
        iSchedule = 1;
        if (pSchedule->CanScheduleInterrupt(0x68))
            iSchedule = 0x68;
    } else if (pBoss->m_iUnk410 == 4) {
        iSchedule = 0x69;
        if (CountMiniFleabots() < g_pBossData->m_pTuning->m_iMaxMiniFleabots)
            iSchedule = 0x6A;
    } else if (pBoss->m_iUnk410 == 6) {
        iSchedule = 0x68;
    } else if (m_oFlags20.IsSet(0)) {
        TVector4 oTarget;
        TVector4 oDirection;
        TVector4 oFacing;
        GetEnemyPosition(&oTarget);
        TFLOAT fDistSq = TVector4::DistanceSqXZ(oTarget, ((ANTWorldEntity *)m_pOwner)->m_vTranslation);
        oDirection = oTarget - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        oDirection.NormaliseXZ();
        oFacing = ((ANTWorldEntity *)m_pOwner)->GetFacing();
        oFacing.NormaliseXZ();
        TFLOAT fAngle = oFacing.GetAngleBetweenVector(oDirection);
        if (pBoss->m_iUnk410 == 2) {
            TFLOAT fRadius = g_pBossData->m_pAttackRanges->m_fFleabotRadius;
            if (fDistSq >= fRadius * fRadius) {
                iSchedule = 0x67;
                if (fAngle > lbl_801984C8 * 0.25f)
                    iSchedule = 0x66;
            } else {
                iSchedule = 0x68;
            }
        }
    } else {
        iSchedule = 1;
    }

    ((ANTWorldEntity *)m_pOwner)->FindComponent<AFleabotBossSchedule>()->StartSchedule(iSchedule);
}

TINT AFleabotBossBehaviour::CountMiniFleabots()
{
    TINT iCount = 0;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pOwner;
    AExcludeEntityCallback oCallback(pEntity);
    TUINT32 uiCount;
    AEntityHash *pHash = AEntityHash::ms_pSingleton;
    const TVector4 *pPos = &pEntity->m_vTranslation;
    TFLOAT fRange = GetSightRange();
    AEntityHashResult *apFound = pHash->FindInRadius(pPos, fRange, &uiCount, &oCallback, 0, 0x1F4, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&AMiniFleabot::ms_oClass))
            iCount++;
    }
    return iCount;
}

TFLOAT AFleabotBossBehaviour::UnkStripped() { return -1.0f; }

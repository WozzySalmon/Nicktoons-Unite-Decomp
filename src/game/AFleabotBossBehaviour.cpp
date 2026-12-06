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
#include "game/TUnk7F076068.h"
#include "game/TUnk80195B1C.h"
#include "game/AEntityHash.h"

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");

TClass *AFleabotBossBehaviour::GetClass() const { return &ms_oClass; }
TObject *AFleabotBossBehaviour::CreateTObject() { return new AFleabotBossBehaviour(); }
TObject *AFleabotBossBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFleabotBossBehaviour(); }

AFleabotBossBehaviour::AFleabotBossBehaviour() {}
AFleabotBossBehaviour::~AFleabotBossBehaviour() {}

void AFleabotBossBehaviour::InitialiseClass() {}
void AFleabotBossBehaviour::DeinitialiseClass() {}

TClass AFleabotBossBehaviour::ms_oClass("AFleabotBossBehaviour", &AEnemyBehaviour::ms_oClass,
                                        AFleabotBossBehaviour::CreateTObject,
                                        AFleabotBossBehaviour::CreateTObjectInPlace,
                                        AFleabotBossBehaviour::InitialiseClass,
                                        AFleabotBossBehaviour::DeinitialiseClass, 0x10000,
                                        sizeof(AFleabotBossBehaviour), 16);

void AFleabotBossBehaviour::Unk7F1B7760()
{
    TINT iSchedule;

    if (m_fUnk18 > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15() == 0) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() == 0x83)
        return;

    iSchedule = -1;
    Unk7F1B8028();
    AFleabotBoss *pBoss = (AFleabotBoss *)((TUINT8 *)m_pUnk0C - 0x10);
    if (pBoss->m_iUnk410 == 1 || pBoss->m_iUnk410 == 3) {
        AFleabotBossSchedule *pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AFleabotBossSchedule>();
        iSchedule = 1;
        if (pSchedule->Unk7F1C168C(0x68))
            iSchedule = 0x68;
    } else if (pBoss->m_iUnk410 == 4) {
        iSchedule = 0x69;
        if (Unk7F1B833C((ANTCharEntity *)m_pUnk0C) < g_pUnk80195B1C->m_pUnkC->m_iUnk7C)
            iSchedule = 0x6A;
    } else if (pBoss->m_iUnk410 == 6) {
        iSchedule = 0x68;
    } else if (m_oFlags20.m_Values[0] & 1) {
        TVector4 oTarget, oDirection, oFacingCopy;
        Unk7F1B7F84(&oTarget);
        TVector4 oDelta = oTarget - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
        TFLOAT fDistSq = oDelta.x * oDelta.x + oDelta.z * oDelta.z;
        oDirection = oDelta;
        oDirection.NormaliseXZ();
        oFacingCopy = ((ANTWorldEntity *)m_pUnk0C)->Unk7F084050();
        oFacingCopy.NormaliseXZ();
        TFLOAT fAngle = oFacingCopy.GetAngleBetweenVector(oDirection);
        if (pBoss->m_iUnk410 == 2) {
            TFLOAT fRadius = g_pUnk80195B1C->m_pUnk8->m_fUnkC;
            if (fDistSq < fRadius * fRadius) {
                iSchedule = 0x68;
            } else {
                iSchedule = 0x67;
                if (!(fAngle <= lbl_801984C8 * 0.25f))
                    iSchedule = 0x66;
            }
        }
    } else {
        iSchedule = 1;
    }

    AFleabotBossSchedule *pSchedule = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AFleabotBossSchedule>();
    if (pSchedule)
        pSchedule->Unk7F1C1548(iSchedule);
}

TINT AFleabotBossBehaviour::Unk67()
{
    TINT iCount = 0;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
    TUnk7F076068 oCallback(pEntity);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->Unk7F075B94(
        &pEntity->m_vTranslation, &uiCount, &oCallback, 0, 0x1F4, 0, Unk7F1B9C14());
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&AMiniFleabot::ms_oClass))
            iCount++;
    }
    return iCount;
}

TFLOAT AFleabotBossBehaviour::UnkStripped() { return -1.0f; }

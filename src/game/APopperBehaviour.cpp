// Unit 0x7F105464-0x7F105A7C: APopperBehaviour, the popper enemy's AI behaviour.

#include <new>
// The original's .rodata has this header's "[ERROR] %s..." string between
// "bad_alloc" and the constructor's -1.0f.
#include "toshi/TRenderName.h"
#include "game/APopperBehaviour.h"
#include "game/APopperSchedule.h"
#include "game/AEnemy.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/APopperData.h"

TClass *APopperBehaviour::GetClass() const { return &ms_oClass; }
TObject *APopperBehaviour::CreateTObject() { return new APopperBehaviour(); }
TObject *APopperBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APopperBehaviour(); }
void APopperBehaviour::InitialiseClass() {}
void APopperBehaviour::DeinitialiseClass() {}

APopperBehaviour::APopperBehaviour()
{
    m_fCountdown = -1.0f;
}

APopperBehaviour::~APopperBehaviour() {}

void APopperBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    AEnemyBehaviour::OnScheduleFinished(a_iSchedule, a_pFailed);
}

void APopperBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == 0) {
        m_fThinkDelay = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() == 0x83)
        return;
    AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pOwner - 0x10);
    if (pEnemy->IsKnockedDown() == 1)
        return;

    UpdateEnvironment();
    TINT iSchedule;
    if (m_oFlags20.IsSet(0)) {
        TVector4 vTarget;
        GetEnemyPosition(&vTarget);
        TVector4 vDir;
        TVector4 vForward;
        const TVector4 &rcPos = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        TFLOAT fDistSq = TVector4::DistanceSqXZ(vTarget, rcPos);
        vDir = vTarget - rcPos;
        vDir.NormaliseXZ();
        vForward = ((ANTWorldEntity *)m_pOwner)->GetFacing();
        vForward.NormaliseXZ();
        if (vForward.GetAngleBetweenVector(vDir) > 0.785f) {
            iSchedule = 0x6C;
        } else {
            APopperData *pTable = APopperData::ms_pSingleton;
            if (m_fCountdown < 0.0f && fDistSq >= pTable->m_pRanges->m_fUnk8 * pTable->m_pRanges->m_fUnk8) {
                iSchedule = 0x6E;
                m_fCountdown = pTable->m_pTuning->m_fAttackCountdown;
            } else if (fDistSq >= pTable->m_pRanges->m_fUnk4 * pTable->m_pRanges->m_fUnk4) {
                iSchedule = 0xD;
            } else if (fDistSq < pTable->m_pRanges->m_fUnk8 * pTable->m_pRanges->m_fUnk8) {
                if (m_fCountdown < 0.0f) {
                    iSchedule = 0x6E;
                    m_fCountdown = pTable->m_pTuning->m_fUnk4;
                } else {
                    iSchedule = 1;
                    if (ARandom::GetSingleton()->m_oRandom.GetInt(3) <= 1)
                        iSchedule = 0x6D;
                }
            } else {
                iSchedule = 0x6D;
            }
        }
    } else {
        iSchedule = 1;
    }
    ((ANTWorldEntity *)m_pOwner)->FindComponent<APopperSchedule>()->StartSchedule(iSchedule);
}

void APopperBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fCountdown > 0.0f)
        m_fCountdown -= a_fDeltaTime;
    AEnemyBehaviour::Tick(a_fDeltaTime);
}

TBOOL APopperBehaviour::GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1A:
        *a_pf1 = 0.25f;
        *a_pf2 = 2.0f;
        return TTRUE;
    default:
        return TFALSE;
    }
}

TFLOAT APopperBehaviour::UnkStripped() { return -1.0f; }

TClass APopperBehaviour::ms_oClass("APopperBehaviour", &AEnemyBehaviour::ms_oClass,
                                   APopperBehaviour::CreateTObject, APopperBehaviour::CreateTObjectInPlace,
                                   APopperBehaviour::InitialiseClass, APopperBehaviour::DeinitialiseClass,
                                   0x10000, sizeof(APopperBehaviour), 16);

// Inline: emitted after the static initialiser.
inline TFLOAT APopperBehaviour::GetSightRange()
{
    return APopperData::ms_pSingleton->m_pRanges->m_fUnk0;
}

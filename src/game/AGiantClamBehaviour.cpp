// Unit 0x7F0E16B8-0x7F0E2164: AGiantClamBehaviour.
// The giant clam's AI behaviour: it picks a schedule from the target's
// distance, height and bearing, and reports the type of an entity.

#include <new>
// This header supplies the "[ERROR] %s is to long..." string that follows
// "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/AGiantClamBehaviour.h"
#include "game/AEnemy.h"
#include "game/AGiantClamSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/AGameplayData.h"
#include "game/AAIEnemyNode.h"
#include "game/AGiantClam.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

TClass *AGiantClamBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGiantClamBehaviour::CreateTObject() { return new AGiantClamBehaviour(); }
TObject *AGiantClamBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGiantClamBehaviour(); }

void AGiantClamBehaviour::InitialiseClass() {}
void AGiantClamBehaviour::DeinitialiseClass() {}

AGiantClamBehaviour::AGiantClamBehaviour()
{
    m_fNearDistance = 5.5f;
    m_fThinkDelay = 0.3f;
}

AGiantClamBehaviour::~AGiantClamBehaviour() {}

TClass AGiantClamBehaviour::ms_oClass("AGiantClamBehaviour", &AEnemyBehaviour::ms_oClass,
                                       AGiantClamBehaviour::CreateTObject,
                                       AGiantClamBehaviour::CreateTObjectInPlace,
                                       AGiantClamBehaviour::InitialiseClass,
                                       AGiantClamBehaviour::DeinitialiseClass, 0x10000,
                                       sizeof(AGiantClamBehaviour), 16);

TINT AGiantClamBehaviour::IsTargetValid(ANTCharEntity *a_pEntity)
{
    TClass *pPlayerClass = &APlayerEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pPlayerClass))
        return 1;
    TClass *pEnemyClass = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pEnemyClass))
        return a_pEntity->m_iPossessed;
    return 0;
}

TINT AGiantClamBehaviour::IsEnemy(ANTCharEntity *a_pEntity)
{
    TClass *pPlayerClass = &APlayerEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pPlayerClass)) {
        TBOOL bResult = TFALSE;
        if (a_pEntity->GetPhasedOut() != 0 || a_pEntity->IsGuarded() != 0 || a_pEntity->IsDead() != 0)
            bResult = TTRUE;
        return bResult;
    }
    TClass *pEnemyClass = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pEnemyClass)) {
        // AEnemy's ANTCharEntity part is at 0x10 (its first base is a
        // 0x10-byte list node); the downcast must not add the downcast null
        // check the original does not have.
        AEnemy *pEnemy = static_cast<AEnemy *>(static_cast<void *>((TUINT8 *)a_pEntity - sizeof(TStubBaseNode10)));
        if (a_pEntity->m_iPossessed != 0)
            return pEnemy->IsGuarded();
        return 0;
    }
    return 1;
}

void AGiantClamBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;

    if (((AGiantClam *)((TUINT8 *)m_pOwner - 0x10))->m_pVictim != TNULL) {
        SetSelectedEnemy(ChooseEnemy());
    }

    TINT iSchedule = 0x3F;
    UpdateEnvironment();
    TBOOL bSkipChecks = TTRUE;
    if ((((AGiantClam *)((TUINT8 *)m_pOwner - 0x10))->m_oEnemyFlags2.m_Values[0] & 8) == 0)
        bSkipChecks = TFALSE;
    if (bSkipChecks == TFALSE && GetSelectedEnemy() != TNULL) {
        TVector4 sPos;
        TVector4 sDelta;
        TVector4 sFacing;
        GetEnemyPosition(&sPos);
        TFLOAT fDistance = TVector4::DistanceXZ(sPos, ((ANTWorldEntity *)m_pOwner)->m_vTranslation);
        TFLOAT fHeight = sPos.y - ((ANTWorldEntity *)m_pOwner)->m_vTranslation.y;

        if (((ANTCharEntity *)GetSelectedEnemy())->IsA(&ANTCharEntity::ms_oClass)) {
            if (((ANTCharEntity *)GetSelectedEnemy())->GetPhasedOut() != 0
                || ((ANTCharEntity *)GetSelectedEnemy())->IsGuarded() != 0) {
                SetSelectedEnemy(ChooseEnemy());
                return;
            }
        }

        if (((ANTCharEntity *)GetSelectedEnemy())->IsA(&APlayerEntity::ms_oClass)
            && ((ANTCharEntity *)GetSelectedEnemy())->GetPhasedOut() != 0) {
            iSchedule = 0x3F;
        } else if (fHeight >= -0.5f && fHeight <= 1.0f
                   && fDistance <= AGameplayData::ms_pSingleton->m_pAttackRanges->m_fGiantClam) {
            iSchedule = 0x3C;
            GetEnemyPosition(&sDelta);
            sDelta -= ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
            sDelta.NormaliseXZ();
            sFacing = ((ANTWorldEntity *)m_pOwner)->GetFacing();
            sFacing.NormaliseXZ();
            TFLOAT fAngle = sFacing.GetAngleBetweenVector(sDelta);
            TFLOAT fFov = AGameplayData::ms_pSingleton->m_pGeneral->m_fClamView * 0.5f;
            if (fAngle < fFov * 0.01745329424738884f)
                iSchedule = 0x3D;
        } else {
            iSchedule = 0x3C;
        }
    }

    ((ANTWorldEntity *)m_pOwner)->FindComponent<AGiantClamSchedule>()->StartSchedule(iSchedule);
}

AAIEnemyNode *AGiantClamBehaviour::ChooseEnemy()
{
    if (m_oEnemies.IsEmpty() == 1)
        return TNULL;
    return (AAIEnemyNode *)FindBestEnemy();
}

T2GenericDList::Node *AGiantClamBehaviour::FindBestEnemy()
{
    AAIEnemyNode *pBest = TNULL;
    TFLOAT fBest = AGameplayData::ms_pSingleton->m_pSightRanges->m_fGiantClam;
    TVector4 vFacing;
    TVector4 vDirection;

    T2DList<AAIEnemyNode>::Iterator it = m_oEnemies.Begin();
    T2DList<AAIEnemyNode>::Iterator end = m_oEnemies.End();
    while (it != end) {
        TFLOAT fDistance = TVector4::DistanceXZ(((ANTWorldEntity *)m_pOwner)->m_vTranslation,
                                                it->m_pEnemy->m_vTranslation);
        vDirection = it->m_pEnemy->m_vTranslation - ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        vDirection.NormaliseXZ();
        vFacing = ((ANTWorldEntity *)m_pOwner)->GetFacing();
        vFacing.NormaliseXZ();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDirection);
        if (fDistance < fBest &&
            fAngle < (180.0f - AGameplayData::ms_pSingleton->m_pGeneral->m_fClamSearchCone * 0.5f) * 0.01745329424738884f) {
            pBest = &*it;
            fBest = fDistance;
        }
        ++it;
    }
    return (T2GenericDList::Node *)pBest;
}

// Out of line so its -1.0f goes before the vtable, as in the original.
TFLOAT AGiantClamBehaviour::UnkStrippedFloat() { return -1.0f; }

inline TFLOAT AGiantClamBehaviour::GetSightRange()
{
    return AGameplayData::ms_pSingleton->m_pSightRanges->m_fGiantClam;
}

inline void AGiantClamBehaviour::HandleMessage(TObject *, TINT, const TVector4 &) {}

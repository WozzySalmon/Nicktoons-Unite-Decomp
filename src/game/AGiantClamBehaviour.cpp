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
#include "game/TUnk8019599C.h"
#include "game/TUnk7F0AEBDCNode.h"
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
    m_fUnkCC = 5.5f;
    m_fUnk18 = 0.3f;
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
        return a_pEntity->m_iUnk2B4;
    return 0;
}

TINT AGiantClamBehaviour::IsEnemy(ANTCharEntity *a_pEntity)
{
    TClass *pPlayerClass = &APlayerEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pPlayerClass)) {
        TBOOL bResult = TFALSE;
        if (a_pEntity->Unk7F0803B8() != 0 || a_pEntity->Unk7F07DB8C() != 0 || a_pEntity->IsDead() != 0)
            bResult = TTRUE;
        return bResult;
    }
    TClass *pEnemyClass = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pEnemyClass)) {
        // AEnemy's ANTCharEntity part is at 0x10 (its first base is a
        // 0x10-byte list node); the downcast must not add the downcast null
        // check the original does not have.
        AEnemy *pEnemy = static_cast<AEnemy *>(static_cast<void *>((TUINT8 *)a_pEntity - sizeof(TStubBaseNode10)));
        if (a_pEntity->m_iUnk2B4 != 0)
            return pEnemy->Unk7F07DB8C();
        return 0;
    }
    return 1;
}

void AGiantClamBehaviour::SelectSchedule()
{
    if (m_fUnk18 > 0.0f)
        return;

    if (((AGiantClam *)((TUINT8 *)m_pUnk0C - 0x10))->m_pUnk430 != TNULL) {
        SetSelectedEnemy(ChooseEnemy());
    }

    TINT iSchedule = 0x3F;
    UpdateEnvironment();
    TBOOL bSkipChecks = TTRUE;
    if ((((AGiantClam *)((TUINT8 *)m_pUnk0C - 0x10))->m_oUnk3D4.m_Values[0] & 8) == 0)
        bSkipChecks = TFALSE;
    if (bSkipChecks == TFALSE && GetSelectedEnemy() != TNULL) {
        TVector4 sPos;
        TVector4 sDelta;
        TVector4 sFacing;
        GetEnemyPosition(&sPos);
        TFLOAT fDistance = TVector4::DistanceXZ(sPos, ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation);
        TFLOAT fHeight = sPos.y - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.y;

        if (((ANTCharEntity *)GetSelectedEnemy())->IsA(&ANTCharEntity::ms_oClass)) {
            if (((ANTCharEntity *)GetSelectedEnemy())->Unk7F0803B8() != 0
                || ((ANTCharEntity *)GetSelectedEnemy())->Unk7F07DB8C() != 0) {
                SetSelectedEnemy(ChooseEnemy());
                return;
            }
        }

        if (((ANTCharEntity *)GetSelectedEnemy())->IsA(&APlayerEntity::ms_oClass)
            && ((ANTCharEntity *)GetSelectedEnemy())->Unk7F0803B8() != 0) {
            iSchedule = 0x3F;
        } else if (fHeight >= -0.5f && fHeight <= 1.0f
                   && fDistance <= TUnk8019599C::ms_pSingleton->m_pUnk44->m_fUnk04) {
            iSchedule = 0x3C;
            GetEnemyPosition(&sDelta);
            sDelta -= ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
            sDelta.NormaliseXZ();
            sFacing = ((ANTWorldEntity *)m_pUnk0C)->GetFacing();
            sFacing.NormaliseXZ();
            TFLOAT fAngle = sFacing.GetAngleBetweenVector(sDelta);
            TFLOAT fFov = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk9C * 0.5f;
            if (fAngle < fFov * 0.01745329424738884f)
                iSchedule = 0x3D;
        } else {
            iSchedule = 0x3C;
        }
    }

    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AGiantClamSchedule>()->StartSchedule(iSchedule);
}

TUnk7F0AEBDCNode *AGiantClamBehaviour::ChooseEnemy()
{
    if (m_pUnk24.IsEmpty() == 1)
        return TNULL;
    return (TUnk7F0AEBDCNode *)FindBestEnemy();
}

T2GenericDList::Node *AGiantClamBehaviour::FindBestEnemy()
{
    TUnk7F0AEBDCNode *pBest = TNULL;
    TFLOAT fBest = TUnk8019599C::ms_pSingleton->m_pUnk40->m_fUnk04;
    TVector4 vFacing;
    TVector4 vDirection;

    T2DList<TUnk7F0AEBDCNode>::Iterator it = m_pUnk24.Begin();
    T2DList<TUnk7F0AEBDCNode>::Iterator end = m_pUnk24.End();
    while (it != end) {
        TFLOAT fDistance = TVector4::DistanceXZ(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
                                                it->m_pUnk08->m_vTranslation);
        vDirection = it->m_pUnk08->m_vTranslation - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
        vDirection.NormaliseXZ();
        vFacing = ((ANTWorldEntity *)m_pUnk0C)->GetFacing();
        vFacing.NormaliseXZ();
        TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDirection);
        if (fDistance < fBest &&
            fAngle < (180.0f - TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnkA0 * 0.5f) * 0.01745329424738884f) {
            pBest = &*it;
            fBest = fDistance;
        }
        ++it;
    }
    return (T2GenericDList::Node *)pBest;
}

// Out of line so its -1.0f goes before the vtable, as in the original.
TFLOAT AGiantClamBehaviour::UnkStrippedFloat() { return -1.0f; }

inline TFLOAT AGiantClamBehaviour::Unk7F1B9C14()
{
    return TUnk8019599C::ms_pSingleton->m_pUnk40->m_fUnk04;
}

inline void AGiantClamBehaviour::HandleMessage(TObject *, TINT, const TVector4 &) {}

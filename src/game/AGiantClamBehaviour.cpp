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

TINT AGiantClamBehaviour::Unk7F1B833C(ANTCharEntity *a_pEntity)
{
    TClass *pPlayerClass = &APlayerEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pPlayerClass))
        return 1;
    TClass *pEnemyClass = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pEnemyClass))
        return a_pEntity->m_iUnk2B4;
    return 0;
}

TINT AGiantClamBehaviour::Unk7F1B91EC(ANTCharEntity *a_pEntity)
{
    TClass *pPlayerClass = &APlayerEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pPlayerClass)) {
        TBOOL bResult = TFALSE;
        if (a_pEntity->Unk7F0803B8() != 0 || a_pEntity->Unk7F07DB8C() != 0 || a_pEntity->Unk7F084688() != 0)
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

void AGiantClamBehaviour::Unk7F1B7760()
{
    AGiantClam *pOwner = static_cast<AGiantClam *>(static_cast<ANTCharEntity *>(m_pUnk0C));
    TVector4 sPos, sDelta;
    if (m_fUnk18 > 0.0f)
        return;

    if (pOwner->m_pUnk430 != TNULL) {
        Unk7F1B9C64(Unk7F1B9C6C());
    }
    Unk7F1B9C04();

    TINT iSchedule = 0x3F;
    TBOOL bSkipChecks = TTRUE;
    if ((pOwner->m_uiUnk3D4 & 8) == 0)
        bSkipChecks = TFALSE;
    if (bSkipChecks == TFALSE) {
        if (Unk7F1B9338() != TNULL) {
            Unk7F1B7F84(&sPos);
            TFLOAT fDistance = TVector4::DistanceXZ(sPos, ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation);
            TFLOAT fHeight = sPos.y - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.y;

            TClass *pCharClass = &ANTCharEntity::ms_oClass;
            if (((ANTCharEntity *)Unk7F1B9338())->GetClass()->IsA(pCharClass)) {
                if (((ANTCharEntity *)Unk7F1B9338())->Unk7F0803B8() != 0
                    || ((ANTCharEntity *)Unk7F1B9338())->Unk7F07DB8C() != 0) {
                    Unk7F1B9C64(Unk7F1B9C6C());
                    return;
                }
            }

            TClass *pPlayerClass = &APlayerEntity::ms_oClass;
            if (((ANTCharEntity *)Unk7F1B9338())->GetClass()->IsA(pPlayerClass)
                && ((ANTCharEntity *)Unk7F1B9338())->Unk7F0803B8() != 0) {
                iSchedule = 0x3F;
            } else if (fHeight < -0.5f || fHeight > 1.0f
                       || fDistance > TUnk8019599C::ms_pSingleton->m_pUnk44->m_fUnk04) {
                iSchedule = 0x3C;
            } else {
                iSchedule = 0x3C;
                Unk7F1B7F84(&sDelta);
                sDelta.x -= ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.x;
                sDelta.y -= ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.y;
                sDelta.z -= ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation.z;
                sDelta.NormaliseXZ();
                TVector4 sForward = ((ANTWorldEntity *)m_pUnk0C)->Unk7F084050();
                TVector4 sForwardN = sForward;
                sForwardN.NormaliseXZ();
                if (sForwardN.GetAngleBetweenVector(sDelta) <
                    TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk9C * 0.5f * 0.01745329424738884f)
                    iSchedule = 0x3D;
            }
        }
    }

    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AGiantClamSchedule>()->Unk7F1C1548(iSchedule);
}

TUnk7F0AEBDCNode *AGiantClamBehaviour::Unk7F1B9C6C()
{
    if (m_pUnk24.IsEmpty() == 1)
        return TNULL;
    return (TUnk7F0AEBDCNode *)Unk7F1B9280();
}

T2GenericDList::Node *AGiantClamBehaviour::Unk7F1B9280()
{
    TUnk7F0AEBDCNode *pBest = TNULL;
    TFLOAT fBest = TUnk8019599C::ms_pSingleton->m_pUnk40->m_fUnk04;

    T2DList<TUnk7F0AEBDCNode>::Iterator it = m_pUnk24.Begin();
    T2DList<TUnk7F0AEBDCNode>::Iterator end = m_pUnk24.End();
    TFLOAT fHalf = 0.5f;
    TFLOAT fMaxAngle = 180.0f;
    TFLOAT fRadians = 0.01745329424738884f;
    while (it != end) {
        TUnk7F0AEBDCNode *pNode = (TUnk7F0AEBDCNode *)it.m_pNode;
        TFLOAT fDistance = TVector4::DistanceXZ(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
                                                pNode->m_pUnk08->m_vTranslation);
        if (fDistance < fBest) {
            TVector4 sDir = pNode->m_pUnk08->m_vTranslation - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
            sDir.NormaliseXZ();
            TVector4 sForward = ((ANTWorldEntity *)m_pUnk0C)->Unk7F084050();
            TVector4 sForwardN = sForward;
            sForwardN.NormaliseXZ();
            if (sForwardN.GetAngleBetweenVector(sDir) <
                (fMaxAngle - TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnkA0 * fHalf) * fRadians) {
                pBest = pNode;
                fBest = fDistance;
            }
        }
        it++;
    }
    return (T2GenericDList::Node *)pBest;
}

inline TFLOAT AGiantClamBehaviour::Unk7F1B9C14()
{
    return TUnk8019599C::ms_pSingleton->m_pUnk40->m_fUnk04;
}

inline void AGiantClamBehaviour::Unk7F1B88AC(TObject *, TINT, const TVector4 &) {}

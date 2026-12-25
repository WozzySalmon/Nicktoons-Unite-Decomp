// Unit 0x7F0F16A4-0x7F0F1E5C (was game/AVladBehaviour.cpp): AVladBehaviour
// (include/game/AVladBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] ..." string and its ""
// between "bad_alloc" and the slot-14 floats.
#include "toshi/TRenderName.h"
#include "game/AVladBehaviour.h"
#include "game/AGhostGuard.h"
#include "game/ANTWorldEntity.h"
#include "game/AVlad.h"
#include "game/AVladSchedule.h"
#include "game/AEntityHash.h"
#include "game/AExcludeEntityCallback.h"
#include "game/AShadowManager.h"

// Written out instead of TDEFINE_CLASS: the original has the initialise
// functions before the constructor and destructor.
TClass *AVladBehaviour::GetClass() const { return &ms_oClass; }
TObject *AVladBehaviour::CreateTObject() { return new AVladBehaviour(); }
TObject *AVladBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AVladBehaviour(); }
void AVladBehaviour::InitialiseClass() {}
void AVladBehaviour::DeinitialiseClass() {}

AVladBehaviour::AVladBehaviour() {}
AVladBehaviour::~AVladBehaviour() {}

void AVladBehaviour::SelectSchedule()
{
    if (((AVlad *)((TUINT8 *)m_pOwner - 0x10))->m_iAttackState == 8) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AVladSchedule>()->StartSchedule(1);
        return;
    }
    if (m_fThinkDelay > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->IsOnGround() == 0
        && ((AVlad *)((TUINT8 *)m_pOwner - 0x10))->m_iAttackState != 6) {
        m_fThinkDelay = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pOwner)->GetState() != 0x83) {
        UpdateEnvironment();
        TINT iSchedule;
        // The original materialises this bit as 0/1 before testing it.
        TBOOL bFlag = 1;
        if ((m_oFlags20.m_Values[0] & 1) == 0)
            bFlag = 0;
        if (bFlag != 0) {
            AVlad *pVlad = (AVlad *)((TUINT8 *)m_pOwner - 0x10);
            if (pVlad->m_iPhaseActive == 1)
                iSchedule = 0x53;
            else if (pVlad->m_iAttackState == 2)
                iSchedule = 0x51;
            else if (pVlad->m_iAttackState == 4)
                iSchedule = 0x52;
            else if (CountEnemiesNear() <= 3)
                iSchedule = 0x4F;
            else
                iSchedule = 1;
        } else {
            iSchedule = 1;
        }
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AVladSchedule>()->StartSchedule(iSchedule);
    }
}

TINT AVladBehaviour::CountEnemiesNear()
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
    AExcludeEntityCallback oCallback(pOwner);
    TUINT32 uiCount;
    AEntityHash *pSingleton = AEntityHash::ms_pSingleton;
    TVector4 *pPosition = &pOwner->m_vTranslation;
    TFLOAT fRadius = GetSightRange();
    AEntityHashResult *apFound = pSingleton->FindInRadius(pPosition, fRadius, &uiCount, &oCallback, 0, 0x1F4, 0);
    TINT iCount = 0;
    for (TUINT32 i = 0; i < uiCount; ++i) {
        if (apFound[i].m_pEntity->GetClass()->IsA(&AGhostGuard::ms_oClass))
            iCount++;
    }
    return iCount;
}

void AVladBehaviour::HandleMessage(TObject *, TINT, const TVector4 &)
{
    AVlad *pVlad = (AVlad *)((TUINT8 *)m_pOwner - 0x10);
    if (pVlad->m_iHealth <= 0) {
        if (((ANTWorldEntity *)m_pOwner)->GetState() != 0x83) {
            ((ANTWorldEntity *)m_pOwner)->FindComponent<AVladSchedule>()->StartSchedule(7);
            ((ANTWorldEntity *)m_pOwner)->OnDeath();
        }
    } else if (((ANTWorldEntity *)m_pOwner)->GetState() != 3) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AVladSchedule>()->StartSchedule(4);
        AGlowManager::ms_pSingleton->StartStunRing((ANTCharEntity *)m_pOwner);
    }
}

TClass AVladBehaviour::ms_oClass("AVladBehaviour", &AEnemyBehaviour::ms_oClass,
                                 AVladBehaviour::CreateTObject,
                                 AVladBehaviour::CreateTObjectInPlace,
                                 AVladBehaviour::InitialiseClass,
                                 AVladBehaviour::DeinitialiseClass, 0x10000,
                                 sizeof(AVladBehaviour), 16);

// Dead-stripped in the retail binary; only its -1.0f constant survives, after
// the 0.0f and 0.2f of SelectSchedule.
TSTRIPPED static TFLOAT AVladBehaviour_StrippedMinusOne() { return -1.0f; }

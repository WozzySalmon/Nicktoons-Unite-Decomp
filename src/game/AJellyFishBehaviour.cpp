// Unit 0x7F0D531C-0x7F0D5A14: AJellyFishBehaviour.
// The jellyfish's AI behaviour: it waits for a timer, tells the jellyfish
// schedule which animation to play, and reports the type of an entity.

#include <new>
// TRenderName.h supplies the "[ERROR] %s is to long..." string and the
// empty string after "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/AJellyFishBehaviour.h"
#include "game/AJellyFish.h"
#include "game/AJellyFishSchedule.h"
#include "game/AFriendEntity.h"
#include "game/APlankton.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/AEnemy.h"

// A free function in game/ANTCharEntity.cpp (r3 is an int).
TINT IsPlayerAttack(TINT a_iUnk) __asm__("IsPlayerAttack__Fi");

// Written out instead of TDEFINE_CLASS: the original puts the constructor and
// the destructor before the initialise functions.
TClass *AJellyFishBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJellyFishBehaviour::CreateTObject() { return new AJellyFishBehaviour(); }
TObject *AJellyFishBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishBehaviour(); }

// Stand-in for a stripped inline function whose string is in this unit's
// .rodata before the constructor's float constants.
const TCHAR *AJellyFishBehaviour::UnkStripped() { return "centreway"; }

AJellyFishBehaviour::AJellyFishBehaviour()
{
    m_fNearDistance = 4.0f;
    m_fThinkDelay = 0.0f;
}

AJellyFishBehaviour::~AJellyFishBehaviour() {}

void AJellyFishBehaviour::InitialiseClass() {}
void AJellyFishBehaviour::DeinitialiseClass() {}

TClass AJellyFishBehaviour::ms_oClass("AJellyFishBehaviour", &AAIBehaviour::ms_oClass,
                                      AJellyFishBehaviour::CreateTObject,
                                      AJellyFishBehaviour::CreateTObjectInPlace,
                                      AJellyFishBehaviour::InitialiseClass,
                                      AJellyFishBehaviour::DeinitialiseClass, 0x10000,
                                      sizeof(AJellyFishBehaviour), 16);

void AJellyFishBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    AAIBehaviour::Tick(a_fDeltaTime);
}

void AJellyFishBehaviour::SelectSchedule()
{
    if (m_fThinkDelay > 0.0f)
        return;

    if (((AJellyFish *)m_pOwner)->ChooseDestination() == 1)
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AJellyFishSchedule>()->StartSchedule(0x2d);
    else
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AJellyFishSchedule>()->StartSchedule(1);
}

void AJellyFishBehaviour::OnScheduleFinished(TINT a_iUnk, void *a_pUnk)
{
    AAIBehaviour::OnScheduleFinished(a_iUnk, a_pUnk);
}

TINT AJellyFishBehaviour::IsTargetValid(ANTCharEntity *a_pEntity)
{
    TClass *pPlayer = &APlayerEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pPlayer))
        return 1;
    TClass *pFriend = &AFriendEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pFriend))
        return 1;
    TClass *pEnemy = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pEnemy)) {
        TClass *pPlankton = &APlankton::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pPlankton))
            return 1;
        return static_cast<AEnemy *>(a_pEntity)->m_iPossessed;
    }
    return 0;
}

void AJellyFishBehaviour::HandleMessage(TObject *, TINT a_iId, const TVector4 &)
{
    if (a_iId == 0x22) {
        if (((AJellyFish *)m_pOwner)->m_iFishState != 2)
            ((ANTWorldEntity *)m_pOwner)->FindComponent<AJellyFishSchedule>()->StartSchedule(0x2b);
    } else if (IsPlayerAttack(a_iId) != 0) {
        if (((ANTWorldEntity *)m_pOwner)->GetState() != 3)
            ((ANTWorldEntity *)m_pOwner)->FindComponent<AJellyFishSchedule>()->StartSchedule(4);
    }
}

// Stand-in for the stripped inline function that leaves -1.0f here.
TFLOAT AJellyFishBehaviour::UnkStrippedFloat() { return -1.0f; }

inline void AJellyFishBehaviour::SetSelectedEnemy(AAIEnemyNode *) {}

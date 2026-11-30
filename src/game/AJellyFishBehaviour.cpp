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

// A free function in game/Unk7F0768D4.cpp (r3 is an int).
TINT Unk7F0776EC(TINT a_iUnk) __asm__("fn_7F0776EC");

TDEFINE_CLASS(AJellyFishBehaviour, AAIBehaviour, 0x10000, 16);

// Stand-in for a stripped inline function whose string is in this unit's
// .rodata before the constructor's float constants.
const TCHAR *AJellyFishBehaviour::UnkStripped() { return "centreway"; }

AJellyFishBehaviour::AJellyFishBehaviour()
{
    m_fUnkCC = 4.0f;
    m_fUnk18 = 0.0f;
}

AJellyFishBehaviour::~AJellyFishBehaviour() {}

void AJellyFishBehaviour::Unk9(TFLOAT a_fDeltaTime)
{
    AAIBehaviour::Unk9(a_fDeltaTime);
}

void AJellyFishBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    AAIBehaviour::Unk7F1B7740(a_iUnk, a_pUnk);
}

void AJellyFishBehaviour::Unk7F1B7760()
{
    if (m_fUnk18 > 0.0f)
        return;

    if (((AJellyFish *)m_pUnk0C)->Unk7F0D4B14() == 1)
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AJellyFishSchedule>()->Unk7F1C1548(0x2d);
    else
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AJellyFishSchedule>()->Unk7F1C1548(1);
}

TINT AJellyFishBehaviour::Unk7F1B833C(ANTCharEntity *a_pEntity)
{
    TClass *pClass = &APlayerEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass))
        return 1;
    pClass = &AFriendEntity::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass))
        return 1;
    pClass = &AEnemy::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass)) {
        pClass = &APlankton::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pClass))
            return 1;
        return static_cast<AEnemy *>(a_pEntity)->m_iUnk2B4;
    }
    return 0;
}

void AJellyFishBehaviour::Unk7F1B88AC(TObject *, TINT a_iId, const TVector4 &)
{
    if (a_iId == 0x22) {
        if (((AJellyFish *)m_pUnk0C)->m_iUnk264 != 2)
            ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AJellyFishSchedule>()->Unk7F1C1548(0x2b);
    } else if (Unk7F0776EC(a_iId) != 0) {
        if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() != 3)
            ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AJellyFishSchedule>()->Unk7F1C1548(4);
    }
}

// Stand-in for the stripped inline function that leaves -1.0f here.
TFLOAT AJellyFishBehaviour::UnkStrippedFloat() { return -1.0f; }

inline void AJellyFishBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *) {}

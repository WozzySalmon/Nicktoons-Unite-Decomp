// Unit 0x7F0895D8-0x7F0899C0: a player component derived from ATargetMarkers
// (include/game/ATargetMarkers.h).

#include <new>
#include "toshi/TSkeleton.h"
#include "game/AInteractionMarkers.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/APropInteractable.h"
#include "game/APropValve.h"
#include "game/AAbilityPod.h"
#include "game/AFairy.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The 0x40-byte object slot 4 allocates (constructor AModelMarker::AModelMarker, in
// game/ACharacterVoice.cpp).
class AModelMarker {
public:
    AModelMarker(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("__12AModelMarkeriG9TPString8f");
    TUINT8 m_aUnk00[0x40];
};

// The "Interaction_gc" name (the static at 0x80126D34).
static TPString8Static s_strInteractionGc = "Interaction_gc";

AInteractionMarkers::AInteractionMarkers(ANTWorldEntity *a_pOwner)
    : ATargetMarkers(a_pOwner)
{
}

AInteractionMarkers::~AInteractionMarkers() {}

void *AInteractionMarkers::CreateMarker()
{
    return new AModelMarker(2, 1.0f, s_strInteractionGc.m_oString);
}

TINT AInteractionMarkers::RateTarget(ANTWorldEntity &a_rTarget)
{
    TClass *pInteractable = &APropInteractable::ms_oClass;
    if (a_rTarget.GetClass()->IsA(pInteractable))
        return (a_rTarget.CanInteract() && ((APropInteractable &)a_rTarget).CanBePickedUp() == 0) ? 2 : 0;
    TClass *pValve = &APropValve::ms_oClass;
    if (!a_rTarget.GetClass()->IsA(pValve)) {
        TClass *pAbilityPod = &AAbilityPod::ms_oClass;
        if (a_rTarget.GetClass()->IsA(pAbilityPod)) {
            if (a_rTarget.CanInteract()) {
                if (((AAbilityPod &)a_rTarget).IsForAnyPlayer() == 0)
                    return (((APlayerEntity *)GetOwner())->m_iPlayerIndex == ((AAbilityPod &)a_rTarget).m_iAbilityOwner) ? 2 : 1;
                return 2;
            }
        }
        TClass *pFairy = &AFairy::ms_oClass;
        if (a_rTarget.GetClass()->IsA(pFairy)) {
            // CONSTLOCAL: the function matches only with this constant in a local; the
            // name is a guess.
            const TFLOAT fRadiusSq = 0.75f * 0.75f;
            if (a_rTarget.CanInteract()) {
                TVector4 *pPosition = &a_rTarget.m_vTranslation;
                if (TVector4::DistanceSqXZ(GetOwner()->m_vTranslation, *pPosition) < fRadiusSq)
                    return 2;
            }
            return 0;
        }
        if (a_rTarget.CanInteract())
            return 2;
    }
    return 0;
}

// Unit 0x7F0895D8-0x7F0899C0: a player component derived from TUnk7F08861C
// (include/game/TUnk7F08861C.h).

#include <new>
#include "toshi/TSkeleton.h"
#include "game/TUnk7F0895D8.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/APropInteractable.h"
#include "game/APropValve.h"
#include "game/AAbilityPod.h"
#include "game/AFairy.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The 0x40-byte object slot 4 allocates (constructor fn_7F087768, in
// game/Unk7F0873E0.cpp).
class TUnk7F087768 {
public:
    TUnk7F087768(TINT a_iUnk, TFLOAT a_fUnk, TPString8 a_oName) __asm__("fn_7F087768");
    TUINT8 m_aUnk00[0x40];
};

// The "Interaction_gc" name (the static at 0x80126D34).
static TPString8Static s_strInteractionGc = "Interaction_gc";

TUnk7F0895D8::TUnk7F0895D8(ANTWorldEntity *a_pOwner)
    : TUnk7F08861C(a_pOwner)
{
}

TUnk7F0895D8::~TUnk7F0895D8() {}

void *TUnk7F0895D8::Unk4()
{
    return new TUnk7F087768(2, 1.0f, s_strInteractionGc.m_oString);
}

TINT TUnk7F0895D8::Unk10(ANTWorldEntity &a_rTarget)
{
    TClass *pInteractable = &APropInteractable::ms_oClass;
    if (a_rTarget.GetClass()->IsA(pInteractable)) {
        if (a_rTarget.Unk7F08469C()) {
            if (((APropInteractable &)a_rTarget).Unk88() == 0)
                return 2;
        }
        return 0;
    }
    TClass *pValve = &APropValve::ms_oClass;
    if (a_rTarget.GetClass()->IsA(pValve))
        return 0;
    TClass *pAbilityPod = &AAbilityPod::ms_oClass;
    if (a_rTarget.GetClass()->IsA(pAbilityPod)) {
        if (a_rTarget.Unk7F08469C()) {
            if (((AAbilityPod &)a_rTarget).Unk7F121038() == 0) {
                if (((APlayerEntity *)GetOwner())->m_pUnk318 != ((AAbilityPod &)a_rTarget).m_iUnk190)
                    return 1;
                return 2;
            }
            return 2;
        }
    }
    TClass *pFairy = &AFairy::ms_oClass;
    if (a_rTarget.GetClass()->IsA(pFairy)) {
        if (a_rTarget.Unk7F08469C()) {
            TVector4 *pPosition = &a_rTarget.m_vTranslation;
            ANTWorldEntity *pOwner = GetOwner();
            TFLOAT fDz = pOwner->m_vTranslation.z - pPosition->z;
            TFLOAT fDx = pOwner->m_vTranslation.x - pPosition->x;
            if (fDx * fDx + fDz * fDz < 0.5625f)
                return 2;
        }
        return 0;
    }
    if (a_rTarget.Unk7F08469C())
        return 2;
    return 0;
}

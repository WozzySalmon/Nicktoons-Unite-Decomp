// Unit 0x7F1A938C-0x7F1A9868 (was game/Unk7F1A938C.cpp):
// AGorillaBehaviour (include/game/AGorillaBehaviour.h).

#include <new>
#include "game/AAISchedule.h"
#include "game/AGorillaBehaviour.h"
#include "game/AGorillaSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk80195D48.h"

// A free helper in game/ANTCharEntity.cpp: true for ids in [0x3b, 0x64].
TBOOL Unk7F077700(TINT a_iType) __asm__("fn_7F077700");

TDEFINE_CLASS(AGorillaBehaviour, AAIBehaviour, 0x10000, 16);

AGorillaBehaviour::AGorillaBehaviour() {}

void AGorillaBehaviour::Unk7F1B7760()
{
    if (!(m_fUnk18 > 0.0f)) {
        Unk7F1B8028();
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(0);
    }
}

void AGorillaBehaviour::Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (Unk7F077700(a_iId) && a_iId != 0x37 && a_iId != 0x36) {
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AGorillaSchedule>()->Unk7F1C1548(0x88);
        TUnk80195D48::ms_pSingleton->Unk7F1D9870(m_pUnk0C);
    }
}

TBOOL AGorillaBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    // The order of the cases is the original's code layout: GCC gives the
    // last one its own copy of the call and merges the other four.
    switch (a_iArg2) {
    case 0xf:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(2, -1.0f);
        break;
    case 5:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);
        break;
    case 4:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);
        break;
    case 9:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(3, -1.0f);
        break;
    case 0x99:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x70, -1.0f);
        break;
    }
    return TTRUE;
}

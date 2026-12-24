// Unit 0x7F155894-0x7F155BD0 (was game/Unk7F155894.cpp): APropTriggerWaypoint
// (include/game/APropTriggerWaypoint.h).
#include <new>
// TRenderName.h's "[ERROR]" string follows "bad_alloc" in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "game/APropTriggerWaypoint.h"
#include "game/APlayerBehaviour.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(APropTriggerWaypoint, APropTrigger, 0x10000, 16);

void APropTriggerWaypoint::Unk7F0828CC(AEntityParams *a_pProperties)
{
    APropTrigger::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069ED8(m_szWaypoint, "Waypoint");
}

void APropTriggerWaypoint::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F153FCC(a_rObject)) {
        ANTWorldEntity *pWaypoint =
            ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), m_szWaypoint));
        static_cast<ANTWorldEntity &>(a_rObject).m_oComponents.GetBehaviour()->Unk7F1B9C04(pWaypoint);
    }
}

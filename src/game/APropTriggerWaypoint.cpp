// Unit 0x7F155894-0x7F155BD0 (was game/APropTriggerWaypoint.cpp): APropTriggerWaypoint
// (include/game/APropTriggerWaypoint.h).
#include <new>
// TRenderName.h's "[ERROR]" string follows "bad_alloc" in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TStringManager.h"
#include "game/APropTriggerWaypoint.h"
#include "game/APlayerBehaviour.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(APropTriggerWaypoint, APropTrigger, 0x10000, 16);

void APropTriggerWaypoint::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->GetString(m_szWaypoint, "Waypoint");
}

void APropTriggerWaypoint::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (AcceptsObject(a_rObject)) {
        ANTWorldEntity *pWaypoint =
            ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), m_szWaypoint));
        static_cast<ANTWorldEntity &>(a_rObject).m_oComponents.GetBehaviour()->SetPathNode(pWaypoint);
    }
}

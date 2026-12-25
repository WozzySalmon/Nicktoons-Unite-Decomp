// Unit 0x7F074A90-0x7F074BFC: AEntityComponentList, the list of an entity's
// components by type (include/game/AEntityComponentList.h). Its .rodata holds only
// "bad_alloc".

#include <new>
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/AAIBehaviour.h"
#include "game/AActorComponent.h"
#include "game/AMotorComponent.h"
#include "game/AEntityComponentList.h"

AEntityComponentList::AEntityComponentList()
{
    m_pMotor = TNULL;
    m_pBehaviour = TNULL;
    m_pMoveProbe = TNULL;
    m_pNavigator = TNULL;
    m_pSteer = TNULL;
    m_pActorComponent = TNULL;
}

void AEntityComponentList::AddComponent(TObject *a_pOwner)
{
    // Each slot is filled through a TObject reference (one function serves
    // all six types).
    if (!SetIfClass(&AMotorComponent::ms_oClass, a_pOwner, (TObject *&)m_pMotor) &&
        !SetIfClass(&AAIBehaviour::ms_oClass, a_pOwner, (TObject *&)m_pBehaviour) &&
        !SetIfClass(&AAIMoveProbe::ms_oClass, a_pOwner, (TObject *&)m_pMoveProbe) &&
        !SetIfClass(&AAINavigator::ms_oClass, a_pOwner, (TObject *&)m_pNavigator) &&
        !SetIfClass(&AAISteer::ms_oClass, a_pOwner, (TObject *&)m_pSteer)) {
        SetIfClass(&AActorComponent::ms_oClass, a_pOwner, (TObject *&)m_pActorComponent);
    }
}

TBOOL AEntityComponentList::SetIfClass(const TClass *a_pClass, TObject *a_pOwner, TObject *&a_rpOut)
{
    if (a_pOwner->GetClass()->IsA(a_pClass)) {
        a_rpOut = a_pOwner;
        return TTRUE;
    }
    return TFALSE;
}

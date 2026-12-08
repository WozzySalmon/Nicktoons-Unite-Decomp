// Unit 0x7F074A90-0x7F074BFC: TUnk7F074AC0, the list of an entity's
// components by type (include/game/TUnk7F074AB4.h). Its .rodata holds only
// "bad_alloc".

#include <new>
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/AAIBehaviour.h"
#include "game/AActorComponent.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F074AB4.h"

TUnk7F074AC0::TUnk7F074AC0()
{
    m_pMotor = TNULL;
    m_pBehaviour = TNULL;
    m_pMoveProbe = TNULL;
    m_pNavigator = TNULL;
    m_pSteer = TNULL;
    m_pUnk14 = TNULL;
}

void TUnk7F074AC0::Unk7F074AB4(TObject *a_pOwner)
{
    // Each slot is filled through a TObject reference (one function serves
    // all six types).
    if (!Unk7F074B94(&AMotorComponent::ms_oClass, a_pOwner, (TObject *&)m_pMotor) &&
        !Unk7F074B94(&AAIBehaviour::ms_oClass, a_pOwner, (TObject *&)m_pBehaviour) &&
        !Unk7F074B94(&AAIMoveProbe::ms_oClass, a_pOwner, (TObject *&)m_pMoveProbe) &&
        !Unk7F074B94(&AAINavigator::ms_oClass, a_pOwner, (TObject *&)m_pNavigator) &&
        !Unk7F074B94(&AAISteer::ms_oClass, a_pOwner, (TObject *&)m_pSteer)) {
        Unk7F074B94(&AActorComponent::ms_oClass, a_pOwner, (TObject *&)m_pUnk14);
    }
}

TBOOL TUnk7F074AC0::Unk7F074B94(const TClass *a_pClass, TObject *a_pOwner, TObject *&a_rpOut)
{
    if (a_pOwner->GetClass()->IsA(a_pClass)) {
        a_rpOut = a_pOwner;
        return TTRUE;
    }
    return TFALSE;
}

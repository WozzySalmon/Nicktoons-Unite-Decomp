#include <new>
#include "game/AGUIMenu.h"
#include "game/ANTWorldEntity.h"
#include "game/AGndMotorComponent.h"
#include "toshi/TMatrix44.h"
#include "game/AActorComponent.h"

TDEFINE_CLASS(AActorComponent, ANTEntityComponent, 0x10000, 16);

AActorComponent::AActorComponent()
{
    m_iTurning = 0;
    m_fTurnTime = 0.0f;
    m_fTurnAngle = 0.0f;
    m_fTurnDuration = 0.0f;
    m_iMoving = 0;
}

AActorComponent::~AActorComponent()
{
}

void AActorComponent::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iTurning) {
        m_fTurnTime += a_fDeltaTime;
        TMatrix44 oTransform = ((ANTWorldEntity *)m_pOwner)->GetTransform();
        oTransform.RotateY2((m_fTurnAngle * 0.017453294f / m_fTurnDuration) * a_fDeltaTime);
        ((ANTWorldEntity *)m_pOwner)->SetMatrix(oTransform);
        ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->SetFacing(oTransform.AsBasisVector4(BASISVECTOR_FORWARD));
        if (m_fTurnTime >= m_fTurnDuration)
            m_iTurning = 0;
    }
    if (m_iMoving) {
        if (m_iWalk)
            ((ANTWorldEntity *)m_pOwner)->SetState(0, -1.0f);
        else
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);

        ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
        TVector2 oDelta = TVector2(m_vMoveTarget.x, m_vMoveTarget.z) -
                          TVector2(pOwner->m_vTranslation.x, pOwner->m_vTranslation.z);
        if (oDelta.MagnitudeSq() < 0.040000003f) {
            pOwner->SetState(2, -1.0f);
            ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->StopImmediate();
            m_iMoving = 0;
            return;
        }
        oDelta.Normalize();
        oDelta.Multiply(1000000000.0f);
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGndMotorComponent>()->SetStick(oDelta, a_fDeltaTime);
    }
}

// Inline: GCC emits them after the static initialiser.
inline void AActorComponent::StartMove(TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TINT a_iWalk)
{
    m_vMoveTarget.Set(a_fUnk1, a_fUnk2, a_fUnk3, 1.0f);
    m_iWalk = a_iWalk;
    m_iMoving = 1;
}

inline void AActorComponent::StartTurn(TFLOAT a_fTurnAngle, TFLOAT a_fTurnDuration)
{
    m_fTurnAngle = a_fTurnAngle;
    m_fTurnDuration = a_fTurnDuration;
    m_fTurnTime = 0.0f;
    m_iTurning = 1;
}

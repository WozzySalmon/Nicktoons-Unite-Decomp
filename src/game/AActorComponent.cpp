#include <new>
#include "game/AGUIMenu.h"
#include "game/ANTWorldEntity.h"
#include "game/AGndMotorComponent.h"
#include "toshi/TMatrix44.h"
#include "game/AActorComponent.h"

TDEFINE_CLASS(AActorComponent, ANTEntityComponent, 0x10000, 16);

AActorComponent::AActorComponent()
{
    m_iUnk18 = 0;
    m_fUnk1C = 0.0f;
    m_fUnk20 = 0.0f;
    m_fUnk24 = 0.0f;
    m_iUnk44 = 0;
}

AActorComponent::~AActorComponent()
{
}

void AActorComponent::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk18) {
        m_fUnk1C += a_fDeltaTime;
        TMatrix44 oTransform = ((ANTWorldEntity *)m_pOwner)->GetTransform();
        oTransform.RotateY2((m_fUnk20 * 0.017453294f / m_fUnk24) * a_fDeltaTime);
        ((ANTWorldEntity *)m_pOwner)->SetMatrix(oTransform);
        ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->SetFacing(oTransform.AsBasisVector4(BASISVECTOR_FORWARD));
        if (m_fUnk1C >= m_fUnk24)
            m_iUnk18 = 0;
    }
    if (m_iUnk44) {
        if (m_iUnk40)
            ((ANTWorldEntity *)m_pOwner)->SetState(0, -1.0f);
        else
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);

        ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
        TVector2 oDelta = TVector2(m_vUnk30.x, m_vUnk30.z) -
                          TVector2(pOwner->m_vTranslation.x, pOwner->m_vTranslation.z);
        if (oDelta.MagnitudeSq() < 0.040000003f) {
            pOwner->SetState(2, -1.0f);
            ((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor->StopImmediate();
            m_iUnk44 = 0;
            return;
        }
        oDelta.Normalize();
        oDelta.Multiply(1000000000.0f);
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGndMotorComponent>()->SetStick(oDelta, a_fDeltaTime);
    }
}

// Inline: GCC emits them after the static initialiser.
inline void AActorComponent::StartMove(TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TINT a_iUnk)
{
    m_vUnk30.Set(a_fUnk1, a_fUnk2, a_fUnk3, 1.0f);
    m_iUnk40 = a_iUnk;
    m_iUnk44 = 1;
}

inline void AActorComponent::StartTurn(TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_fUnk20 = a_fUnk1;
    m_fUnk24 = a_fUnk2;
    m_fUnk1C = 0.0f;
    m_iUnk18 = 1;
}

#include <new>
#include "game/TUnk7F20EFA4.h"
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

void AActorComponent::Unk9(TFLOAT a_fDeltaTime)
{
    if (m_iUnk18) {
        m_fUnk1C += a_fDeltaTime;
        TMatrix44 oTransform = ((ANTWorldEntity *)m_pUnk0C)->Unk7F083F24();
        oTransform.Unk7F2932B8((m_fUnk20 * 0.017453294f / m_fUnk24) * a_fDeltaTime);
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F083FF4(oTransform);
        ((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk25(oTransform.AsBasisVector4(BASISVECTOR_FORWARD));
        if (!(m_fUnk1C < m_fUnk24))
            m_iUnk18 = 0;
    }
    if (m_iUnk44) {
        if (m_iUnk40)
            ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0, -1.0f);
        else
            ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);

        ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
        TVector2 oDelta = TVector2(m_vUnk30.x, m_vUnk30.z) -
                          TVector2(pOwner->m_vTranslation.x, pOwner->m_vTranslation.z);
        if (!(oDelta.MagnitudeSq() >= 0.040000003f)) {
            pOwner->Unk7F084810(2, -1.0f);
            ((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk26();
            m_iUnk44 = 0;
            return;
        }
        oDelta.Normalize();
        oDelta.Multiply(1000000000.0f);
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AGndMotorComponent>()->Unk7F0BB14C(oDelta, a_fDeltaTime);
    }
}

// Inline: GCC emits them after the static initialiser.
inline void AActorComponent::Unk11(TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TINT a_iUnk)
{
    m_vUnk30.Set(a_fUnk1, a_fUnk2, a_fUnk3, 1.0f);
    m_iUnk40 = a_iUnk;
    m_iUnk44 = 1;
}

inline void AActorComponent::Unk12(TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_fUnk20 = a_fUnk1;
    m_fUnk24 = a_fUnk2;
    m_fUnk1C = 0.0f;
    m_iUnk18 = 1;
}

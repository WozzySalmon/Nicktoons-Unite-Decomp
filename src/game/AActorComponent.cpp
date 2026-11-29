#include <new>
#include "game/ANTWorldEntity.h"
#include "game/AGndMotorComponent.h"
#include "game/TUnk7F083F24.h"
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

void Unk7F2932B8(TUnk7F083F24 *a_pTransform, TFLOAT a_fAngle) __asm__("fn_7F2932B8");

void AActorComponent::Unk9(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    if (m_iUnk18) {
        m_fUnk1C += a_fDeltaTime;
        TUnk7F083F24 oTransform;
        oTransform.Unk7F083F24(pOwner);
        Unk7F2932B8(&oTransform, (m_fUnk20 * 0.017453294f / m_fUnk24) * a_fDeltaTime);

        pOwner->Unk7F083FF4(&oTransform);
        pOwner->m_pMotor->Unk25(*(const TVector4 *)&oTransform.m_aUnk[0x20]);

        if (!(m_fUnk1C < m_fUnk24))
            m_iUnk18 = 0;
    }
    if (m_iUnk44) {
        if (m_iUnk40)
            pOwner->Unk7F084810(0, -1.0f);
        else
            pOwner->Unk7F084810(1, -1.0f);

        TFLOAT fTargetX = m_vUnk30.x;
        TFLOAT fTargetY = m_vUnk30.z;
        TFLOAT fPosX = pOwner->m_vTranslation.x;
        TFLOAT fPosY = pOwner->m_vTranslation.z;
        TVector2 oDelta(fTargetX - fPosX, fTargetY - fPosY);
        TFLOAT fDistanceSq = oDelta.y * oDelta.y + oDelta.x * oDelta.x;
        if (fDistanceSq >= 0.040000003f) {
            pOwner->Unk7F084810(2, -1.0f);
            pOwner->m_pMotor->Unk26();
            m_iUnk44 = 0;
            return;
        }
        oDelta.Normalize();
        oDelta.x *= 1000000000.0f;
        oDelta.y *= 1000000000.0f;

        T2GenericSList::Node *pNode = pOwner->m_oRoot.Next();
        T2GenericSList::Node *pEnd = &pOwner->m_oRoot;
        AGndMotorComponent *pFound = TNULL;
        while (pNode != pEnd) {
            pFound = (AGndMotorComponent *)((TUINT8 *)pNode - 4);
            if (pFound->GetClass()->IsA(&AGndMotorComponent::ms_oClass))
                break;
            pNode = pNode->Next();
        }
        pFound->Unk7F0BB14C(oDelta);
    }
}

// Inline: GCC emits them after the static initialiser.
inline void AActorComponent::Unk11(TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TINT a_iUnk)
{
    m_vUnk30.Set(a_fUnk1, a_fUnk2, a_fUnk3, 1.0f);
    m_iUnk40 = a_iUnk;
    m_iUnk44 = 1;
}

inline void AActorComponent::Unk12(TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3)
{
    m_fUnk20 = a_fUnk1;
    m_fUnk24 = a_fUnk2;
    m_fUnk1C = 0.0f;
    m_iUnk18 = 1;
}

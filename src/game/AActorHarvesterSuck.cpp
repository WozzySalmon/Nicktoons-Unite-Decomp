// Unit 0x7F1A01E8-0x7F1A06D4 (was game/Unk7F1A01E8.cpp):
// AActorHarvesterSuck (include/game/AActorHarvesterSuck.h).

#include <new>
#include "game/AActorHarvesterSuck.h"
#include "toshi/TVector4.h"

TDEFINE_CLASS(AActorHarvesterSuck, AActor, 0x10000, 16);

AActorHarvesterSuck::AActorHarvesterSuck()
{
}

AActorHarvesterSuck::~AActorHarvesterSuck()
{
}

void AActorHarvesterSuck::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TUnk7F1E5474 *pUnk = &m_oUnk170;
    if (m_oUnk170.m_iUnk00 != 0) {
        TVector4 vDir = Unk7F084050();
        vDir.y = 0.0f;
        vDir.NormaliseXZ();
        TVector4 vPos = m_vTranslation;
        vPos.y += 1.0f;
        TVector4 vScaled = vDir * -2.0f;
        TVector4 vTarget = vPos + vScaled;
        pUnk->Unk7F1E5BF8(&m_vTranslation, &vDir, vTarget, a_fDeltaTime);
    }
    AActor::Unk7F082B5C(a_fDeltaTime);
}

void AActorHarvesterSuck::Unk7F08461C(TINT a_iUnk)
{
    if (a_iUnk != 0) {
        TVector4 vDir = Unk7F084050();
        TUnk7F1E5474 *pUnk = &m_oUnk170;
        vDir.y = 0.0f;
        vDir.NormaliseXZ();
        TVector4 vPos = m_vTranslation;
        vPos.y += 1.0f;
        TVector4 vScaled = vDir * -2.0f;
        TVector4 vTarget = vPos + vScaled;
        pUnk->Unk7F1E59D8(&m_vTranslation, &vDir, vTarget);
        pUnk->Unk7F1E5AF8();
    } else {
        m_oUnk170.Unk7F1E5AB0();
    }
}

void AActorHarvesterSuck::Unk7F083C50()
{
    m_oUnk170.Unk7F1E5CEC();
}

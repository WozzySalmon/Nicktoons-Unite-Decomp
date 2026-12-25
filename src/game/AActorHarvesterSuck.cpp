// Unit 0x7F1A01E8-0x7F1A06D4 (was game/AActorHarvesterSuck.cpp):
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

void AActorHarvesterSuck::Tick(TFLOAT a_fDeltaTime)
{
    APopperVacuum *pUnk = &m_oVacuum;
    if (m_oVacuum.m_iRunning != 0) {
        TVector4 vDir = GetFacing();
        vDir.y = 0.0f;
        vDir.NormaliseXZ();
        TVector4 vPos = GetTranslation();
        vPos.y += 1.0f;
        TVector4 vTarget = vPos + vDir * -2.0f;
        pUnk->Update(a_fDeltaTime, &m_vTranslation, &vDir, vTarget);
    }
    AActor::Tick(a_fDeltaTime);
}

void AActorHarvesterSuck::SetVisible(TINT a_iVisible)
{
    if (a_iVisible != 0) {
        TVector4 vDir = GetFacing();
        APopperVacuum *pUnk = &m_oVacuum;
        vDir.y = 0.0f;
        vDir.NormaliseXZ();
        TVector4 vPos = GetTranslation();
        vPos.y += 1.0f;
        TVector4 vTarget = vPos + vDir * -2.0f;
        pUnk->Start(&m_vTranslation, &vDir, vTarget);
        pUnk->Grow();
    } else {
        m_oVacuum.Hide();
    }
}

void AActorHarvesterSuck::PreRenderUpdate()
{
    m_oVacuum.UpdateBillboards();
}

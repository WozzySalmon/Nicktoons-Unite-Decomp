// Unit 0x7F141A64-0x7F142168: APropDoorElectric
// (include/game/APropDoorElectric.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/AModelManager.h"
#include "game/APropDoorElectric.h"

TDEFINE_CLASS(APropDoorElectric, AWorldPropStatic, 0x10000, 16);

const TFLOAT APropDoorElectric::ms_afBeamOffsets[3] = {-0.8f, -2.4f, -3.8f};

APropDoorElectric::APropDoorElectric()
{
    m_iSwitchedOff = 0;

    for (TINT i = 0; i < 3; i++)
        m_aBeams[i].CreateBeam(i);
}

APropDoorElectric::~APropDoorElectric()
{
}

void APropDoorElectric::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iSwitchedOff == 0)
        SwitchOff();
}

void APropDoorElectric::SwitchOff()
{
    m_iSwitchedOff = 1;

    if (m_pCollision)
        delete m_pCollision;
    m_pCollision = TNULL;

    for (TINT i = 0; i < 3; i++) {
        m_aBeams[i].HideBeam();
        TVector4 v = TVector4::VEC_ZERO;
        m_aBeams[i].GetBeamPosition(v);
        ASoundManager::ms_pSingleton->PlayCue3D(0xA9, v.AsVector3(), -1.0f);
    }
}

TSTRIPPED TFLOAT APropDoorElectric::UnkStripped() { return -1.0f; }

void APropDoorElectric::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntity::ProcessParams(a_pProperties);
    ATriggerUtil *pBase = static_cast<ATriggerUtil *>(this);
    pBase->ATriggerUtil::ProcessParams(a_pProperties);
}

void APropDoorElectric::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropStatic::SetMatrix(a_rcTransform);

    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oMatrix = a_rcTransform;
        oMatrix.GetTranslation().y += ms_afBeamOffsets[i];
        m_aBeams[i].SetBeamMatrix(oMatrix);
    }

    TVector4 v = ms_vUnk;
    TMatrix44::RotateVector(v, a_rcTransform, v);
    v.x = TMath::Abs(v.x);
    v.y = TMath::Abs(v.y);
    v.z = TMath::Abs(v.z);

    SetHalfSize(v);
    UpdateRadius();
    m_pCollision->m_vHalfSize = v;
}

void APropDoorElectric::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropStatic::SetPosition(a_rcPosition);

    for (TINT i = 0; i < 3; i++) {
        TVector4 v = a_rcPosition;
        v.y += ms_afBeamOffsets[i];
        m_aBeams[i].SetBeamPosition(v);
    }
}

void APropDoorElectric::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropStatic::Tick(a_fDeltaTime);

    if (m_ucEntityBits & 0x10) {
        for (TINT i = 0; i < 3; i++)
            m_aBeams[i].UpdateBeam(a_fDeltaTime);
    }
}

void APropDoorElectric::UpdateVisibility(void *a_pPlanes, TINT a_iCount)
{
    ANTWorldEntityStaticMesh::UpdateVisibility(a_pPlanes, a_iCount);

    if (m_iSwitchedOff == 0 && (m_ucEntityBits & 0x10)) {
        for (TINT i = 0; i < 3; i++)
            m_aBeams[i].UpdateBeamBillboard();
    }
}

const TVector4 APropDoorElectric::ms_vUnk(2.05178f, 2.7158f, 0.555995f, 1.0f);

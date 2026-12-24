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
#include "game/TUnk7F05EF50.h"
#include "game/APropDoorElectric.h"

TDEFINE_CLASS(APropDoorElectric, AWorldPropStatic, 0x10000, 16);

const TFLOAT APropDoorElectric::ms_afBeamOffsets[3] = {-0.8f, -2.4f, -3.8f};

APropDoorElectric::APropDoorElectric()
{
    m_iUnk1AC = 0;

    for (TINT i = 0; i < 3; i++)
        m_aUnk110[i].Unk7F141738(i);
}

APropDoorElectric::~APropDoorElectric()
{
}

void APropDoorElectric::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk1AC == 0)
        Unk7F141C54();
}

void APropDoorElectric::Unk7F141C54()
{
    m_iUnk1AC = 1;

    if (m_pUnk20)
        delete m_pUnk20;
    m_pUnk20 = TNULL;

    for (TINT i = 0; i < 3; i++) {
        m_aUnk110[i].Unk7F141A3C();
        TVector4 v = TVector4::VEC_ZERO;
        m_aUnk110[i].Unk7F141918(v);
        ASoundManager::ms_pSingleton->Unk7F03CE84(0xA9, v.AsVector3(), -1.0f);
    }
}

TSTRIPPED TFLOAT APropDoorElectric::UnkStripped() { return -1.0f; }

void APropDoorElectric::Unk7F0828CC(AEntityParams *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    ATriggerUtil *pBase = static_cast<ATriggerUtil *>(this);
    pBase->ATriggerUtil::Unk7F0828CC(a_pProperties);
}

void APropDoorElectric::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropStatic::Unk7F083FF4(a_rcTransform);

    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oMatrix = a_rcTransform;
        oMatrix.GetTranslation().y += ms_afBeamOffsets[i];
        m_aUnk110[i].Unk7F141884(oMatrix);
    }

    TVector4 v = ms_vUnk;
    TMatrix44::RotateVector(v, a_rcTransform, v);
    v.x = TMath::Abs(v.x);
    v.y = TMath::Abs(v.y);
    v.z = TMath::Abs(v.z);

    Unk7F082B04(v);
    Unk7F0827A0();
    m_pUnk20->m_vUnk20 = v;
}

void APropDoorElectric::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropStatic::Unk7F084118(a_rcPosition);

    for (TINT i = 0; i < 3; i++) {
        TVector4 v = a_rcPosition;
        v.y += ms_afBeamOffsets[i];
        m_aUnk110[i].Unk7F1418F4(v);
    }
}

void APropDoorElectric::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropStatic::Unk7F082B5C(a_fDeltaTime);

    if (m_ucUnkB8 & 0x10) {
        for (TINT i = 0; i < 3; i++)
            m_aUnk110[i].Unk7F14193C(a_fDeltaTime);
    }
}

void APropDoorElectric::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    ANTWorldEntityStaticMesh::Unk7F083414(a_pUnk, a_iCount);

    if (m_iUnk1AC == 0 && (m_ucUnkB8 & 0x10)) {
        for (TINT i = 0; i < 3; i++)
            m_aUnk110[i].Unk7F141A18();
    }
}

const TVector4 APropDoorElectric::ms_vUnk(2.05178f, 2.7158f, 0.555995f, 1.0f);

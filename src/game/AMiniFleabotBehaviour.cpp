// Unit 0x7F0FDE58-0x7F0FE490 (to be game/AMiniFleabotBehaviour.cpp):
// AMiniFleabotBehaviour (include/game/AMiniFleabotBehaviour.h).

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and the slot-14 floats.
#include "toshi/TRenderName.h"
#include "game/AMiniFleabotBehaviour.h"
#include "game/AMiniFleabotSchedule.h"
#include "game/AMiniFleabot.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk80195B58.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F1C2928.h"

TClass *AMiniFleabotBehaviour::GetClass() const { return &ms_oClass; }
TObject *AMiniFleabotBehaviour::CreateTObject() { return new AMiniFleabotBehaviour(); }
TObject *AMiniFleabotBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AMiniFleabotBehaviour(); }

AMiniFleabotBehaviour::AMiniFleabotBehaviour() : m_iUnk120(0) {}

AMiniFleabotBehaviour::~AMiniFleabotBehaviour() {}

void AMiniFleabotBehaviour::InitialiseClass() { g_oUnk801294E0.Unk7F1C296C(); }

void AMiniFleabotBehaviour::DeinitialiseClass() { g_oUnk801294E0.Unk7F1C29DC(); }

void AMiniFleabotBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget)
{
    if (m_pUnkC4 != TNULL)
        g_oUnk801294E0.Unk7F1C2D34(m_pUnkC4->m_pUnk08);
    if (a_pTarget != TNULL)
        g_oUnk801294E0.Unk7F1C2C54(a_pTarget->m_pUnk08);
    m_pUnkC4 = a_pTarget;
}

void AMiniFleabotBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    AEnemyBehaviour::Unk7F1B7740(a_iUnk, a_pUnk);
}

void AMiniFleabotBehaviour::Unk7F1B7760()
{
    if (m_fUnk18 > 0.0f)
        return;

    if (!((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15()) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() == 0x83)
        return;

    Unk7F1B8028();
    TINT iSchedule;
    if (Unk7F1B9338() != TNULL) {
        TINT bTarget = 0;
        if (m_pUnkC4 != TNULL)
            bTarget = (m_pUnkC4->m_fUnk0C == 0.0f);
        if (bTarget == 0) {
            iSchedule = 1;
        } else if (m_iUnk120 == 1) {
            m_iUnk120 = 0;
            iSchedule = 0x63;
        } else {
            TVector4 oPos;
            Unk7F1B7F84(&oPos);
            TFLOAT fDistance = TVector4::DistanceXZ(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation, oPos);
            TVector4 vDeltaXZ = oPos - ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
            vDeltaXZ.NormaliseXZ();
            TVector4 vForward = ((ANTWorldEntity *)m_pUnk0C)->Unk7F084050();
            TVector4 vForwardXZ = vForward;
            vForwardXZ.NormaliseXZ();
            TFLOAT fAngle = vForwardXZ.GetAngleBetweenVector(vDeltaXZ);
            TUnk80195B58Data *pData = g_pUnk80195B58->m_pUnk4;
            if (fDistance >= pData->m_fUnk8)
                iSchedule = 0x64;
            else if (fDistance < pData->m_fUnk4)
                iSchedule = 0x64;
            else if (!(fAngle <= 0.3f * lbl_801984C8))
                iSchedule = 0x64;
            else
                iSchedule = 0x63;
        }
    } else {
        iSchedule = 1;
    }
    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AMiniFleabotSchedule>()->Unk7F1C1548(iSchedule);
}

TFLOAT AMiniFleabotBehaviour::Unk7F1B9C14()
{
    return g_pUnk80195B58->m_pUnk4->m_fUnk0;
}

void AMiniFleabotBehaviour::Unk7F0C2F40()
{
    AEnemyBehaviour::Unk7F0C2F40();
    ((AMiniFleabot *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk404 = 1;
}

TFLOAT AMiniFleabotBehaviour::StrippedNegOne() { return -1.0f; }

TClass AMiniFleabotBehaviour::ms_oClass("AMiniFleabotBehaviour", &AEnemyBehaviour::ms_oClass,
                                        AMiniFleabotBehaviour::CreateTObject,
                                        AMiniFleabotBehaviour::CreateTObjectInPlace,
                                        AMiniFleabotBehaviour::InitialiseClass,
                                        AMiniFleabotBehaviour::DeinitialiseClass, 0x10000,
                                        sizeof(AMiniFleabotBehaviour), 16);

TUnk7F1C2928 g_oUnk801294E0;

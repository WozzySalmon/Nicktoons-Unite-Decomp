// Unit 0x7F0DE2B8-0x7F0DEA30: AGhostPirateBehaviour.
// The ghost enemy's AI behaviour: it watches the entity's movement state,
// keeps the schedules in the entity's component list informed, and picks the
// closest player to visit.

#include <new>
// The original's .rodata has these two headers' strings after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AGhostSchedule.h"
#include "game/AMotorComponent.h"
#include "game/APlayerEntity.h"
#include "game/AGhost.h"
#include "game/TUnk7F0DE3C8.h"
#include "game/TUnk80195B28.h"
#include "game/TUnk80195B34.h"
#include "game/TUnk7F0AEBDCNode.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

extern TFLOAT lbl_801984EC __asm__("lbl_801984EC");

TDEFINE_CLASS(AGhostPirateBehaviour, AGhostBehaviour, 0x10000, 16);

AGhostPirateBehaviour::AGhostPirateBehaviour() {}

void AGhostPirateBehaviour::Unk7F1B7740(TINT a_iUnk, void *)
{
    if (a_iUnk != 0x3A)
        return;

    ((TUnk7F0DE3C8 *)m_pUnk0C)->m_fUnk15C = TUnk80195B28::ms_pSingleton->m_pUnk0->m_fUnk8;
    TUnk7F0DE3C8 *pEntity = (TUnk7F0DE3C8 *)m_pUnk0C;
    pEntity->m_oComponents.m_pMotor->Unk13(pEntity->m_fUnk15C * pEntity->m_fUnk160 + pEntity->m_fUnk15C);
}

void AGhostPirateBehaviour::Unk7F1B7760()
{
    TINT iSchedule;

    if (m_fUnk18 > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() == 0x83)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15() == 0) {
        m_fUnk18 = 0.2f;
        return;
    }

    if (((TUnk7F0DE3C8 *)m_pUnk0C)->m_iUnk420 == 1) {
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AGhostSchedule>()->Unk7F1C1548(0x17);
        return;
    }

    Unk7F1B8028();
    iSchedule = 1;
    if (Unk7F1B9338() != 0 && m_pUnkC4 && m_pUnkC4->m_fUnk0C == 0.0f) {
        ((TUnk7F0DE3C8 *)m_pUnk0C)->Unk7F0803DC(0xF);
        iSchedule = 0x3A;
    }
    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AGhostSchedule>()->Unk7F1C1548(iSchedule);
}

TBOOL AGhostPirateBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x56:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x38, -1.0f);
        break;
    case 0x57:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x39, -1.0f);
        break;
    case 0x58:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x3A, -1.0f);
        break;
    case 0x59:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x3B, -1.0f);
        break;
    case 0x5A:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x20, -1.0f);
        break;
    case 0x2A:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1, -1.0f);
        break;
    case 0x10:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1E, -1.0f);
        break;
    default:
        return AGhostBehaviour::Unk7F1B9C20(a_iArg1, a_iArg2);
    }
    return 1;
}

// A -1.0f follows the slot-33 switch's constant in the original's .rodata;
// it belongs to a function the linker removed (TSTRIPPED).
TFLOAT AGhostPirateBehaviour::UnkStripped() { return -1.0f; }

TBOOL AGhostPirateBehaviour::Unk7F0C227C(TFLOAT *a_pfUnk1, TFLOAT *a_pfUnk2, TFLOAT *a_pfUnk3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((TUnk7F0DE3C8 *)m_pUnk0C)->m_iUnk174;
    if (a_iUnk == 0xF) {
        *a_pfUnk1 = TUnk80195B34::ms_pSingleton->m_fUnk24;
        *a_pfUnk2 = TUnk80195B34::ms_pSingleton->m_fUnk28;
        *a_pfUnk3 = TUnk80195B34::ms_pSingleton->m_fUnk20;
        return 1;
    }
    return AGhostBehaviour::Unk7F0C227C(a_pfUnk1, a_pfUnk2, a_pfUnk3, -1);
}

void AGhostPirateBehaviour::Unk7F0DE7F8()
{
    // The players list at 0x24, as ADannyBehaviour's slot 22 reads it.
    T2DList<TUnk7F0AEBDCNode> *pList = (T2DList<TUnk7F0AEBDCNode> *)&m_pUnk24;
    TUnk7F0AEBDCNode *pBest = TNULL;
    TFLOAT fBest = lbl_801984EC;
    T2DList<TUnk7F0AEBDCNode>::Iterator end = pList->End();
    T2DList<TUnk7F0AEBDCNode>::Iterator it = pList->Begin();
    while (it != end) {
        TUnk7F0AEBDCNode *pNode = (TUnk7F0AEBDCNode *)it.m_pNode;
        if ((TINT)pNode->m_pUnk08 != ((ANTWorldEntity *)m_pUnk0C)->Unk7F083358()) {
            TFLOAT fDistance = TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation, pNode->m_pUnk08->m_vTranslation);
            if (!(fDistance >= fBest)) {
                pBest = pNode;
                fBest = fDistance;
            }
        }
        it++;
    }

    if (pBest)
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084664();
}

// Inline: emitted after the static initialiser.
inline TFLOAT AGhostPirateBehaviour::Unk7F1B9C14()
{
    return TUnk80195B28::ms_pSingleton->m_pUnk0->m_fUnkC;
}

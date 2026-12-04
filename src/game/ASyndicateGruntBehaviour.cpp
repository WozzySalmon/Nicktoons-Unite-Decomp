// Unit 0x7F0CB0C8-0x7F0CC254: ASyndicateGruntBehaviour.
// The syndicate grunt's AI behaviour: it picks the next schedule from the
// owner's state and the current target, and answers the grunt schedule's
// flee query with a point offset towards that target.
// ANTEntityComponent::m_pUnk0C points at the owner's ANTCharEntity base, 0x10
// into AEnemy; the owner adjust below is the only byte cast needed.

#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..."
// between "bad_alloc" and the constructor's floats (its "" hides in the
// padding), so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "game/ASyndicateGruntBehaviour.h"
#include "game/AEnemyBehaviour.h"
#include "game/ARandom.h"
#include "game/ANTWorldEntity.h"
#include "game/ASyndicateGrunt.h"
#include "game/ASyndicateGruntSchedule.h"
#include "game/TUnk7F0AEBDCNode.h"
#include "game/TUnk7F1C2928.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195B7C.h"
#include "toshi/T2DList.h"


TClass *ASyndicateGruntBehaviour::GetClass() const { return &ms_oClass; }
TObject *ASyndicateGruntBehaviour::CreateTObject() { return new ASyndicateGruntBehaviour(); }
TObject *ASyndicateGruntBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASyndicateGruntBehaviour(); }

ASyndicateGruntBehaviour::ASyndicateGruntBehaviour()
{
    m_fUnkCC = 4.0f;
    m_fUnk18 = 0.0f;
    m_iUnk120 = 0;
}

ASyndicateGruntBehaviour::~ASyndicateGruntBehaviour() {}

void ASyndicateGruntBehaviour::InitialiseClass()
{
    g_oUnk80128060.Unk7F1C296C();
}

void ASyndicateGruntBehaviour::DeinitialiseClass()
{
    g_oUnk80128060.Unk7F1C29DC();
}

void ASyndicateGruntBehaviour::Unk7F1B7760()
{
    ANTWorldEntity *pEntity;
    if (m_fUnk18 > 0.0f)
        return;
    pEntity = (ANTWorldEntity *)m_pUnk0C;
    if (pEntity->Unk7F084608() == 0) {
        Unk7F0CBF30();
        m_fUnk18 = 0.2f;
        return;
    }
    if (pEntity->Unk7F084624() == 0x83)
        return;
    if (static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk40C == 1) {
        Unk7F0CB4E8();
        return;
    }

    TINT iSchedule = -1;
    Unk7F1B8028();
    if (Unk7F1B9338() != 0 && m_pUnkC4 && m_pUnkC4->m_fUnk0C == 0.0f) {
        TINT iResult = Unk7F0CBE38(Unk7F0C3568());
        if (Unk7F0CBCB0((ANTCharEntity *)Unk7F1B9338()) == 0) {
            switch (iResult) {
            case 7:
                iSchedule = 0x24;
                Unk7F0CBCD8((ANTCharEntity *)Unk7F1B9338(), 1);
                break;
            case 6:
                iSchedule = 0x25;
                break;
            }
        }
        if (iSchedule == -1) {
            iSchedule = 0xE;
            if (!Unk7F0C1960(1.0f, TNULL))
                iSchedule = 0xD;
        }
    } else {
        iSchedule = 0xF;
        if (ARandom::GetSingleton()->m_oRandom.GetInt(0x64) <= 0x3B)
            iSchedule = 1;
    }

    pEntity->FindComponent<ASyndicateGruntSchedule>()->Unk7F1C1548(iSchedule);
}

void ASyndicateGruntBehaviour::Unk7F0CB4E8()
{
    static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk40C = 0;
    if (((ANTWorldEntity *)m_pUnk0C)->FindComponent<ASyndicateGruntSchedule>()->Unk7F1C1548(0x23) == 0) {
        TINT iResult = Unk7F0CBE38(Unk7F0C3568());
        TINT iSchedule;
        switch (iResult) {
        case 7:
            iSchedule = 0x24;
            break;
        case 6:
            iSchedule = 0x25;
            break;
        default:
            iSchedule = 1;
        }
        ((ANTWorldEntity *)m_pUnk0C)->FindComponent<ASyndicateGruntSchedule>()->Unk7F1C1548(iSchedule);
    }
}

void ASyndicateGruntBehaviour::Unk7F1B7740(TINT a_iId, void *a_pUnk)
{
    if (a_iId != 0x24) {
        if (a_iId == 0x25)
            static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->Unk7F0C9E34();
    } else {
        Unk7F0CBCD8((ANTCharEntity *)Unk7F1B9338(), 0);
    }
    AEnemyBehaviour::Unk7F1B7740(a_iId, a_pUnk);
}

TBOOL ASyndicateGruntBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x26:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1F, -1.0f);
        break;
    case 0x28:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1E, -1.0f);
        break;
    case 0x29:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x20, -1.0f);
        break;
    case 0x1A:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);
        break;
    case 0x38:
    case 0x39:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0xE, -1.0f);
        break;
    case 0x3B:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x21, -1.0f);
        break;
    case 0x3C:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x22, -1.0f);
        break;
    case 0x3A:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(2, -1.0f);
        break;
    default:
        return AEnemyBehaviour::Unk7F1B9C20(a_iArg1, a_iArg2);
    }
    return 1;
}

TINT ASyndicateGruntBehaviour::Unk7F0C1E2C(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    ASyndicateGrunt *pGrunt = static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10));
    pGrunt->Unk7F0C9E34();
    static_cast<AEnemy *>(pGrunt)->Unk7F0BE9C8(a_iUnk1, a_iUnk2, a_iUnk3, 0);
    return 0;
}

TINT ASyndicateGruntBehaviour::Unk7F0C3610(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    TUnk7F0AEBDCNode *pNode = (TUnk7F0AEBDCNode *)Unk7F0C1308(a_iUnk2);
    if (pNode != TNULL) {
        if (Unk7F0CBC88((ANTCharEntity *)Unk7F1B9338()) <= 1)
            static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk40C = 1;
        Unk7F1B9C64(pNode);
    }
    return 0;
}

TBOOL ASyndicateGruntBehaviour::Unk67(TVector4 *a_pOut, TINT a_iUnk)
{
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
    ANTWorldEntity *pTarget = (ANTCharEntity *)Unk7F1B9338();
    if (pTarget == TNULL)
        return 0;

    TVector4 oDelta(pEntity->m_vTranslation.x - pTarget->m_vTranslation.x,
                    pEntity->m_vTranslation.y - pTarget->m_vTranslation.y,
                    pEntity->m_vTranslation.z - pTarget->m_vTranslation.z,
                    pEntity->m_vTranslation.w);
    *a_pOut = oDelta;
    a_pOut->y = 0.0f;
    a_pOut->NormaliseXZ();
    a_pOut->Multiply(g_pUnk80195B7C->m_pUnk10->m_fUnk8);
    a_pOut->Add(pEntity->m_vTranslation);
    return 1;
}

void ASyndicateGruntBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *a_pNode)
{
    if (a_pNode == TNULL || Unk7F1B833C(a_pNode->m_pUnk08) != 0) {
        if (m_pUnkC4 != a_pNode) {
            if (m_pUnkC4 != TNULL)
                g_oUnk80128060.Unk7F1C2D34(m_pUnkC4->m_pUnk08);
            if (a_pNode != TNULL)
                g_oUnk80128060.Unk7F1C2C54(a_pNode->m_pUnk08);
        }
        m_pUnkC4 = a_pNode;
    }
}

TUnk7F0AEBDCNode *ASyndicateGruntBehaviour::Unk7F1B9C6C()
{
    T2DList<TUnk7F0AEBDCNode>::Iterator it = m_pUnk24.Begin();
    T2DList<TUnk7F0AEBDCNode>::Iterator end = m_pUnk24.End();
    while (it != end) {
        TUnk7F0AEBDCNode *pNode = (TUnk7F0AEBDCNode *)it.m_pNode;
        if (g_oUnk80128060.Unk7F1C2A14(pNode->m_pUnk08) == 1) {
            TFLOAT fDistance = TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation,
                                                    pNode->m_pUnk08->m_vTranslation);
            if (g_oUnk80128060.Unk7F1C2AA4(pNode->m_pUnk08) <= 3) {
                TFLOAT fRadius = g_pUnk80195B7C->m_pUnk4->m_fUnk0;
                if (fDistance < fRadius * fRadius)
                    return pNode;
            }
        }
        ++it;
    }
    return AEnemyBehaviour::Unk7F1B9C6C();
}

TINT ASyndicateGruntBehaviour::Unk7F0CBC88(ANTCharEntity *a_pTarget)
{
    return g_oUnk80128060.Unk7F1C2AA4(a_pTarget);
}

TINT ASyndicateGruntBehaviour::Unk7F0CBCB0(ANTCharEntity *a_pTarget)
{
    return g_oUnk80128060.Unk7F1C2B34(a_pTarget);
}

void ASyndicateGruntBehaviour::Unk7F0CBCD8(ANTCharEntity *a_pTarget, TINT a_iState)
{
    if (a_pTarget == TNULL)
        return;
    if (a_iState == 1)
        Unk7F0CBCB0(a_pTarget);
    if (a_iState != 0 || m_iUnk120 != 0) {
        m_iUnk120 = a_iState;
        g_oUnk80128060.Unk7F1C2BC4(a_pTarget, a_iState);
    }
}

TFLOAT ASyndicateGruntBehaviour::Unk7F1B9C14()
{
    ASyndicateGrunt *pGrunt = static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10));
    return pGrunt->Unk7F0CB044();
}

TBOOL ASyndicateGruntBehaviour::Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = ((ANTCharEntity *)m_pUnk0C)->m_iUnk174;
    switch (a_iUnk) {
    case 7:
        *a_pf1 = g_pUnk80195B7C->m_pUnkC->m_fUnk0;
        *a_pf2 = g_pUnk80195B7C->m_pUnkC->m_fUnk4;
        *a_pf3 = g_pUnk80195B7C->m_pUnkC->m_fUnk8;
        return 1;
    case 6:
        *a_pf1 = g_pUnk80195B7C->m_pUnkC->m_fUnk14;
        *a_pf2 = g_pUnk80195B7C->m_pUnkC->m_fUnk18;
        *a_pf3 = g_pUnk80195B7C->m_pUnkC->m_fUnk1C;
        return 1;
    }
    return AEnemyBehaviour::Unk7F0C227C(a_pf1, a_pf2, a_pf3, -1);
}

TINT ASyndicateGruntBehaviour::Unk7F0CBE38(TFLOAT a_fDistance)
{
    TFLOAT fOuter;
    TFLOAT fInner;
    TINT iMode = static_cast<ASyndicateGrunt *>((AEnemy *)((TUINT8 *)m_pUnk0C - 0x10))->m_iUnk400;
    switch (iMode) {
    case 2:
        fInner = g_pUnk80195B7C->m_pUnkC->m_fUnk38;
        fOuter = g_pUnk80195B7C->m_pUnkC->m_fUnk48;
        break;
    case 1:
        fInner = g_pUnk80195B7C->m_pUnkC->m_fUnk60;
        fOuter = g_pUnk80195B7C->m_pUnkC->m_fUnk70;
        break;
    default:
        fInner = g_pUnk80195B7C->m_pUnkC->m_fUnk10;
        fOuter = g_pUnk80195B7C->m_pUnkC->m_fUnk20;
    }
    if (!(a_fDistance >= 0.0f))
        return -1;
    TINT iResult = (a_fDistance > fInner * fInner) ? 6 :
        ((a_fDistance < fOuter * fOuter ||
          ARandom::GetSingleton()->m_oRandom.GetInt(0x64) <= 0x3B) ? 7 : 6);
    ((ANTCharEntity *)m_pUnk0C)->Unk7F0803DC(iResult);
    return iResult;
}

void ASyndicateGruntBehaviour::Unk7F0CBF30()
{
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pUnk0C;
    TUnk7F074AB4 *pMotor = pEntity->m_oComponents.m_pMotor;
    if (pMotor->Unk15() == 0)
        return;

    TVector4 oNormal;
    pMotor->Unk17(oNormal);
    if (pMotor->Unk31() <= 0.0f)
        return;
    if (!(oNormal.x == 0.0f && oNormal.y == 0.0f && oNormal.z == 0.0f))
        return;

    TVector4 oDir = pEntity->Unk7F084050();
    for (TINT i = 0; i < 4; i++) {
        oDir.NormaliseXZ();
        TFLOAT fDistance = 1.0f;
        if (TUnk801958E8::ms_pSingleton->Unk7F063D0C(pEntity->m_vTranslation, oDir, fDistance,
                                                     pEntity->m_pUnk20, TNULL, 0, -0xB1, 0x27) == 0) {
            pMotor->Unk25(oDir);
            TVector4 oScaled;
            oScaled.Multiply(oDir, fDistance / 0.5f);
            pMotor->Unk7F0BB154(oScaled, 0.5f, -15.0f);
            return;
        }
        oDir.RotateY(6.2831853f / (TFLOAT)(i + 4));
    }
}

TFLOAT ASyndicateGruntBehaviour::UnkStripped() { return -1.0f; }

TUnk7F1C2928 g_oUnk80128060;

TClass ASyndicateGruntBehaviour::ms_oClass("ASyndicateGruntBehaviour", &AEnemyBehaviour::ms_oClass,
                                          ASyndicateGruntBehaviour::CreateTObject,
                                          ASyndicateGruntBehaviour::CreateTObjectInPlace,
                                          ASyndicateGruntBehaviour::InitialiseClass,
                                          ASyndicateGruntBehaviour::DeinitialiseClass, 0x10000,
                                          sizeof(ASyndicateGruntBehaviour), 16);

inline TFLOAT ASyndicateGruntBehaviour::Unk7F0C35F4() { return 1.4f; }

// Unit 0x7F0D1874-0x7F0D2468 (to become game/ADoomsdayTrooperBehaviour.cpp).
// ADoomsdayTrooperBehaviour (include/game/ADoomsdayTrooperBehaviour.h).

#include <new>
#include "game/ADoomsdayTrooperBehaviour.h"
#include "game/AAIBehaviourTarget.h"
#include "game/ADoomsdayTrooperSchedule.h"
#include "game/TUnk80195AFC.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "toshi/Defines.h"
#include "toshi/TTextureFactory.h"

TClass *ADoomsdayTrooperBehaviour::GetClass() const { return &ms_oClass; }
TObject *ADoomsdayTrooperBehaviour::CreateTObject() { return new ADoomsdayTrooperBehaviour(); }
TObject *ADoomsdayTrooperBehaviour::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADoomsdayTrooperBehaviour(); }

void ADoomsdayTrooperBehaviour::InitialiseClass() { g_oUnk801283F8.Unk7F1C296C(); }
void ADoomsdayTrooperBehaviour::DeinitialiseClass() { g_oUnk801283F8.Unk7F1C29DC(); }

ADoomsdayTrooperBehaviour::ADoomsdayTrooperBehaviour() : m_iUnk120(0) {}
ADoomsdayTrooperBehaviour::~ADoomsdayTrooperBehaviour() {}

void ADoomsdayTrooperBehaviour::Unk7F1B7760()
{
    if (m_fUnk18 > 0.0f)
        return;
    if (((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor->Unk15() == TFALSE) {
        m_fUnk18 = 0.2f;
        return;
    }
    if (((ANTWorldEntity *)m_pUnk0C)->Unk7F084624() == 0x83)
        return;
    Unk7F1B8028();
    TINT iSchedule;
    if (Unk7F1B9338() != TNULL && IsUnkC4AtZero()) {
        iSchedule = 0x1C;
        switch (Unk7F0D20E8(Unk7F0C3568())) {
        case 8:
            iSchedule = 0x19;
            break;
        case 9:
            iSchedule = 0x1A;
            break;
        case -1:
            iSchedule = 1;
            if (ARandom::GetSingleton()->m_oRandom.GetInt(3) == 0)
                iSchedule = 0xD;
            break;
        }
    } else {
        iSchedule = 1;
    }
    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<ADoomsdayTrooperSchedule>()->Unk7F1C1548(iSchedule);
}

TINT ADoomsdayTrooperBehaviour::Unk7F0C1E2C(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    static_cast<TUnk7F0D2468Entity *>(m_pUnk0C)->m_oUnk42C.Restart();
    GetEnemy()->Unk7F0BE9C8(a_iUnk1, a_iUnk2, a_iUnk3, 0);
    return 0;
}

TINT ADoomsdayTrooperBehaviour::Unk7F0C3610(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    void *pFound = Unk7F0C1308(a_iUnk2);
    if (pFound) {
        Unk7F1B9C64((TUnk7F0AEBDCNode *)pFound);
        return 1;
    }
    return 0;
}

TBOOL ADoomsdayTrooperBehaviour::Unk7F0C1E6C(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pUnk3) { return TTRUE; }

void ADoomsdayTrooperBehaviour::Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget)
{
    if (a_pTarget == TNULL || Unk7F1B833C(a_pTarget->m_pUnk08) != 0) {
        if (m_pUnkC4 != a_pTarget) {
            if (m_pUnkC4 != TNULL)
                g_oUnk801283F8.Unk7F1C2D34(m_pUnkC4->m_pUnk08);
            if (a_pTarget != TNULL)
                g_oUnk801283F8.Unk7F1C2C54(a_pTarget->m_pUnk08);
        }
        m_pUnkC4 = a_pTarget;
    }
}

TUnk7F0AEBDCNode *ADoomsdayTrooperBehaviour::Unk7F1B9C6C()
{
    TFLOAT fBest = lbl_801984EC;
    TUnk7F0AEBDCNode *pBest = TNULL;
    for (TUnk7F0AEBDCNodeList::Iterator it = m_pUnk24.Begin(); it != m_pUnk24.End(); it++) {
        TFLOAT fDist = TVector4::DistanceSq(((ANTWorldEntity *)m_pUnk0C)->m_vTranslation, it->m_pUnk08->m_vTranslation);
        if (!(fDist >= fBest) && !g_oUnk801283F8.Unk7F1C2A14(it->m_pUnk08)) {
            pBest = it;
            fBest = fDist;
        }
    }
    if (pBest)
        return pBest;
    return AEnemyBehaviour::Unk7F1B9C6C();
}

TBOOL ADoomsdayTrooperBehaviour::Unk7F1B9CA0()
{
    // AEnemy's ANTCharEntity base is at +0x10: the component owner is
    // that base, so adjust back to AEnemy before the downcast.
    AEnemy *pEnemyBase = (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10);
    ADoomsdayTrooper *pEnemy = static_cast<ADoomsdayTrooper *>(pEnemyBase);
    if (pEnemy->Unk7F0D0ADC() != 0) {
        TUnk7F0AEBDCNode *pTarget = (TUnk7F0AEBDCNode *)Unk7F1B9280();
        if (pTarget == TNULL)
            return m_pUnk24.IsEmpty() ^ 1;
        void *pId = Unk7F1B9338();
        return pTarget->m_pUnk08 != pId;
    } else {
        return AEnemyBehaviour::Unk7F1B9CA0();
    }
}

TBOOL ADoomsdayTrooperBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x2D:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x23, -1.0f);
        break;
    case 0x34:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x24, -1.0f);
        break;
    case 0x35:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x25, -1.0f);
        break;
    case 0x36:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x26, -1.0f);
        break;
    case 0x2E:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x27, -1.0f);
        break;
    case 0x2F:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x28, -1.0f);
        break;
    case 0x30:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x29, -1.0f);
        break;
    case 0x31:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x2A, -1.0f);
        break;
    case 0x2C:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x2C, -1.0f);
        break;
    case 0x32:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x7C, -1.0f);
        break;
    case 0x26:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1F, -1.0f);
        break;
    case 0x28:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x1E, -1.0f);
        break;
    case 0x29:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x20, -1.0f);
        break;
    case 0x10:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x83, -1.0f);
        break;
    case 0x22:
    case 0x33:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x7A, -1.0f);
        break;
    default:
        return AEnemyBehaviour::Unk7F1B9C20(a_iArg1, a_iArg2);
    }
    return TTRUE;
}

ADoomsdayTrooperBehaviour::TUnkAttackId ADoomsdayTrooperBehaviour::Unk7F0D20E8(TFLOAT a_fUnk)
{
    TINT iRoll = ARandom::GetSingleton()->m_oRandom.GetInt(100);
    // AEnemy's ANTCharEntity base is at +0x10: the component owner is
    // that base, so adjust back to AEnemy before the downcast.
    AEnemy *pEnemyBase = (AEnemy *)((TUINT8 *)m_pUnk0C - 0x10);
    ADoomsdayTrooper *pEnemy = static_cast<ADoomsdayTrooper *>(pEnemyBase);
    TINT iFlag = pEnemy->Unk7F0D0C68();
    TUnk80195AFCObject *pTuning = g_pUnk80195AFC->m_pUnkC;
    TFLOAT fSmall = pTuning->m_fUnk10;
    TFLOAT fLarge = pTuning->m_fUnk38 + 5.0f;
    TINT iResult = iRoll;
    if (!(a_fUnk > fSmall * fSmall)) {
        iResult = 8;
        if (iFlag != 0)
            iResult = 9;
    } else if (!(a_fUnk > fLarge * fLarge)) {
        if (!(a_fUnk < pTuning->m_fUnk20 * pTuning->m_fUnk20) && pEnemy->Unk7F0D17D0() != 1) {
            iResult = 8;
            if (iRoll <= 0x40)
                iResult = 10;
        } else {
            iResult = 8;
        }
    } else {
        iResult = 10;
        if (pEnemy->Unk7F0D17D0() == 1)
            iResult = 8;
    }
    if ((TUINT)(iResult - 9) <= 1U)
        m_iUnk120 = 0;
    pEnemy->Unk7F0803DC(iResult);
    return (TUnkAttackId)iResult;
}

TBOOL ADoomsdayTrooperBehaviour::Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk)
{
    TINT iState = a_iUnk;
    if (iState == -1)
        iState = ((ANTCharEntity *)m_pUnk0C)->m_iUnk174;
    switch (iState) {
    case 10:
        *a_pf1 = g_pUnk80195AFC->m_pUnkC->m_fUnk14;
        *a_pf2 = g_pUnk80195AFC->m_pUnkC->m_fUnk18;
        *a_pf3 = g_pUnk80195AFC->m_pUnkC->m_fUnk1C;
        return TTRUE;
    case 8:
        *a_pf1 = g_pUnk80195AFC->m_pUnkC->m_fUnk28;
        *a_pf2 = g_pUnk80195AFC->m_pUnkC->m_fUnk2C;
        *a_pf3 = g_pUnk80195AFC->m_pUnkC->m_fUnk30;
        return TTRUE;
    case 9:
        *a_pf1 = g_pUnk80195AFC->m_pUnkC->m_afUnk0[0];
        *a_pf2 = g_pUnk80195AFC->m_pUnkC->m_afUnk0[1];
        *a_pf3 = g_pUnk80195AFC->m_pUnkC->m_afUnk0[2];
        return TTRUE;
    default:
        return AEnemyBehaviour::Unk7F0C227C(a_pf1, a_pf2, a_pf3, -1);
    }
}

void ADoomsdayTrooperBehaviour::Unk7F1B7740(TINT a_iUnk, void *a_pUnk)
{
    if (a_iUnk == 0x19 && a_pUnk == (void *)1) {
        m_iUnk120 = (TINT)a_pUnk;
        m_fUnk18 = 1.0f;
    }
}

TSTRIPPED TFLOAT ADoomsdayTrooperBehaviour::UnkStripped() { return -1.0f; }

TUnk7F1C2928 g_oUnk801283F8;

TClass ADoomsdayTrooperBehaviour::ms_oClass("ADoomsdayTrooperBehaviour", &AEnemyBehaviour::ms_oClass,
                                            ADoomsdayTrooperBehaviour::CreateTObject,
                                            ADoomsdayTrooperBehaviour::CreateTObjectInPlace,
                                            ADoomsdayTrooperBehaviour::InitialiseClass,
                                            ADoomsdayTrooperBehaviour::DeinitialiseClass,
                                            0x10000, sizeof(ADoomsdayTrooperBehaviour), 16);

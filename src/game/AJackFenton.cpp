// Unit 0x7F0F8F28-0x7F0FA87C: AJackFenton (include/game/AJackFenton.h).
// The enemy's two gloves are model instances whose hand bones are animated
// by a pair of value objects; its MotorComponent, pathfinder, behaviour and
// schedule are created in the constructor, and its virtual functions react
// to animation events and to the entity's state.
#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AJackFenton.h"
#include "game/AJackFentonBehaviour.h"
#include "game/AAIPathFinder.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AEnemySchedule.h"
#include "game/AGndMotorComponent.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F074AB4.h"
#include "game/TUnk8019599C.h"
#include "game/ANTEntityManager.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk7F1E5D34.h"
#include "game/AWeaponGhostFist.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"

extern TPString8 lbl_801970AC __asm__("lbl_801970AC");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern TPString8 lbl_80196F84 __asm__("lbl_80196F84");
extern TPString8 lbl_80196F88 __asm__("lbl_80196F88");
extern TPString8 lbl_80196F8C __asm__("lbl_80196F8C");
extern TPString8 lbl_80196C8C __asm__("lbl_80196C8C");
extern TPString8 lbl_80196C90 __asm__("lbl_80196C90");
extern TPString8 lbl_801971D8 __asm__("lbl_801971D8");
extern TPString8 lbl_80197270 __asm__("lbl_80197270");
extern TPString8 lbl_80197274 __asm__("lbl_80197274");
extern TFLOAT lbl_801973D8 __asm__("lbl_801973D8");
extern TINT lbl_801973DC __asm__("lbl_801973DC");
extern void *lbl_800A06E0 __asm__("lbl_800A06E0");

TDEFINE_CLASS(AJackFenton, AEnemy, 0x10000, 16);

AJackFenton::AJackFenton()
    : AEnemy(lbl_801970AC), m_iUnk400(0), m_refUnk404(), m_refUnk408(),
      m_oUnk41C(0.0f, 1.5f), m_oUnk430(0.0f, 1.5f)
{
    ANTWorldEntity *pEntity = this;
    ANTCharEntity *pChar = this;
    static_cast<ANTCharEntity *>(this)->Unk7F079494();
    static_cast<ANTCharEntity *>(this)->Unk7F079564();
    pEntity->Unk7F082720();
    static_cast<ANTCharEntity *>(this)->Unk7F07A5C4(0);
    pEntity->Unk7F082B04(TVector4(0.5f, 1.0f, 0.5f, 1.0f));

    AAIPathFinder *pPath = pEntity->FindComponent<AAIPathFinder>();
    pPath->m_iUnk1C = 4;
    pChar->m_fUnk158 = 1.0f;
    pChar->m_fUnk15C = 1.0f;

    void *pGlobal = TUnk8019599C::ms_pSingleton->m_pUnk00->m_pUnk14;
    pChar->m_iUnk17C = (TINT)pGlobal;
    pChar->m_iUnk180 = (TINT)pGlobal;

    pEntity->FindComponent<AMotorComponent>()->Unk19(1.0f);
    pChar->m_iUnk22C = 1;

    m_pUnk3B4 = new TUnk7F1E5D34(pEntity, 0.1f);

    TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), TString8("Jack01", TNULL), TNULL);
    ANTEntityManager::ms_pSingleton->Unk7F081A3C(oName);

    TUnk80195D40::ms_pSingleton->Unk7F1D947C(pEntity, 1.5f);

    m_refUnk404 = lbl_801958A0->Unk7F05F25C(TString8("fx_jackfentongloveleft", TNULL));
    m_refUnk404->Unk7F05C010(0);
    m_refUnk404->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_refUnk404->Unk7F05C808();
    m_refUnk404->Unk7F05CEC8(0, 0);
    m_refUnk404->Unk7F05CD80(1);
    m_fUnk40C = 0.0f;
    {
        TRef<AModelInstance> ref(pChar->m_pAnimD0->GetModelInstance());
        m_iUnk414 = ref->Unk7F05C1C0(TString8("c_l_hand", TNULL));
    }
    m_refUnk408 = lbl_801958A0->Unk7F05F25C(TString8("fx_jackfentongloveright", TNULL));
    m_refUnk408->Unk7F05C010(0);
    m_refUnk408->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_refUnk408->Unk7F05C808();
    m_refUnk408->Unk7F05CEC8(0, 0);
    m_refUnk408->Unk7F05CD80(1);
    m_fUnk410 = 0.0f;
    {
        TRef<AModelInstance> ref(pChar->m_pAnimD0->GetModelInstance());
        m_iUnk418 = ref->Unk7F05C1C0(TString8("c_r_hand", TNULL));
    }
    Unk7F08461C(1);
}

AJackFenton::~AJackFenton()
{
    AModelInstance *pLeft = m_refUnk404.Get();
    if (pLeft != TNULL) {
        m_refUnk404 = TNULL;
        lbl_801958A0->Unk7F05F410(pLeft);
    }
    AModelInstance *pRight = m_refUnk408.Get();
    if (pRight != TNULL) {
        m_refUnk408 = TNULL;
        lbl_801958A0->Unk7F05F410(pRight);
    }
    if (m_pUnk3B4 != TNULL)
        m_pUnk3B4->Unk7F1E5FC0(3);
}

void AJackFenton::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AEnemy *pEnemy = this;
    ANTCharEntity *pChar = this;
    ANTWorldEntity *pEntity = this;
    AEnemy::Unk7F082B5C(a_fDeltaTime);
    if (m_iUnk3D0 != 0)
        return;

    TFLOAT fScale = 1.0f, fGloveL = 0.0f, fGloveR = 0.0f;
    TFLOAT afGlove[2] = { m_fUnk40C, m_fUnk410 };
    TUnk7F1F6E64 *apGlove[2] = { &m_oUnk41C, &m_oUnk430 };
    for (TINT i = 0; i != 2; ++i) {
        fScale = 1.0f;
        TFLOAT f = afGlove[i] + a_fDeltaTime;
        afGlove[i] = f;
        if (!(f > 0.25f))
            fScale = f * 4.0f;
        else if (!(f <= 1.0f)) {
            if (!(f > 2.0f))
                fScale = 1.0f - (f - 1.0f);
            else if (!(f > 3.0f))
                fScale = 0.0f;
            else {
                fScale = 0.0f;
                afGlove[i] = 0.0f;
            }
        }
        if (i == 0)
            fGloveL = fScale;
        else
            fGloveR = fScale;
    }
    m_fUnk40C = afGlove[0];
    m_fUnk410 = afGlove[1];
    m_refUnk404->Unk7F05C5A0(fGloveL);
    m_refUnk408->Unk7F05C5A0(fGloveR);
    apGlove[0]->Unk7F1F6ED4(a_fDeltaTime);
    m_refUnk404->Unk7F05CFAC(0, 0, apGlove[0]->m_fUnk0, apGlove[0]->m_fUnk4);
    apGlove[1]->Unk7F1F6ED4(a_fDeltaTime);
    m_refUnk408->Unk7F05CFAC(0, 0, apGlove[1]->m_fUnk0, apGlove[1]->m_fUnk4);

    if (Unk7F0803D4() != 0) {
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
            &pEntity->m_vTranslation, &uiCount, TNULL, 0, 0x1F4, 0, 1.0f);
        pChar->m_iUnk17C = 0;
        if (uiCount != 0) {
            for (TUINT32 i = 0; i != uiCount; ++i) {
                ANTWorldEntity *pFound = pResults[i].m_pEntity;
                if (pFound->GetClass()->IsA(&AEnemy::ms_oClass) != 0)
                    pChar->m_iUnk17C = (TINT)pFound;
            }
        }
        pChar->Unk7F07B1D0();
    }
    if (Unk7F0803D4() != 0 && m_pUnk3B4->m_iUnk18 == 0)
        m_pUnk3B4->Unk7F1E5FF8();
    else if (Unk7F0803D4() == 0 && m_pUnk3B4->m_iUnk18 != 0)
        m_pUnk3B4->Unk7F1E6144();
    m_pUnk3B4->Unk7F1E621C(a_fDeltaTime);
}

void AJackFenton::Unk7F083C50()
{
    TMatrix44 m;
    ANTWorldEntityAnimated::Unk7F08461C(0);
    {
        TRef<AModelInstance> ref(static_cast<ANTCharEntity *>(this)->m_pAnimD0->GetModelInstance());
        ref->Unk7F05C25C(m_iUnk414, m);
        m_refUnk404->Unk7F05BBDC(m);
    }
    {
        TRef<AModelInstance> ref(static_cast<ANTCharEntity *>(this)->m_pAnimD0->GetModelInstance());
        ref->Unk7F05C25C(m_iUnk418, m);
        m_refUnk408->Unk7F05BBDC(m);
    }
}

void AJackFenton::Unk7F084650(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    void *pArg = a_pUnk;
    TVector4 *pOut = a_pOut;
    if (a_iState == 0x10)
        return;
    if (a_iState == 0x8B) {
        ANTCharEntity *pChar = this;
        pChar->m_fUnk158 = 3.0f;
        pChar->m_fUnk15C = 3.0f;
        AEnemy::Unk7F084650(pArg, 0x8B, pOut);
        return;
    }
    if (a_iState == 0x8C) {
        ANTCharEntity *pChar = this;
        pChar->m_fUnk158 = 1.0f;
        pChar->m_fUnk15C = 1.0f;
        static_cast<ANTWorldEntity *>(this)->Unk7F084810(2, -1.0f);
        AEnemy::Unk7F084650(pArg, 0x8C, pOut);
        return;
    }
    if (static_cast<ANTCharEntity *>(this)->m_iUnk2B4 != 0)
        AEnemy::Unk7F084650(pArg, a_iState, pOut);
}

void AJackFenton::Unk7F08048C()
{
    AEnemy *pEnemy = this;
    switch (pEnemy->Unk7F084624()) {
    case 0x5B:
    case 0x5C:
        m_iUnk400 = 1;
        break;
    case 0x5D:
        m_iUnk400 = 0;
        break;
    default:
        pEnemy->Unk7F084810(0x5B, -1.0f);
        break;
    }
    if (pEnemy->Unk7F080388() != 0) {
        pEnemy->m_oComponents.m_pMotor->Unk8();
        pEnemy->m_oComponents.m_pMotor->Unk41(1);
    }
}

TFLOAT AJackFenton::Unk7F080490(TINT a_iUnk)
{
    static_cast<AEnemy *>(this)->Unk7F08048C();
    return 0.0f;
}

void AJackFenton::Unk7F07C2F0(TINT a_iUnk)
{
    ANTWorldEntity *pEntity = this;
    ANTCharEntity *pChar = this;
    if (a_iUnk == 0x5B) {
        if (pChar->m_pAnimD0->Unk7F020E64(lbl_80196F84) == 0)
            pChar->m_pAnimD0->PlayAnimation(lbl_80196F84);
        m_iUnk400 = 0;
    } else if (a_iUnk == 0x5C) {
        if (pChar->m_pAnimD0->Unk7F020E64(lbl_80196F88) == 0)
            pChar->m_pAnimD0->PlayAnimation(lbl_80196F88);
        m_iUnk400 = 0;
    } else if (a_iUnk == 0x5D) {
        if (pChar->m_pAnimD0->Unk7F020E64(lbl_80196F8C) == 0)
            pChar->m_pAnimD0->PlayAnimation(lbl_80196F8C);
        m_iUnk400 = 0;
    } else if (a_iUnk == 3 || a_iUnk == 0xB || a_iUnk == 0x81) {
        if (pChar->m_pAnimD0->Unk7F020E64(lbl_801971D8) == 0) {
            pChar->m_pAnimD0->PlayAnimation(lbl_801971D8);
            pChar->m_pAnimD0->Unk7F020F98(lbl_801971D8);
            pEntity->Unk7F083C50();
        }
    } else {
        m_oComponents.m_pMotor->Unk41(0);
        AEnemy::Unk7F07C2F0(a_iUnk);
    }
}

void AJackFenton::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    AEnemy *pEnemy = this;
    if (pEnemy->m_iUnk2B4 == 0) {
        TINT iState = pEnemy->Unk7F084624();
        if (iState == 1) {
            if (pEnemy->m_pAnimD0->Unk7F020E64(lbl_80197274) == 0)
                pEnemy->m_pAnimD0->PlayAnimation(lbl_80197274);
        } else if (iState == 2) {
            if (pEnemy->m_pAnimD0->Unk7F020E64(lbl_80197270) == 0)
                pEnemy->m_pAnimD0->PlayAnimation(lbl_80197270);
        }
    } else {
        AEnemy::Unk7F07C86C(a_fDeltaTime);
    }
}


void *AJackFenton::Unk7F079730()
{
    ANTWorldEntity *pEntity = this;
    AJackFentonBehaviour *pBehaviour = static_cast<AJackFentonBehaviour *>(AJackFentonBehaviour::ms_oClass.CreateObject());
    pBehaviour->Unk10(pEntity);
    pBehaviour->m_pUnk0C = pEntity;
    pBehaviour->InsertAfter(&pEntity->m_oRoot);
    pEntity->m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AJackFenton::Unk7F0797A4()
{
    ANTWorldEntity *pEntity = this;
    AEnemySchedule *pSchedule = static_cast<AEnemySchedule *>(AEnemySchedule::ms_oClass.CreateObject());
    pSchedule->Unk10(pEntity);
    pSchedule->m_pUnk0C = pEntity;
    pSchedule->InsertAfter(&pEntity->m_oRoot);
    pEntity->m_oComponents.Unk7F074AB4(pSchedule);
}

void AJackFenton::Unk7F0BCCC0(TINT a_iUnk)
{
    ANTWorldEntity *pEntity = this;
    AEnemy::Unk7F0BCCC0(a_iUnk);
    AEnemySchedule *pSchedule = pEntity->FindComponent<AEnemySchedule>();
    pSchedule->Unk7F1C1548(1);
}

void AJackFenton::Unk7F08461C(TINT a_iUnk)
{
    AEnemy::Unk7F08461C(a_iUnk);
    m_refUnk404->Unk7F05C010(a_iUnk);
    m_refUnk408->Unk7F05C010(a_iUnk);
}

void AJackFenton::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    ANTWorldEntity *pEntity = this;
    AAnimationBreakpointFrame *pEvent = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = pEvent->GetClass();
    if (pClass == &AAnimationBreakpointFrame::ms_oClass) {
        if (pEvent->m_strName == lbl_80196C90) {
            static_cast<AEnemy *>(this)->m_oComponents.m_pMotor->Unk41(0);
            TVector4 vUp = static_cast<ANTWorldEntity *>(this)->Unk7F084050();
            TINT iType = 0x1D;
            if (pEntity->Unk7F084624() == 0x5C)
                iType = 0x1E;
            else if (pEntity->Unk7F084624() == 0x5D)
                iType = 0x1F;
            vUp.Multiply(3.0f);
            static_cast<AEnemy *>(this)->m_oComponents.m_pMotor->Unk7F0BB154(vUp, 0.15f, -15.0f);
            if (lbl_801973DC == 0) {
                lbl_801973D8 = Unk7F312390(35.0f * 0.01745329424738884f);
                lbl_801973DC = 1;
            }
            TVector4 vDir = pEntity->Unk7F084050();
            static_cast<AEnemy *>(this)->Unk7F0C00D4(
                pEntity, iType, 1, vDir, 2.0f, lbl_801973D8);
        } else if (pEvent->m_strName == lbl_80196C8C) {
            static_cast<AEnemy *>(this)->m_oComponents.m_pMotor->Unk41(1);
            return;
        }
    }
    return;
}

void AJackFenton::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    ANTCharEntity *pChar = this;
    if (pChar->m_iUnk2B4 != 1) {
        AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
        return;
    }
    AAnimationBreakpointFrame *pEvent = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pEvent->m_strName == lbl_80196F88 || pEvent->m_strName == lbl_80196F8C) {
        AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
        return;
    }
    TINT iState = 2;
    if (m_iUnk400 != 0 && pEvent->m_strName == lbl_80196F84)
        iState = 0x5C;
    else if (m_iUnk400 != 0 && pEvent->m_strName == lbl_80196F88)
        iState = 0x5D;
    else {
        if (pEvent->m_strName == lbl_801971D8) {
            if (pChar->m_iUnk2B4 != 0)
                m_oComponents.m_pMotor->Unk8();
            m_iUnk3BC = -1;
            pChar->m_iUnk280 = 0;
        }
        m_oComponents.m_pMotor->Unk41(0);
    }
    static_cast<ANTWorldEntity *>(this)->Unk7F084810(iState, -1.0f);
}

void AJackFenton::Unk7F0BFB04()
{
    TINT iArg = m_iUnk400;
    AEnemy::Unk7F0BFB04();
    TUnk7F1E5D34 *pEffect = m_pUnk3B4;
    if (pEffect->m_iUnk18 != 0)
        pEffect->Unk7F1E6144();
    static_cast<ANTWorldEntity *>(this)->Unk7F08461C(iArg ^ 1);
}

// The rest are the original's inline virtual functions: GCC writes them
// after the static initialiser, in the order of these definitions.
inline TINT AJackFenton::Unk145() { return 0x14; }
inline TBOOL AJackFenton::Unk7F080464() { return TFALSE; }
inline TBOOL AJackFenton::Unk7F08046C() { return TFALSE; }
inline TINT AJackFenton::Unk7F084664() { return 0; }
inline void AJackFenton::Unk7F084690() {}
inline TINT AJackFenton::Unk7F0C0840() { return static_cast<ANTCharEntity *>(this)->m_iUnk2B4 ^ 1; }
inline void AJackFenton::Unk7F0BEBC0() {}
inline TBOOL AJackFenton::Unk7F080388() { return static_cast<ANTCharEntity *>(this)->m_iUnk2B4; }
inline TINT AJackFenton::Unk7F0803D4(TINT a_iUnk)
{
    AEnemy *pEnemy = this;
    TINT iResult = 0;
    if (pEnemy->Unk7F084624() == 0x5B || pEnemy->Unk7F084624() == 0x5C ||
        pEnemy->Unk7F084624() == 0x5D)
        iResult = 1;
    return iResult;
}
inline TFLOAT AJackFenton::Unk7F080494() { return 0.1f; }
inline void AJackFenton::Unk7F07E24C() { ANTCharEntity::Unk7F07E24C(); }

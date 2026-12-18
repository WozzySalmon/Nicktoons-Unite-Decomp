// Unit 0x7F1A8090-0x7F1A938C (to be game/AGorilla.cpp): AGorilla
// (include/game/AGorilla.h), a friend character with an AI behaviour and
// schedule of its own.

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc"
// (the [ERROR] message and the two HAL names), so this file includes the
// headers that emit them. The string-manager and TPString8Static headers
// below are used by the code, not just for their strings.
#include "toshi/TTextureFactory.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"
#include "game/AGorilla.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195960.h"
#include "game/AEntityHash.h"
#include "game/AGorillaBehaviour.h"
#include "game/AGorillaSchedule.h"

// Free helpers in units that are still the original's code.
TBOOL Unk7F0777D0(TINT a_iType) __asm__("fn_7F0777D0");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

// Set by AWeaponGhostFist's cached-angle code in .sbss.
extern TFLOAT lbl_80195C4C;

// The TClass is built first, then the pooled animation and breakpoint
// names (the bss block at 0x8012C7AC), as in the original's static
// initialiser.
TDEFINE_CLASS(AGorilla, AFriendEntity, 0x10000, 16);

static TPString8Static s_strAGorillaSmash = "smash";
static TPString8Static s_strAGorillaIdle = "idle_lp";
static TPString8Static s_strAGorillaFidget1 = "fidget1";
static TPString8Static s_strAGorillaFidget2 = "fidget2";
static TPString8Static s_strAGorillaFidget3 = "fidget3";
static TPString8Static s_strAGorillaFidget4 = "fidget4";
static TPString8Static s_strAGorillaRecoil = "recoil";
static TPString8Static s_strAGorillaTrigger = "Trigger";
static TPString8Static s_strAGorillaShakeCamera = "ShakeCamera";
static TPString8Static s_strAGorillaSmashImpact = "smashImpact";

AGorilla::AGorilla()
    : AFriendEntity(TPString8::Create(TUnk80196050::GetTPString8Pool(), "gorilla"))
{
    m_fUnk2F0 = 0.0f;
    Unk7F079494();
    Unk7F079564();
    Unk7F082720();
    Unk7F08461C(1);
    Unk7F07A5C4(0);
    Unk7F082B04(TVector4(0.6f, 0.6f, 0.6f, 1.0f));
    m_fUnk158 = 2.0f;
    m_fUnk15C = 4.5f;
    m_oUnk84.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk2F4 = oModel->Unk7F05C1C0(TString8("c_l_hand"));
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iUnk2F8 = oModel->Unk7F05C1C0(TString8("c_r_hand"));
    }
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 1.0f);
}

AGorilla::~AGorilla() {}

void AGorilla::Unk7F084650(void *a_pUnk, TINT a_iId, TVector4 *a_pOut)
{
    if (Unk7F0777D0(a_iId) && m_iUnk2B4 != 0)
        reinterpret_cast<ANTCharEntity *>(m_pUnk2B8)->Unk7F084650(a_pUnk, a_iId, a_pOut);
    ANTCharEntity::Unk7F084650(a_pUnk, a_iId, a_pOut);
    Unk7F07DA44(m_iUnk17C);
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

void AGorilla::Unk7F1A84E4()
{
    // The value and its guard are the unit's two words at 0x80197460.
    static TFLOAT s_fSin = Unk7F312390(DegreesToRadians(45.0f));
    Unk7F1A857C(Unk7F084050(), 3.5f, s_fSin, 0x36);
}

TINT AGorilla::Unk7F1A857C(const TVector4 &a_rcDirection, TFLOAT a_f1, TFLOAT a_f2, TINT a_iUnk)
{
    TUINT32 uiCount = 0;
    TINT iHits = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(&m_vTranslation, &uiCount, a_f1,
                                                                          TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ANTCharEntity *pEntity = (ANTCharEntity *)AEntityHashResultAt(pResults, i).m_pEntity;
        if (pEntity->m_pUnk20 != TNULL && pEntity->m_pUnk20->TestUnk38(0xC1)) {
            if (!(TVector4::Distance(m_vTranslation, pEntity->m_vTranslation) - pEntity->m_fUnk80 >= a_f1)) {
                TVector4 vDirection = pEntity->m_vTranslation - m_vTranslation;
                vDirection.Normalise();
                if (!(TVector4::DotProduct3(a_rcDirection, vDirection) <= a_f2)) {
                    iHits++;
                    TVector4 vHit = pEntity->m_vTranslation - vDirection * pEntity->m_fUnk80;
                    pEntity->Unk7F084650(static_cast<TObject *>(this), a_iUnk, &vHit);
                }
            }
        }
    }
    return iHits;
}

void AGorilla::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    switch (Unk7F084624()) {
    case 0x6F:
        if (m_pAnimD0->Unk7F020E64(s_strAGorillaSmash.m_oString) == TFALSE)
            m_pAnimD0->PlayAnimation(s_strAGorillaSmash.m_oString);
        m_oComponents.m_pMotor->Unk37(1);
        break;
    case 0x70:
        if (m_pAnimD0->Unk7F020E64(s_strAGorillaSmash.m_oString) == TFALSE)
            m_pAnimD0->PlayAnimation(s_strAGorillaSmash.m_oString);
        m_oComponents.m_pMotor->Unk37(1);
        break;
    case 3:
        if (m_pAnimD0->Unk7F020E64(s_strAGorillaRecoil.m_oString) == TFALSE) {
            m_pAnimD0->PlayAnimation(s_strAGorillaRecoil.m_oString);
            Unk7F08462C(m_pAnimD0->Unk7F020F98(s_strAGorillaRecoil.m_oString));
        } else if (!(m_pAnimD0->Unk7F020F20(s_strAGorillaRecoil.m_oString) + a_fDeltaTime <
                     m_pAnimD0->Unk7F020F98(s_strAGorillaRecoil.m_oString))) {
            Unk7F084810(2, -1.0f);
        }
        break;
    case 2:
        m_fUnk2F0 -= a_fDeltaTime;
        if (!(m_fUnk2F0 > 0.0f)) {
            switch (ARandom::GetSingleton()->m_oRandom.GetInt(4)) {
            case 0:
                if (m_pAnimD0->Unk7F020E64(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimD0->m_oUnk18.HasMainAnim())
                    m_pAnimD0->PlayAnimation(s_strAGorillaFidget1.m_oString);
                break;
            case 1:
                if (m_pAnimD0->Unk7F020E64(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimD0->m_oUnk18.HasMainAnim())
                    m_pAnimD0->PlayAnimation(s_strAGorillaFidget2.m_oString);
                break;
            case 2:
                if (m_pAnimD0->Unk7F020E64(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimD0->m_oUnk18.HasMainAnim())
                    m_pAnimD0->PlayAnimation(s_strAGorillaFidget3.m_oString);
                break;
            case 3:
                if (m_pAnimD0->Unk7F020E64(s_strAGorillaIdle.m_oString) == TTRUE || !m_pAnimD0->m_oUnk18.HasMainAnim())
                    m_pAnimD0->PlayAnimation(s_strAGorillaFidget4.m_oString);
                break;
            }
            m_fUnk2F0 = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(3.0f, 5.0f);
        }
        break;
    }
    ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
}

void AGorilla::Unk7F08048C()
{
    Unk7F0803DC(0x16);
    Unk7F084810(0x6F, -1.0f);
}

void AGorilla::Unk7F080490(TINT a_iUnk)
{
    if (a_iUnk == 0) {
        Unk7F0803DC(0x16);
        Unk7F084810(0x6F, -1.0f);
    }
}

void AGorilla::Unk7F07C2F0(TINT a_iState)
{
    switch (a_iState) {
    case 0x6F:
        Unk146(s_strAGorillaSmash.m_oString);
        break;
    case 0x70:
        Unk146(s_strAGorillaSmash.m_oString);
        break;
    case 3:
        Unk146(s_strAGorillaRecoil.m_oString);
        break;
    default:
        ANTCharEntity::Unk7F07C2F0(a_iState);
        break;
    }
}

void AGorilla::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName == s_strAGorillaSmash.m_oString) {
        m_oComponents.m_pMotor->Unk37(0);
        if (m_iUnk2B4 != 0)
            Unk7F084810(2, -1.0f);
    } else if (pFrame->m_strName == s_strAGorillaRecoil.m_oString) {
        m_oComponents.m_pMotor->Unk7F0BB174(1);
        if (m_iUnk2B4 != 0)
            Unk7F084810(2, -1.0f);
    }
}

void AGorilla::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pUnk);
    TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;
    if (pFrame->GetClass() == pClass) {
        if (pFrame->m_strName == s_strAGorillaShakeCamera.m_oString) {
            if (m_ucUnkB8 & 0x10)
                TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.1f, 0.4f);
            TMatrix44 oLeft;
            TMatrix44 oRight;
            {
                TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
                oModel->Unk7F05C25C(m_iUnk2F4, oLeft);
            }
            {
                TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
                oModel->Unk7F05C25C(m_iUnk2F8, oRight);
            }
            TVector4 avHands[2];
            avHands[0] = oLeft.GetTranslation();
            avHands[1] = oRight.GetTranslation();
            TUnk80195D50::ms_pSingleton->Unk7F1E0B30(this, 0x37, &avHands[0], 0, 1.0f, 16.0f, -90.0f, 0.35f);
            TUnk80195D50::ms_pSingleton->Unk7F1E0B30(this, 0x37, &avHands[1], 0, 1.0f, 16.0f, -90.0f, 0.35f);
        } else if (pFrame->m_strName == s_strAGorillaSmashImpact.m_oString) {
            Unk7F1A84E4();
        }
    }
}

// A stand-in for a stripped member: the original's .rodata has an
// unreferenced -1.0f after Unk7F080534's constants. The real body is unknown.
TSTRIPPED TFLOAT AGorilla::UnkStripped()
{
    return -1.0f;
}

TFLOAT AGorilla::Unk7F084634()
{
    return lbl_80195C4C;
}

void *AGorilla::Unk7F079730()
{
    AGorillaBehaviour *pBehaviour = (AGorillaBehaviour *)AGorillaBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (TUnk7F074AB4.h).
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AGorilla::Unk7F0797A4()
{
    AGorillaSchedule *pSchedule = (AGorillaSchedule *)AGorillaSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    // The six component pointers start at m_pMotor (TUnk7F074AB4.h).
    m_oComponents.Unk7F074AB4(pSchedule);
}

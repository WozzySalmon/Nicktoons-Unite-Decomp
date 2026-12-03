// Unit 0x7F0EB888-0x7F0ED2B0 (was game/Unk7F0EB888.cpp): APhaseSoldier,
// an AEnemy with two locator bones and a summon helper.
#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APhaseSoldier.h"
#include "game/TUnk80197CFC.h"
#include "game/ARandom.h"
#include "game/TUnk80195B64.h"
#include "game/APhaseSoldierBehaviour.h"
#include "game/APhaseSoldierSchedule.h"
#include "game/APhaseSoldierSummon.h"
#include "game/AAIPathFinder.h"
#include "game/AGndMotorComponent.h"
#include "game/AAISchedule.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk80195D40.h"
#include "game/TUnk80195C20.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRandom.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

extern TINT lbl_80195DB8 __asm__("lbl_80195DB8");
extern TPString8 lbl_8019714C __asm__("lbl_8019714C");
extern TPString8 lbl_80197150 __asm__("lbl_80197150");

extern TFLOAT Unk7F311134(TFLOAT a_fAngle);

static TPString8Static s_strPhaseSoldier = "phasesoldier";
static TPString8Static s_strIdleLP = "idle_lp";
static TPString8Static s_strIdle1 = "idle1";
static TPString8Static s_strWalkLP = "walk_lp";
static TPString8Static s_strRunLP = "run_lp";
static TPString8Static s_strFlinch = "flinch";
static TPString8Static s_strWave = "phasesoldier_wave";
static TPString8Static s_strStrike = "phasesoldier_strike";
static TPString8Static s_strSummon1 = "phasesoldier_summon1";
static TPString8Static s_strSummon2 = "phasesoldier_summon2";
static TPString8Static s_strSummon3 = "phasesoldier_summon3";
static TPString8Static s_strImpactStart = "ImpactStart";
static TPString8Static s_strImpactEnd = "ImpactEnd";
static TPString8Static s_strPunchImpact = "PunchImpact";
static TPString8Static s_strShockwave = "shockwave";
static TPString8Static s_strSoundImpact = "SoundImpact";

TDEFINE_CLASS(APhaseSoldier, AEnemy, 0x10000, 16);

APhaseSoldier::APhaseSoldier()
    : AEnemy(s_strPhaseSoldier.m_oString), m_iUnk40C(0), m_oSummon(this)
{
    Unk7F079494();
    Unk7F079564();
    Unk7F082720();

    AAIPathFinder *pPath = FindComponent<AAIPathFinder>();
    pPath->m_iUnk1C = 4;

    AGndMotorComponent *pMotor = FindComponent<AGndMotorComponent>();
    pMotor->Unk19(1.0f);
    Unk7F07A5C4(0);
    TVector4 oColour(0.2f, 0.6f, 0.2f, 1.0f);
    Unk7F082B04(oColour);

    m_fUnk148 = g_pUnk80195B64->m_pUnk0->m_fUnk8;
    m_fUnk14C = g_pUnk80195B64->m_pUnk0->m_fUnkC;

    TRef<AModelInstance> oModelRef = m_pAnimD0->GetModelRef();
    {
        TString8 sLeftLocator("ch_l_locator");
        m_iUnk404 = oModelRef->Unk7F05C1C0(sLeftLocator);
    }
    {
        TString8 sRightLocator("ch_r_locator");
        m_iUnk400 = oModelRef->Unk7F05C1C0(sRightLocator);
    }
    oModelRef->Unk7F05D870();
    m_iUnk300 &= ~8;
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(this, 0.85f);
    m_iUnk180 = g_pUnk80195B64->m_pUnk0->m_iUnk0;
    Unk7F0EC950(0);
}

APhaseSoldier::~APhaseSoldier()
{
}

APhaseSoldierBehaviour *APhaseSoldier::Unk7F0EBE84()
{
    return (APhaseSoldierBehaviour *)m_oComponents.m_pBehaviour;
}

APhaseSoldierBehaviour *APhaseSoldier::Unk7F079730()
{
    APhaseSoldierBehaviour *pBehaviour = (APhaseSoldierBehaviour *)APhaseSoldierBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&this->m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void APhaseSoldier::Unk7F0797A4()
{
    APhaseSoldierSchedule *pSchedule = (APhaseSoldierSchedule *)APhaseSoldierSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&this->m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void APhaseSoldier::Unk7F0BCCC0(TINT a_iUnk)
{
    AEnemy::Unk7F0BCCC0(a_iUnk);
    m_iUnk40C = 0;
    APhaseSoldierBehaviour *pBehaviour = Unk7F0EBE84();
    pBehaviour->Unk7F0EDCA8();
    Unk7F0EC950(0);
}

void APhaseSoldier::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AEnemy::Unk7F082B5C(a_fDeltaTime);
    ANTCharEntity *pChar = this;
    AEnemy *pEnemy = this;
    if (pEnemy->Unk7F084624() == 0x41) {
        TVector4 vZero = TVector4::VEC_ZERO;
        TVector4 vDir = Unk7F084050();
        TUnk80195B64A *pFloats = g_pUnk80195B64->m_pUnk0;
        pEnemy->Unk7F0C00D4(static_cast<ANTWorldEntity *>(this), 0x4C, 1, vZero, pFloats->m_fUnkC, Unk7F311134(pFloats->m_fUnk8));
    }
    APhaseSoldierSummon *pSummon = &m_oSummon;
    TBOOL bActive = pSummon->m_iUnk150 != 0;
    if (bActive)
        pSummon->APhaseSoldierSummon::Unk7F082B5C(a_fDeltaTime);
}

void APhaseSoldier::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk >= 6) {
        if (a_iUnk > 7) {
            if (a_iUnk == 0x68)
                AEnemy::Unk7F084650(a_pUnk, 0x68, a_pOut);
        } else if (m_iUnk408 != 3) {
            Unk7F0EC950(3);
            AAISchedule *pSchedule = this->FindComponent<AAISchedule>();
            pSchedule->Unk7F1C1548(4);
        }
    }
    if (m_iUnk408 == 3
        || (a_pUnk != TNULL && ((TObject *)a_pUnk)->GetClass()->IsA(&ANTCharEntity::ms_oClass)
            && (static_cast<ANTCharEntity *>(static_cast<TObject *>(a_pUnk)))->Unk7F0846BC())) {
        AEnemy::Unk7F084650(a_pUnk, a_iUnk, a_pOut);
    }
}

void APhaseSoldier::Unk7F084690()
{
    Unk7F0EC3C0();
    Unk7F0EC950(3);
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    static_cast<AEnemy *>(this)->Unk7F08461C(0);
    TVector4 vTransform = static_cast<AEnemy *>(this)->Unk7F0847A8();
    TString8 sEffect1("fx_phasesoldierexplosion");
    TString8 sEffect2("fx_phasesoldierexplosionadd");
    TVector4 oColour(0.607843f, 1.0f, 1.0f, 0.607843f);
    TUnk80195DB8::ms_pSingleton->Unk7F1FF90C(vTransform, lbl_80197150, lbl_8019714C,
                                               sEffect1, sEffect2, 0, oColour, 0, 0.6f);
    pChar->Unk7F084690();
}

void APhaseSoldier::Unk7F0EC274()
{
    if (!Unk7F0EC400())
        return;
    ANTCharEntity *pChar = this;
    TVector4 vDir = Unk7F084050();
    vDir.NormaliseXZ();
    vDir.w = 0.0f;
    vDir.Multiply(pChar->m_fUnk80);
    TMatrix44 oMatrix = pChar->Unk7F083F24();
    TQuaternion oQuat;
    oQuat.Unk7F293890(oMatrix);
    TINT iTarget = m_aiTargets604[ARandom::GetSingleton()->m_oRandom.GetInt(m_iTargetCount600)];
    APhaseSoldierBehaviour *pBehaviour = Unk7F0EBE84();
    TVector4 vPosition = m_vTranslation + vDir;
    TUnk7F0C4380 *pSummoned = TUnk80195AE0::ms_pSingleton->Unk7F0C4380(
        iTarget, vPosition, oQuat, 0, 0, TNULL, 2, 0, 1);
    pBehaviour->Unk7F0EDCCC(static_cast<APhaseSoldier *>(static_cast<void *>(pSummoned)));
}

void APhaseSoldier::Unk7F0EC3C0()
{
    APhaseSoldierSummon *pSummon = &m_oSummon;
    TBOOL bActive = pSummon->m_iUnk150 != 0;
    if (bActive)
        pSummon->APhaseSoldierSummon::Unk82();
}

TBOOL APhaseSoldier::Unk7F0EC400()
{
    static const TINT s_aiIds[4] = {0, 2, 1, 3};
    m_iTargetCount600 = 0;
    for (TUINT i = 0; i < 4; i++) {
        m_aiTargets604[i] = -1;
        if (TUnk80195AE0::ms_pSingleton->Unk7F0C4794(s_aiIds[i]) > 0) {
            m_aiTargets604[m_iTargetCount600] = s_aiIds[i];
            m_iTargetCount600 = m_iTargetCount600 + 1;
        }
    }
    TBOOL bResult = 0;
    if (m_iTargetCount600 != 0)
        bResult = 1;
    return bResult;
}

void APhaseSoldier::Unk7F07C2F0(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1B: Unk7F0BFAB4(s_strIdleLP.m_oString); break;
    case 0x41: Unk7F0BFAB4(s_strStrike.m_oString); break;
    case 0x43: Unk7F0BFAB4(s_strSummon1.m_oString); break;
    case 0x44: Unk7F0BFAB4(s_strSummon2.m_oString); break;
    case 0x45: Unk7F0BFAB4(s_strSummon3.m_oString); break;
    case 0x42: Unk7F0BFAB4(s_strWave.m_oString); break;
    case 0x83: Unk7F0BFAB4(s_strIdle1.m_oString); break;
    default: AEnemy::Unk7F07C2F0(a_iUnk); break;
    }
}

void APhaseSoldier::Unk7F084810(TINT a_iState, TFLOAT a_fTime)
{
    if (a_iState != static_cast<AEnemy *>(this)->Unk7F084624()) {
        switch (a_iState) {
        case 0x44:
            Unk7F0EC274();
            m_oSummon.Unk81();
            break;
        case 0x45: {
            APhaseSoldierSummon *pSummon = &m_oSummon;
            if ((TUINT)(pSummon->m_iUnk150 - 1) <= 1U)
                pSummon->APhaseSoldierSummon::Unk82();
            break;
        }
        }
        AEnemy::Unk7F084810(a_iState, a_fTime);
    }
}

void APhaseSoldier::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    ANTCharEntity *pChar = this;
    if (a_pBreakpoint->GetClass()->IsA(&AAnimationBreakpointFrame::ms_oClass)) {
        AAnimationBreakpointFrame *a_pFrame = static_cast<AAnimationBreakpointFrame *>(a_pBreakpoint);
        TRef<AModelInstance> oRef = pChar->m_pAnimD0->GetModelRef();
        AModelInstance *pModel = oRef.Get();
        TMatrix44 oMatrix;
        pModel->Unk7F05C25C(m_iUnk400, oMatrix);
        TVector4 oDir(oMatrix.m_f11, oMatrix.m_f21, oMatrix.m_f31, 1.0f);
        oDir.NormaliseXZ();
        oDir.Multiply(-5.0f);
        TUnk7F16D7CC *pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(5, oMatrix.GetTranslation(), oDir);
        if (pProjectile != TNULL)
            pProjectile->m_pUnkA4 = pChar;
        pModel->Unk7F05C25C(m_iUnk404, oMatrix);
        oDir.Set(oMatrix.m_f11, oMatrix.m_f21, oMatrix.m_f31, 1.0f);
        oDir.NormaliseXZ();
        oDir.Multiply(5.0f);
        pProjectile = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(5, oMatrix.GetTranslation(), oDir);
        if (pProjectile != TNULL)
            pProjectile->m_pUnkA4 = pChar;

        if (a_pFrame->m_strName == s_strImpactStart.m_oString) {
            m_iUnk40C = 1;
            return;
        }
        if (a_pFrame->m_strName == s_strImpactEnd.m_oString) {
            m_iUnk40C = 0;
            return;
        }
        if (a_pFrame->m_strName == s_strShockwave.m_oString) {
            TUnk80195D50::ms_pSingleton->Unk7F1E0B30(pChar, 0x4E, &this->m_vTranslation, 1,
                                      1.0f, 16.0f, -90.0f, 0.35f);
            return;
        }
        if (a_pFrame->m_strName == s_strSoundImpact.m_oString)
            Unk7F0BDF20(-1);
    }
}

void APhaseSoldier::Unk7F0EC950(TINT a_iState)
{
    {
        TRef<AModelInstance> oRef(static_cast<ANTWorldEntityAnimated *>(static_cast<ANTCharEntity *>(this))->m_pAnimD0->GetModelRef());
        oRef->Unk7F05C5A0(1.0f);
    }
    m_iUnk408 = a_iState;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    switch (a_iState) {
    case 1:
        if (pChar->m_pAnimD0->Unk7F020E64(s_strIdle1.m_oString) == 0
            && pChar->m_pAnimD0->Unk7F020E64(s_strIdleLP.m_oString) == 1) {
            TFLOAT fChance = ARandom::GetSingleton()->m_oRandom.GetFloat() * 10.0f;
            if (!(fChance >= 3.0f))
                pChar->m_pAnimD0->PlayAnimation(s_strIdle1.m_oString);
        }
        // fallthrough
    case 0:
        pChar->Unk7F07F678(0);
        static_cast<ANTWorldEntity *>(pChar)->m_oComponents.m_pMotor->m_iUnk38 = 0x10;
        static_cast<ANTWorldEntity *>(pChar)->m_iUnk24 = 0x50;
        pChar->Unk7F07F5BC(0);
        return;
    case 3:
        pChar->Unk7F07F678(0);
        static_cast<ANTWorldEntity *>(pChar)->m_oComponents.m_pMotor->m_iUnk38 = lbl_80197CF8 & ~0x10;
        static_cast<ANTWorldEntity *>(pChar)->m_iUnk24 = TUnk80197CFC::ms_iFlags | 8;
        pChar->Unk7F07F5BC(0);
        return;
    }
}

void *APhaseSoldier::Unk7F0803B8()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (static_cast<AEnemy *>(this)->Unk7F084624() != 0x42)
        return pChar->m_pUnk224;
    return TNULL;
}

TINT APhaseSoldier::Unk7F08470C()
{
    if (static_cast<AEnemy *>(this)->Unk7F084624() == 0x42)
        return 0;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    (void)pChar;
    TINT iResult = 0;
    if (!static_cast<AEnemy *>(this)->Unk7F0803B8() && AEnemy::Unk7F08470C())
        iResult = 1;
    return iResult;
}

void APhaseSoldier::Unk7F0BF248()
{
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (static_cast<AEnemy *>(this)->Unk7F0803B8() == TNULL)
        AEnemy::Unk7F0BF248();
}

void APhaseSoldier::Unk7F084708()
{
    APhaseSoldierSummon *pSummon = &m_oSummon;
    TBOOL bActive = pSummon->m_iUnk150 != 0;
    if (!bActive)
        return;
    if ((TUINT)(pSummon->m_iUnk150 - 1) > 1U)
        return;
    ANTCharEntity *pChar = static_cast<ANTCharEntity *>(this);
    if (static_cast<AEnemy *>(this)->Unk7F084624() == 0x44) {
      {
        TRef<AModelInstance> oRef = m_pAnimD0->GetModelRef();
        AModelInstance *pModel = oRef.Get();
        TMatrix44 oMatrix;
        pModel->Unk7F05C25C(m_iUnk404, oMatrix);
        TVector4 vPos = TVector4::VEC_ZERO;
        vPos.x += oMatrix.m_f11;
        vPos.y += oMatrix.m_f21;
        vPos.z += oMatrix.m_f31;
        pModel->Unk7F05C25C(m_iUnk400, oMatrix);
        vPos.x += oMatrix.m_f11;
        vPos.y += oMatrix.m_f21;
        vPos.z += oMatrix.m_f31;
        vPos.Divide(2.0f);
        pSummon->APhaseSoldierSummon::Unk7F084118(vPos);
        }
        pSummon->APhaseSoldierSummon::Unk7F083C50();
    } else {
        Unk7F0EC3C0();
    }
}

void APhaseSoldier::Unk7F0ECF1C(void *a_pUnk)
{
    static_cast<ANTCharEntity *>(this)->Unk7F084708();
}

inline TINT APhaseSoldier::Unk145() { return 0xD; }
inline TBOOL APhaseSoldier::Unk7F080464() { return TFALSE; }
inline TBOOL APhaseSoldier::Unk7F08046C() { return TFALSE; }
inline void APhaseSoldier::Unk7F0804C4()
{
    m_fUnk178 = g_pUnk80195B64->m_pUnk0->m_fUnk10;
}

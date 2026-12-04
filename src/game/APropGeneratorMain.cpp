// Unit 0x7F12C2EC-0x7F12F818 (was game/Unk7F12C2EC.cpp): APropGeneratorMain
// (include/game/APropGeneratorMain.h).

#include <new>
// The original's .rodata has TRenderName's "[ERROR]" message and the two
// TTextureFactory HAL names before this unit's strings.
#include "toshi/TTextureFactory.h"
#include "game/APropGeneratorMain.h"
#include "game/AAnimatableObject.h"
#include "game/ADamageBarrier.h"
#include "game/AIceCube.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1F6E64.h"
#include "game/TUnk80195960.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk8019599CObject4C.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk80195D14.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8.h"
#include "toshi/TRandom.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

// Free function in AWeaponGhostFist's unit (game/AWeaponGhostFist.h).
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
extern TPString8 lbl_80196F14 __asm__("lbl_80196F14");
extern TPString8 lbl_80196F18 __asm__("lbl_80196F18");
extern const TVector4 lbl_8012A6D0 __asm__("lbl_8012A6D0");
extern TPString8 lbl_8019703C __asm__("lbl_8019703C");

TDEFINE_CLASS(APropGeneratorMain, AWorldPropAnimated, 0x10000, 16);

APropGeneratorMain::APropGeneratorMain()
    : AWorldPropAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "dw_gen_main"))
    , m_oValue1FC(-0.5f, 0.0f)
    , m_oValue210(-1.0f, 0.0f)
    , m_oValue224(0.0f, 1.5f)
{
    TUtil::MemClear(m_apTargets170, 0x10);
    TUtil::MemClear(m_apszTargets180, 0x10);
    TUtil::MemClear(m_apBarriers190, 0x10);
    TUtil::MemClear(m_apszBarriers1A0, 0x10);

    m_iState1E0 = 2;
    m_iIndex1F8 = 0;
    m_fTimer1E4 = 0.0f;
    m_fTimer1E8 = 0.0f;
    m_fTimer1EC = 0.0f;
    m_fTimer1F0 = 0.0f;
    m_fTimer1F4 = 0.0f;
    m_fUnk238 = 0.0f;
    m_fUnk23C = 0.0f;
    m_fUnk240 = 0.0f;
    m_fUnk244 = 3.0f;
    m_iSaved258 = 0;
    m_pEffect1D8 = TNULL;
    m_pEffect1DC = TNULL;

    Unk7F08461C(1);
}

APropGeneratorMain::~APropGeneratorMain()
{
    TFree(m_apszTargets180[0]);
    TFree(m_apszBarriers1A0[0]);
    TFree(m_apszTargets180[1]);
    TFree(m_apszBarriers1A0[1]);
    TFree(m_apszTargets180[2]);
    TFree(m_apszBarriers1A0[2]);
    TFree(m_apszTargets180[3]);
    TFree(m_apszBarriers1A0[3]);
    if (m_pEffect1D8) {
        m_pEffect1D8->Unk7F22CF78();
        m_pEffect1D8 = TNULL;
    }
    if (m_pEffect1DC) {
        m_pEffect1DC->Unk7F22CF78();
        m_pEffect1DC = TNULL;
    }
    AModelInstance *pModel0 = m_aModels1B0[0];
    m_aModels1B0[0] = TNULL;
    if (pModel0)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel0);
    AModelInstance *pModel1 = m_aModels1B0[1];
    m_aModels1B0[1] = TNULL;
    if (pModel1)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel1);
    AModelInstance *pModel2 = m_aModels1B0[2];
    m_aModels1B0[2] = TNULL;
    if (pModel2)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel2);
    AModelInstance *pModel3 = m_aModels1B0[3];
    m_aModels1B0[3] = TNULL;
    if (pModel3)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel3);
    AModelInstance *pModel4 = m_aModels1B0[4];
    m_aModels1B0[4] = TNULL;
    if (pModel4)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel4);
    AModelInstance *pModel5 = m_aModels1B0[5];
    m_aModels1B0[5] = TNULL;
    if (pModel5)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel5);
    AModelInstance *pModel6 = m_aModels1B0[6];
    m_aModels1B0[6] = TNULL;
    if (pModel6)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel6);
    AModelInstance *pModel7 = m_aModels1B0[7];
    m_aModels1B0[7] = TNULL;
    if (pModel7)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel7);
    AModelInstance *pModel8 = m_aModels1B0[8];
    m_aModels1B0[8] = TNULL;
    if (pModel8)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel8);
    AModelInstance *pModel9 = m_aModels1B0[9];
    m_aModels1B0[9] = TNULL;
    if (pModel9)
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel9);
}
void APropGeneratorMain::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);
    Unk7F12DC20();

    m_fUnk23C = 3.0f;
    a_pProperties->Unk7F069C10(m_fUnk23C, "MaxChargeTime");
    m_fUnk240 = 0.0f;
    a_pProperties->Unk7F069C10(m_fUnk240, "MaxUnChargeTime");
    m_fUnk244 = 3.0f;
    a_pProperties->Unk7F069C10(m_fUnk244, "MaxUnChargeTimeSingle");

    TUnk7F0699C0 *pTargets = a_pProperties->Unk7F0699C0("GenMiniTargets");
    if (pTargets) {
        if (pTargets->m_iUnk08 == 7) {
            for (TINT i = 0; i < pTargets->m_iUnk0C && i < 0x20; i++) {
                const TCHAR *sz = pTargets->m_pUnk10[i];
                TINT iLen = TStringManager::String8Length(sz);
                m_apszTargets180[i] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
                TStringManager::String8Copy(m_apszTargets180[i], sz);
                m_apszTargets180[i][iLen] = 0;
            }
        } else {
            const TCHAR *sz = pTargets->m_pUnk10[0];
            TINT iLen = TStringManager::String8Length(sz);
            m_apszTargets180[0] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
            TStringManager::String8Copy(m_apszTargets180[0], sz);
            m_apszTargets180[0][iLen] = 0;
        }
    }
    TUnk7F0699C0 *pBarriers = a_pProperties->Unk7F0699C0("DamageBarriers");
    if (pBarriers) {
        if (pBarriers->m_iUnk08 == 7) {
            for (TINT i = 0; i < pBarriers->m_iUnk0C && i < 0x20; i++) {
                const TCHAR *sz = pBarriers->m_pUnk10[i];
                TINT iLen = TStringManager::String8Length(sz);
                m_apszBarriers1A0[i] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
                TStringManager::String8Copy(m_apszBarriers1A0[i], sz);
                m_apszBarriers1A0[i][iLen] = 0;
            }
        } else {
            const TCHAR *sz = pBarriers->m_pUnk10[0];
            TINT iLen = TStringManager::String8Length(sz);
            m_apszBarriers1A0[0] = (TCHAR *)TMalloc(iLen + 1, TNULL, TNULL, -1);
            TStringManager::String8Copy(m_apszBarriers1A0[0], sz);
            m_apszBarriers1A0[0][iLen] = 0;
        }
    }
}

void APropGeneratorMain::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    Unk7F12F3F4(0);
    m_pAnimD0->KillAllAnimations();
    m_iState1E0 = 0;
    Unk7F12E540();
    Unk7F08461C(0);
    Unk7F0823C4(TFALSE);
    m_pUnk38->Unk7F1FD024();

    TUnk80195DB8 *pMgr = TUnk80195DB8::ms_pSingleton;
    TVector4 oPos = Unk7F0847A8();
    {
        TString8 str1("fx_ddaytrooperexplosion");
        TString8 str2("fx_ddaytrooperexplosionadd");
        TVector4 oVec(0.992157f, 0.55686f, 0.298039f, 1.0f);
        pMgr->Unk7F1FF90C(oPos, lbl_80196F18, lbl_80196F14, str1, str2, 0, oVec, 1, 1.0f);
    }
    TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.05f, 2.0f);
}

void APropGeneratorMain::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_pUnkCC == (void *)2)
        return;
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);
    TFLOAT fScale;
    TBOOL bSkip = TFALSE;
    if (Unk7F084614() && m_iState1E0 != 3) {
        TBOOL bNear = TFALSE;
        for (TINT i = 0; i < 4; i++) {
            APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
            if (!pPlayer || pPlayer->Unk7F080388() != 1)
                continue;
            TFLOAT fDz = pPlayer->m_vTranslation.z - m_vTranslation.z;
            TFLOAT fDx = pPlayer->m_vTranslation.x - m_vTranslation.x;
            TFLOAT fDistSq = fDx * fDx + fDz * fDz;
            if (TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnkA8 <= fDistSq) {
                bNear = TTRUE;
                break;
            }
        }
        if (bNear) {
            m_fUnk238 += a_fDeltaTime;
            fScale = (1.0f - Unk7F312390(m_fUnk238 * lbl_801984D0)) * 0.5f;
        } else if (m_fUnk238 != 0.0f) {
            m_fUnk238 += a_fDeltaTime;
            fScale = (1.0f - Unk7F312390(m_fUnk238 * lbl_801984D0)) * 0.5f;
            if (!(fScale > 0.1f)) {
                m_fUnk238 = 0.0f;
                bSkip = TTRUE;
            }
        } else {
            m_fUnk238 = 0.0f;
        }
    } else {
        fScale = 0.0f;
        m_fUnk238 = 0.0f;
    }
    if (!bSkip) {
        TVector4 oScale;
        if (fScale != 0.0f)
            oScale.Multiply(lbl_8012A6D0, fScale);
        else
            oScale = TVector4::VEC_ZERO;
        if (m_pAnimD0->GetModelInstance()) {
            TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
            ref->Unk7F05D2F0(oScale);
        }
    }
    if (m_iState1E0 == 0)
        return;
    if (m_iState1E0 == 3) {
        if (m_pUnk38 && m_pUnk38->m_iUnk230 == 2 && m_pUnk38->m_oUnk100.m_fUnk38 > 0.7f)
            m_pUnk38->Unk7F1FD024();
        return;
    }
    m_oValue224.Unk7F1F6ED4(a_fDeltaTime);
    if (m_aModels1B0[4])
        m_aModels1B0[4]->Unk7F05CFAC(0, 0, m_oValue224.m_fUnk0, m_oValue224.m_fUnk4);
    m_fTimer1F4 -= a_fDeltaTime;
    if (!(m_fTimer1F4 > 0.0f)) {
        if (m_aModels1B0[2])
            m_aModels1B0[2]->Unk7F05C010(0);
        m_fTimer1F4 = 0.0f;
    } else if (m_aModels1B0[2]) {
        m_aModels1B0[2]->Unk7F05C5A0(2.0f * m_fTimer1F4);
    }
    if (m_iState1E0 == 1) {
        m_fTimer1E4 += a_fDeltaTime;
        Unk7F12F144(a_fDeltaTime);
        if (!(m_fTimer1E4 > m_fUnk23C)) {
            if (m_iSaved258 == 1 && m_iIndex1F8 == 0)
                Unk7F12D9A8(0);
            return;
        }
        m_iState1E0 = 2;
        m_fTimer1E8 = 0.0f;
        Unk7F12F3F4(1);
        if (m_iSaved258 == 1 && m_iIndex1F8 == 0)
            Unk7F12D9A8(0);
    }
    if (m_iState1E0 == 2) {
        TINT iCount = Unk7F12F624();
        m_fTimer1E8 += a_fDeltaTime;
        if (!(iCount == 1 || m_fTimer1E8 > m_fUnk240)) {
            if (iCount != 1 && m_fTimer1E8 > m_fUnk244)
                return;
        }
        m_iState1E0 = 1;
        m_fTimer1E4 = 0.0f;
        m_iIndex1F8++;
        if (m_iIndex1F8 >= iCount)
            m_iIndex1F8 = 0;
        Unk7F12E6C4();
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x7F, m_vTranslation.AsVector3(), -1.0f);
    }
}

void APropGeneratorMain::Unk7F084714(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        m_iState1E0 = 3;
        Unk7F12F3F4(0);
        m_pAnimD0->KillAllAnimations();
        TINT iTarget = m_iIndex1F8;
        ANTCharEntity **ppTargets = m_apTargets170;
        ppTargets += iTarget;
        (*ppTargets)->Unk7F0803C0();
        Unk7F12D944(0);
        if (m_apBarriers190[m_iIndex1F8])
            m_apBarriers190[m_iIndex1F8]->Unk7F15E184(0);
    } else {
        Unk7F12D944(1);
        if (m_iState1E0 != 0) {
            m_iState1E0 = 2;
            m_pAnimD0->PlayAnimation(m_strUnkEC);
            Unk7F12D9A8(1);
        }
    }
}

void APropGeneratorMain::Unk7F12D944(TINT a_iUnk)
{
    ANTCharEntity **pp = m_apTargets170;
    for (TINT i = 4; i != 0; i--) {
        ANTCharEntity *p = *pp++;
        if (p)
            p->Unk7F0803CC();
    }
}

void APropGeneratorMain::Unk7F12D9A8(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        TINT iIndex = m_iIndex1F8;
        TFLOAT fTmp = m_fUnk244;
        TFLOAT fA = m_fUnk23C;
        TFLOAT fB = m_fUnk240;
        m_fUnk244 = 0.0f;
        m_iSaved258 = a_iUnk;
        m_iSaved254 = iIndex;
        m_fSaved248 = fA;
        m_fSaved24C = fB;
        m_fSaved250 = fTmp;
        m_iIndex1F8 = 0;
        m_fUnk23C = 0.1f;
        m_fUnk240 = 0.0f;
        return;
    }
    TFLOAT fA = m_fSaved248;
    TFLOAT fB = m_fSaved24C;
    TFLOAT fTmp = m_fSaved250;
    m_iIndex1F8 = 0;
    m_fUnk244 = fTmp;
    m_fUnk23C = fA;
    m_fUnk240 = fB;
    m_iSaved258 = 0;
}

void APropGeneratorMain::Unk7F083C50()
{
    if (m_aModels1B0[2])
        m_aModels1B0[2]->Unk7F05D8B4();
}

void APropGeneratorMain::Unk7F12DA50()
{
    ANTWorldEntityAnimated::Unk7F084654();
    TString8 strTarget;
    TString8 strBarrier;
    for (TINT i = 0; i < 4; i++) {
        {
            TString8 strTmp = Unk7F12E568(i);
            strTarget = strTmp;
        }
        {
            TString8 strTmp = Unk7F12E5C0(i);
            strBarrier = strTmp;
        }
        if (strTarget.Length() != 0) {
            TPString8 pstrTarget = TPString8::Create(TUnk80196050::GetTPString8Pool(), strTarget);
            TPString8 pstrBarrier = TPString8::Create(TUnk80196050::GetTPString8Pool(), strBarrier);
            ANTWorldEntity *pTarget = ANTWorldEntity::Unk7F0835F0(pstrTarget);
            ANTWorldEntity *pBarrier = ANTWorldEntity::Unk7F0835F0(pstrBarrier);
            if (pTarget) {
                pTarget->Unk7F084654();
                Unk7F12E618(pTarget, i);
                if (pBarrier)
                    Unk7F12E628(pBarrier, i);
            }
        }
    }
}

void APropGeneratorMain::Unk7F12DC20()
{
    if (!m_aModels1B0[0]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatordischarge");
            m_aModels1B0[0] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[0]->Unk7F05C010(0);
        m_aModels1B0[0]->Unk7F05C808();
        m_aModels1B0[0]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels1B0[0]->Unk7F05CEC8(0, 0);
        m_aModels1B0[0]->Unk7F05CD80(0);
    }
    if (!m_aModels1B0[1]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatordischargeadd");
            m_aModels1B0[1] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[1]->Unk7F05C010(0);
        m_aModels1B0[1]->Unk7F05C808();
        m_aModels1B0[1]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels1B0[1]->Unk7F05CEC8(0, 0);
        m_aModels1B0[0]->Unk7F05CD80(0);
    }
    if (!m_aModels1B0[2]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorglow");
            m_aModels1B0[2] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[2]->Unk7F05C010(0);
        m_aModels1B0[2]->Unk7F05C808();
        m_aModels1B0[2]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels1B0[2]->m_uiUnk14 |= 0x10;
    }
    if (!m_aModels1B0[3]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorlightspot");
            m_aModels1B0[3] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[3]->Unk7F05C010(0);
        m_aModels1B0[3]->Unk7F05C808();
        m_aModels1B0[3]->Unk7F05BBDC(TMatrix44::IDENTITY);
        AModelInstance *pModel = m_aModels1B0[3];
        TVector4 oVec(0.0f, 0.0f, 0.0f, 5.0f);
        pModel->Unk7F05D2F0(oVec);
    }
    if (!m_aModels1B0[4]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorlightspotsmall");
            m_aModels1B0[4] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[4]->Unk7F05C010(0);
        m_aModels1B0[4]->Unk7F05C808();
        m_aModels1B0[4]->Unk7F05BBDC(TMatrix44::IDENTITY);
        TVector4 oVec(0.0f, 0.0f, 0.0f, 5.0f);
        m_aModels1B0[4]->Unk7F05D2F0(oVec);
    }
    if (!m_aModels1B0[5]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorpillarcharge");
            m_aModels1B0[5] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[5]->Unk7F05C010(0);
        m_aModels1B0[5]->Unk7F05C808();
        m_aModels1B0[5]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels1B0[5]->Unk7F05CEC8(0, 0);
    }
    if (!m_aModels1B0[6]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorspherecharge");
            m_aModels1B0[6] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[6]->Unk7F05C010(0);
        m_aModels1B0[6]->Unk7F05C808();
        m_aModels1B0[6]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels1B0[6]->Unk7F05CEC8(0, 0);
    }
    if (!m_aModels1B0[7]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorspherecharge");
            m_aModels1B0[7] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[7]->Unk7F05C010(0);
        m_aModels1B0[7]->Unk7F05C808();
        m_aModels1B0[7]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels1B0[7]->Unk7F05CEC8(0, 0);
    }
    if (!m_aModels1B0[8]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorimpact");
            m_aModels1B0[8] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[8]->Unk7F05C010(0);
        m_aModels1B0[8]->Unk7F05C808();
        m_aModels1B0[8]->Unk7F05BBDC(TMatrix44::IDENTITY);
    }
    if (!m_aModels1B0[9]) {
        TUnk7F05EF50 *pManager = TUnk7F05EF50::ms_pSingleton;
        {
            TString8 str("fx_generatorimpactsmall");
            m_aModels1B0[9] = pManager->Unk7F05F25C(str);
        }
        m_aModels1B0[9]->Unk7F05C010(0);
        m_aModels1B0[9]->Unk7F05C808();
        m_aModels1B0[9]->Unk7F05BBDC(TMatrix44::IDENTITY);
    }
}
void APropGeneratorMain::Unk7F12E540() { Unk7F13F230(this); }

TString8 APropGeneratorMain::Unk7F12E568(TINT a_iIndex) const
{
    TCHAR *const *papsz = m_apszTargets180;
    papsz += a_iIndex;
    if (!*papsz)
        return TString8();
    return TString8(*papsz);
}

TString8 APropGeneratorMain::Unk7F12E5C0(TINT a_iIndex) const
{
    TCHAR *const *papsz = m_apszBarriers1A0;
    papsz += a_iIndex;
    if (!*papsz)
        return TString8();
    return TString8(*papsz);
}

void APropGeneratorMain::Unk7F12E618(ANTWorldEntity *a_pEntity, TINT a_iIndex)
{
    ANTCharEntity **pp = m_apTargets170;
    pp += a_iIndex;
    *pp = (ANTCharEntity *)a_pEntity;
}

void APropGeneratorMain::Unk7F12E628(ANTWorldEntity *a_pEntity, TINT a_iIndex)
{
    ADamageBarrier **pp = m_apBarriers190;
    pp += a_iIndex;
    *pp = (ADamageBarrier *)a_pEntity;
}

TINT APropGeneratorMain::Unk7F12E638()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        if (m_apTargets170[i] && m_apTargets170[i]->Unk7F084614()) {
            if (iCount == m_iIndex1F8)
                return i;
            iCount++;
        }
    }
    return 0;
}

void APropGeneratorMain::Unk7F12E6C4()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apBarriers190[i])
            m_apBarriers190[i]->Unk7F15E184(0);
    }
    TINT iIndex = Unk7F12E638();
    ANTCharEntity *pTarget = m_apTargets170[iIndex];
    pTarget->Unk7F0803C0();
    if (m_apBarriers190[iIndex])
        m_apBarriers190[iIndex]->Unk7F15E184(1);

    if (pTarget == TNULL) {
        if (m_pEffect1D8) {
            m_pEffect1D8->Unk7F22CF48(0, 1);
            m_pEffect1D8 = TNULL;
        }
        if (m_pEffect1DC) {
            m_pEffect1DC->Unk7F22CF48(0, 1);
            m_pEffect1DC = TNULL;
        }
        return;
    }

    if (m_aModels1B0[5]) {
        m_aModels1B0[5]->Unk7F05BEC0(m_vTranslation);
        m_aModels1B0[5]->Unk7F05C010(1);
    }
    if (m_aModels1B0[3]) {
        m_aModels1B0[3]->Unk7F05BEC0(m_vTranslation);
        m_aModels1B0[3]->Unk7F05C010(1);
    }
    TVector4 oDir(pTarget->m_vTranslation.x - m_vTranslation.x,
                  pTarget->m_vTranslation.y - m_vTranslation.y,
                  pTarget->m_vTranslation.z - m_vTranslation.z,
                  pTarget->m_vTranslation.w);
    oDir.Normalise();
    TMatrix44 mLocal;
    for (TINT i = 0; i < 2; i++) {
        mLocal = TMatrix44::IDENTITY;
    }
    mLocal.Unk7F2933F8(oDir, TVector4::VEC_POSY);
    TVector4 oNeg; oNeg.Multiply(mLocal.AsBasisVector4(BASISVECTOR_RIGHT), -1.0f);
    TMatrix44 m2;
    for (TINT i = 0; i < 2; i++) {
        m2 = TMatrix44::IDENTITY;
    }
    m2.AsBasisVector4(BASISVECTOR_RIGHT) = oNeg;
    m2.AsBasisVector4(BASISVECTOR_UP) = mLocal.AsBasisVector4(BASISVECTOR_RIGHT);
    m2.AsBasisVector4(BASISVECTOR_FORWARD) = mLocal.AsBasisVector4(BASISVECTOR_UP);
    m2.AsBasisVector4(BASISVECTOR_TRANSLATION) = mLocal.AsBasisVector4(BASISVECTOR_FORWARD);
    TVector4 oPos = m_vTranslation;

    AModelInstance *pModel = TNULL;
    if (m_pAnimD0->GetModelInstance())
        pModel = m_pAnimD0->GetModelInstance();
    TString8 str1("locator_02");
    TINT iBone = pModel->Unk7F05C1C0(str1);
    m2 = TMatrix44::IDENTITY;
    pModel->Unk7F05C25C(iBone, m2);

    TVector4 oPos2 = oPos;
    if (m_aModels1B0[2]) {
        m_aModels1B0[2]->Unk7F05BEC0(oPos2);
        m_aModels1B0[2]->Unk7F05C010(1);
    }
    if (m_aModels1B0[6]) {
        m_aModels1B0[6]->Unk7F05BBDC(mLocal);
        m_aModels1B0[6]->Unk7F05C010(1);
        TString8 str2("dummy01");
        TINT iBone2 = m_aModels1B0[6]->Unk7F05C1C0(str2);
        m2 = TMatrix44::IDENTITY;
        m_aModels1B0[6]->Unk7F05C25C(iBone2, m2);
        TVector4 oFrom = oPos2;
        oFrom.w = 1.0f;
        TVector4 oTo = mLocal.AsBasisVector4(BASISVECTOR_RIGHT);
        oTo.w = 1.0f;
        m_pEffect1D8 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019703C, oTo, oFrom, 1);
    }
    TVector4 oNeg2;
    oNeg2.Multiply(mLocal.AsBasisVector4(BASISVECTOR_RIGHT), -1.0f);
    mLocal.AsBasisVector4(BASISVECTOR_RIGHT) = oNeg2;
    mLocal.AsBasisVector4(BASISVECTOR_UP) = mLocal.AsBasisVector4(BASISVECTOR_UP);
    mLocal.AsBasisVector4(BASISVECTOR_FORWARD) = mLocal.AsBasisVector4(BASISVECTOR_FORWARD);
    mLocal.AsBasisVector4(BASISVECTOR_TRANSLATION) = mLocal.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 oPos3 = pTarget->m_vTranslation;

    if (m_aModels1B0[4]) {
        m_aModels1B0[4]->Unk7F05BBDC(mLocal);
        m_aModels1B0[4]->Unk7F05C010(1);
    }
    if (m_aModels1B0[8]) {
        m_aModels1B0[8]->Unk7F05BBDC(mLocal);
        m_aModels1B0[8]->Unk7F05C010(1);
        TString8 str3("dummy01");
        TINT iBone3 = m_aModels1B0[8]->Unk7F05C1C0(str3);
        m2 = TMatrix44::IDENTITY;
        m_aModels1B0[8]->Unk7F05C25C(iBone3, m2);
        TVector4 oFrom2 = oPos3;
        oFrom2.w = 1.0f;
        TVector4 oTo2 = mLocal.AsBasisVector4(BASISVECTOR_RIGHT);
        oTo2.w = 1.0f;
        m_pEffect1DC = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_8019703C, oFrom2, oTo2, 1);
    }
    m_fTimer1F0 = 0.0f;
    m_fTimer1EC = 0.0f;
}

void APropGeneratorMain::Unk7F12F144(TFLOAT a_fDeltaTime)
{
    m_oValue1FC.Unk7F1F6ED4(a_fDeltaTime);
    m_oValue210.Unk7F1F6ED4(a_fDeltaTime);
    if (m_aModels1B0[0])
        m_aModels1B0[0]->Unk7F05CFAC(0, 0, m_oValue1FC.m_fUnk0, m_oValue1FC.m_fUnk4);
    if (m_aModels1B0[1])
        m_aModels1B0[1]->Unk7F05CFAC(0, 0, m_oValue210.m_fUnk0, m_oValue210.m_fUnk4);
    if (m_aModels1B0[3] && m_aModels1B0[4]) {
        m_fTimer1EC += a_fDeltaTime;
        if (m_fTimer1EC > 0.0f) {
            TFLOAT fRand = ARandom::ms_pSingleton->m_oRandom.GetFloat();
            TFLOAT f1 = fRand * 0.25f + 0.75f;
            TFLOAT f2 = fRand * 0.05f + 1.0f;
            m_aModels1B0[3]->Unk7F05C5A0(f1);
            m_aModels1B0[3]->m_vUnk20.Set(f2, f2, f2, 1.0f);
            m_aModels1B0[3]->m_vUnk20.Set(f2, f2, f2, 1.0f);
            m_aModels1B0[4]->Unk7F05C5A0(f1);
            m_aModels1B0[4]->m_vUnk20.Set(f2, f2, f2, 1.0f);
            m_aModels1B0[4]->m_vUnk20.Set(f2, f2, f2, 1.0f);
            m_fTimer1EC = 0.0f;
        }
    }
    if (m_aModels1B0[6] && m_aModels1B0[7]) {
        m_fTimer1F0 += a_fDeltaTime;
        if (m_fTimer1F0 > 0.0f) {
            TFLOAT f = (1.0f - 0.8f) * ARandom::ms_pSingleton->m_oRandom.GetFloat() + 0.8f;
            m_aModels1B0[6]->Unk7F05C5A0(f);
            m_aModels1B0[7]->Unk7F05C5A0(f);
            m_fTimer1F0 = 0.0f;
        }
    }
}

void APropGeneratorMain::Unk7F12F3F4(TINT a_iUnk)
{
    TINT iIndex = Unk7F12E638();
    m_apTargets170[iIndex]->Unk7F0803C0();
    if (m_apBarriers190[iIndex])
        m_apBarriers190[iIndex]->Unk7F15E184(0);
    if (m_aModels1B0[5]) m_aModels1B0[5]->Unk7F05C010(0);
    if (m_aModels1B0[3]) m_aModels1B0[3]->Unk7F05C010(0);
    if (m_aModels1B0[0]) m_aModels1B0[0]->Unk7F05C010(0);
    if (m_aModels1B0[1]) m_aModels1B0[1]->Unk7F05C010(0);
    if (m_aModels1B0[2]) m_aModels1B0[2]->Unk7F05C010(0);
    if (m_aModels1B0[8]) m_aModels1B0[8]->Unk7F05C010(0);
    if (m_aModels1B0[4]) m_aModels1B0[4]->Unk7F05C010(0);
    if (m_aModels1B0[9]) m_aModels1B0[9]->Unk7F05C010(0);
    if (m_pEffect1D8) {
        m_pEffect1D8->Unk7F22CF48(0, 1);
        m_pEffect1D8 = TNULL;
    }
    if (m_pEffect1DC) {
        m_pEffect1DC->Unk7F22CF48(0, 1);
        m_pEffect1DC = TNULL;
    }
    if (m_aModels1B0[6] != TNULL) {
        TMatrix44 mat = TMatrix44::IDENTITY;
        m_aModels1B0[6]->Unk7F05BDBC(mat);
        m_aModels1B0[7]->Unk7F05BBDC(mat);
        m_aModels1B0[6]->Unk7F05C010(0);
        if (a_iUnk == 1) {
            m_aModels1B0[7]->Unk7F05C010(1);
            m_fTimer1F4 = 0.5f;
        } else {
            m_aModels1B0[7]->Unk7F05C010(0);
            m_fTimer1F4 = 0.0f;
        }
    }
}

TINT APropGeneratorMain::Unk7F12F624()
{
    TINT iCount = 0;
    for (TINT i = 4; i != 0; i--) {
        if (m_apTargets170[4 - i] && m_apTargets170[4 - i]->Unk7F084614())
            iCount++;
    }
    return iCount;
}

void APropGeneratorMain::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iState1E0 == 3 && m_pUnk38) {
        m_pUnk38->Unk7F1FD024();
        m_pUnk38 = TNULL;
    }
}

void APropGeneratorMain::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (m_iState1E0 != 0)
        ANTWorldEntity::Unk7F0836B8(a_rObject, a_pUnk, a_pUnk2, TNULL);
}

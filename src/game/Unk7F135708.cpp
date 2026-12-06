// Unit 0x7F135708-0x7F1375A0: APropShieldGenerator
// (include/game/APropShieldGenerator.h).

#include <new>
#include "game/APropShieldGenerator.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F069E78.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ATimmyWeapon.h"
#include "game/AShieldCalamitous.h"
#include "game/AShieldCalamitousVlad.h"
#include "game/AShieldCalamitousPlankton.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk80195B1C.h"
#include "toshi/TEvent.h"
#include "toshi/TStringManager.h"

TFLOAT sinf(TFLOAT a_fValue) __asm__("fn_7F312518");
TBOOL Unk7F084F6C(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("Unk7F084F6C__22ANTWorldEntityAnimatedPvN21");
TDEFINE_CLASS(APropShieldGenerator, AWorldPropAnimated, 0x10000, 16);

APropShieldGenerator::APropShieldGenerator()
    : AWorldPropAnimated(),
      m_oUnk190(1.0f, 1.0f),
      m_oUnk1A4(1.0f, 1.0f)
{
    m_iUnk170 = 0;
    m_iUnk174 = 0;
    m_apUnk1B8[0] = TNULL;
    m_apUnk1B8[1] = TNULL;
    m_fUnk1C0 = 1.0f;
    m_fUnk1C4 = 1.0f;
    m_pUnk1C8 = TNULL;
    m_iUnk1CC = 0;
    m_iUnk1D0 = 0;
    m_pUnk1D4 = TNULL;
    m_iUnk1D8 = 0;
}

APropShieldGenerator::~APropShieldGenerator()
{
    if (m_pUnk178) {
        AModelInstance *pModel = m_pUnk178.Get();
        m_pUnk178 = TNULL;
        TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F410(pModel);
    }

    if (m_pUnk17C) {
        AModelInstance *pModel = m_pUnk17C.Get();
        m_pUnk17C = TNULL;
        TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F410(pModel);
    }

    if (m_pUnk180) {
        AModelInstance *pModel = m_pUnk180.Get();
        m_pUnk180 = TNULL;
        TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F410(pModel);
    }

    if (m_pUnk184) {
        AModelInstance *pModel = m_pUnk184.Get();
        m_pUnk184 = TNULL;
        TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F410(pModel);
    }

    if (m_apUnk188[0]) {
        AModelInstance *pModel = m_apUnk188[0].Get();
        m_apUnk188[0] = TNULL;
        TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F410(pModel);
    }

    if (m_apUnk188[1]) {
        AModelInstance *pModel = m_apUnk188[1].Get();
        m_apUnk188[1] = TNULL;
        TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F410(pModel);
    }

    delete m_pUnk1C8;
}

void APropShieldGenerator::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TPString8 oType;
    a_pProperties->Unk7F06A0D4(oType, "Type");
    const TString8 *pType = oType.m_pPtr ? &oType.m_pPtr->m_oString : &TPString8::ms_sEmpty;
    TString8 strType(pType->m_pBuffer);
    strType = strType.MakeLower();
    Unk7F136F08(strType);

    if (m_iUnk174 == 0)
        return;

    TString8 strTerminal = "powersourceterminal_" + strType;
    strType += "powersource";
    TString8 strAdd = ("fx_" + strType) + "add";
    TString8 strGlow = ("fx_" + strType) + "glow";
    TString8 strPulse = ("fx_" + strType) + "pulse";
    TString8 strPulseAdd = ("fx_" + strType) + "pulseadd";

    void *pFound;
    {
        TPString8 oTerminal = TPString8::Create(TUnk80196050::GetTPString8Pool(), strTerminal);
        pFound = TUnk80195678::ms_pSingleton->Unk7F021938(&oTerminal);
    }
    if (pFound == TNULL)
        m_pAnimD0 = TUnk80195678::ms_pSingleton->Unk7F021524(strTerminal.m_pBuffer, (TINT)this, 0);
    else
        m_pAnimD0 = TUnk80195678::ms_pSingleton->Unk7F02149C(pFound, (TINT)this, 0);

    {
        TRef<AModelInstance> refModel = m_pAnimD0->GetModelRef();
        m_oListenerD4.Connect(&refModel->m_oEmitter8, this, Unk7F084F6C, 0);
    }

    Unk7F08461C(1);

    if (!m_pUnk178) {
        m_pUnk178 = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(strAdd);
        m_pUnk178->Unk7F05C808();
        m_pUnk178->Unk7F05C010(1);
        m_pUnk178->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_pUnk178->Unk7F05CEC8(0, 0);
    }
    if (!m_pUnk17C) {
        m_pUnk17C = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(strGlow);
        m_pUnk17C->Unk7F05C808();
        m_pUnk17C->Unk7F05C010(1);
        m_pUnk17C->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_pUnk17C->Unk7F05CEC8(0, 0);
    }
    if (!m_pUnk180) {
        m_pUnk180 = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(strPulse);
        m_pUnk180->Unk7F05C808();
        m_pUnk180->Unk7F05C010(1);
        m_pUnk180->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_pUnk180->Unk7F05CEC8(0, 0);
        m_pUnk180->m_uiUnk14 |= 0x10;
        m_pUnk180->Unk7F05D584(TVector4::VEC_NEGY);
    }
    if (!m_pUnk184) {
        m_pUnk184 = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(strPulseAdd);
        m_pUnk184->Unk7F05C808();
        m_pUnk184->Unk7F05C010(1);
        m_pUnk184->Unk7F05BBDC(TMatrix44::IDENTITY);
    }
    if (!m_apUnk188[0]) {
        m_apUnk188[0] = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(strAdd);
        m_apUnk188[0]->Unk7F05C808();
        m_apUnk188[0]->Unk7F05C010(1);
        m_apUnk188[0]->Unk7F05BBDC(TMatrix44::IDENTITY);
    }
    if (!m_apUnk188[1]) {
        m_apUnk188[1] = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F25C(strAdd);
        m_apUnk188[1]->Unk7F05C808();
        m_apUnk188[1]->Unk7F05C010(1);
        m_apUnk188[1]->Unk7F05BBDC(TMatrix44::IDENTITY);
    }

    TMatrix44 mBone = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> refAnimModel = m_pAnimD0->GetModelRef();
        TString8 strBone("dummy02");
        TINT iBone = refAnimModel->Unk7F05C1C0(strBone);
        refAnimModel->Unk7F05C214(iBone, mBone);
    }

    TVector4 vShieldPosition = mBone.GetTranslation();
    TFLOAT fY = vShieldPosition.y;
    vShieldPosition.y = -vShieldPosition.z - ms_fUnk80198384;
    vShieldPosition.z = fY;

    switch (m_iUnk174) {
    case 1:
        m_oUnk190.Set(1.0f, 0.0f);
        m_oUnk1A4.Set(1.5f, 0.0f);
        if (m_pUnk17C)
            m_pUnk17C->Unk7F05CD80(1);
        m_pUnk1C8 = new AShieldCalamitousVlad(0, vShieldPosition);
        break;
    case 2:
        m_oUnk190.Set(1.0f, 0.0f);
        m_oUnk1A4.Set(1.5f, 0.0f);
        m_pUnk1C8 = new AShieldCalamitousPlankton(this, vShieldPosition);
        break;
    case 4:
        m_oUnk190.Set(0.0f, 1.0f);
        m_oUnk1A4.Set(0.0f, 1.5f);
        m_pUnk1C8 = new AShieldCalamitousCrocker(this, vShieldPosition);
        break;
    case 3:
        if (m_pUnk178) {
            m_pUnk178->m_uiUnk14 |= 0x10;
            m_pUnk178->Unk7F05D584(TVector4::VEC_NEGY);
        }
        if (m_pUnk17C) {
            m_pUnk17C->m_uiUnk14 |= 0x10;
            m_pUnk17C->Unk7F05D584(TVector4::VEC_NEGY);
        }
        m_oUnk190.Set(-0.5f, 0.0f);
        m_oUnk1A4.Set(-1.0f, 0.0f);
        m_pUnk1C8 = new AShieldCalamitous(this, vShieldPosition);
        break;
    }

    Unk7F08461C(1);
    if (m_pUnk1C8)
        m_pUnk1C8->Unk7F1ECAC4();

    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TVector4 vColour(1.7f, 1.7f, 1.7f, 1.0f);
    Unk7F082B04(vColour);
    Unk7F0827A0();
    if (m_pUnk20)
        m_pUnk20->m_vUnk20 = vColour;

    {
        TRef<AModelInstance> refAnimModel = m_pAnimD0->GetModelRef();
        refAnimModel->Unk7F05D0AC();
    }
}

void APropShieldGenerator::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);

    if (m_pUnk178)
        m_pUnk178->Unk7F05BEC0(a_rcPosition);
    if (m_pUnk17C)
        m_pUnk17C->Unk7F05BEC0(a_rcPosition);
    if (m_pUnk180)
        m_pUnk180->Unk7F05BEC0(a_rcPosition);
    if (m_pUnk184)
        m_pUnk184->Unk7F05BEC0(a_rcPosition);
    if (m_apUnk188[0])
        m_apUnk188[0]->Unk7F05BEC0(a_rcPosition);
    if (m_apUnk188[1]) {
        TVector4 vPosition = a_rcPosition;
        vPosition.y += -3.0f;
        m_apUnk188[1]->Unk7F05BEC0(vPosition);
    }
}

void APropShieldGenerator::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_pUnk1C8)
        m_pUnk1C8->Unk7F082B5C(a_fDeltaTime);

    m_fUnk1C0 += a_fDeltaTime;
    if (m_iUnk170 == 2) {
        if (TUnk80195B1C::ms_pUnk80195B1C->m_pUnkC->m_fUnk124 <= m_fUnk1C0) {
            Unk7F136FC8();
            m_iUnk170 = 0;
            m_fUnk1C0 = 0.0f;
        }
    } else if (m_iUnk170 > 2) {
        return;
    } else if (m_iUnk170 == 0) {
        TFLOAT fPulse = sinf(m_fUnk1C0 * ms_fTwoPi);
        if (m_pUnk180)
            m_pUnk180->Unk7F05C5A0(fPulse * 0.125f + 0.875f);
        TFLOAT fGlow = sinf(m_fUnk1C0 * (ms_fTwoPi * 1.5f)) * 0.10000000149011612f + 1.100000023841858f;
        AModelInstance *pModel = m_pUnk184.Get();
        if (pModel) {
            pModel->m_vUnk20.x = fGlow;
            pModel->m_vUnk20.y = fGlow;
            pModel->m_vUnk20.z = fGlow;
            pModel->m_vUnk20.w = 1.0f;
        }
        for (TINT i = 0; i < 2; i++) {
            pModel = m_apUnk188[i].Get();
            if (pModel) {
                pModel->m_vUnk20.x = fGlow;
                pModel->m_vUnk20.y = fGlow;
                pModel->m_vUnk20.z = fGlow;
                pModel->m_vUnk20.w = 1.0f;
            }
        }

        m_oUnk190.Unk7F1F6ED4(a_fDeltaTime);
        m_oUnk1A4.Unk7F1F6ED4(a_fDeltaTime);
        if (m_pUnk178)
            m_pUnk178->Unk7F05CFAC(0, 0, m_oUnk190.m_fUnk0, m_oUnk190.m_fUnk4);
        if (m_pUnk17C)
            m_pUnk17C->Unk7F05CFAC(0, 0, m_oUnk1A4.m_fUnk0, m_oUnk1A4.m_fUnk4);
    }
}

void APropShieldGenerator::Unk7F083C50()
{
    AWorldPropAnimated::Unk7F083C50();

    if (m_pUnk180)
        m_pUnk180->Unk7F05D8B4();
    if (m_iUnk174 == 3) {
        if (m_pUnk178)
            m_pUnk178->Unk7F05D8B4();
        if (m_pUnk17C)
            m_pUnk17C->Unk7F05D8B4();
    }
    if (m_pUnk1C8)
        m_pUnk1C8->Unk7F083C50();
}

void APropShieldGenerator::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
}

void APropShieldGenerator::Unk7F082814(TBOOL a_bOn)
{
    if ((TUINT32)(m_iUnk170 - 2) > 1) {
        if (a_bOn == TTRUE)
            Unk7F137270();
        else
            Unk7F137414();
    }
}

void APropShieldGenerator::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 == 0) {
        m_pAnimD0->KillAllAnimations();
        Unk7F137414();
        Unk7F137120();
        m_iUnk170 = 2;
        m_fUnk1C0 = 0.0f;
        if (m_pUnk1D4)
            m_pUnk1D4(this, m_iUnk1D8);
    }
}

void APropShieldGenerator::Unk7F136F08(const TString8 &a_rName)
{
    if (a_rName.Compare("vlad") == 0)
        m_iUnk174 = 1;
    else if (a_rName.Compare("plankton") == 0)
        m_iUnk174 = 2;
    else if (a_rName.Compare("crocker") == 0)
        m_iUnk174 = 4;
    else if (a_rName.Compare("calamitous") == 0)
        m_iUnk174 = 3;
    else
        m_iUnk174 = 0;
}

void APropShieldGenerator::Unk7F136FC8()
{
    if (m_pUnk1C8 && m_pUnk1C8->Unk7F1ED4DC() == 0)
        m_pUnk1C8->Unk7F1ECAC4();

    if (m_pUnk178)
        m_pUnk178->Unk7F05C010(1);
    if (m_pUnk17C)
        m_pUnk17C->Unk7F05C010(1);
    if (m_pUnk180)
        m_pUnk180->Unk7F05C010(1);
    if (m_pUnk184)
        m_pUnk184->Unk7F05C010(1);
    for (TINT i = 0; i < 2; i++) {
        if (m_apUnk188[i])
            m_apUnk188[i]->Unk7F05C010(1);
    }

    Unk7F137270();

    typedef T2SList<TUnk7F13F218Node>::Iterator Iterator;
    Iterator it = m_oList.Begin();
    Iterator end = &m_oList.m_oRoot;
    while (it != end) {
        if (it->m_pUnk4)
            it->m_pUnk4->Unk7F08461C(1);
        it++;
    }
}

void APropShieldGenerator::Unk7F137120()
{
    if (m_pUnk178)
        m_pUnk178->Unk7F05C010(0);
    if (m_pUnk17C)
        m_pUnk17C->Unk7F05C010(0);
    if (m_pUnk180)
        m_pUnk180->Unk7F05C010(0);
    if (m_pUnk184)
        m_pUnk184->Unk7F05C010(0);
    for (TINT i = 0; i < 2; i++) {
        if (m_apUnk188[i])
            m_apUnk188[i]->Unk7F05C010(0);
    }

    if (m_pUnk1C8 && m_pUnk1C8->Unk7F1ED4DC() == 1)
        m_pUnk1C8->Unk7F1ECBF8();

    typedef T2SList<TUnk7F13F218Node>::Iterator Iterator;
    Iterator it = m_oList.Begin();
    Iterator end = &m_oList.m_oRoot;
    while (it != end) {
        if (it->m_pUnk4)
            it->m_pUnk4->Unk7F08461C(0);
        it++;
    }
}

void APropShieldGenerator::Unk7F137270()
{
    TVector4 vPosition = m_vTranslation;
    TVector4 vOtherPosition(m_vTranslation.x, m_vTranslation.y - 3.0f, m_vTranslation.z, m_vTranslation.w);

    if (m_iUnk174 == 2) {
        if (!m_apUnk1B8[0])
            m_apUnk1B8[0] = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                ms_strUnk80196EB8, vPosition, TVector4::VEC_NEGY, TTRUE);
        if (!m_apUnk1B8[1])
            m_apUnk1B8[1] = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                ms_strUnk80196EBC, vPosition, TVector4::VEC_POSY, TTRUE);
    } else if (m_iUnk174 > 3) {
        if (m_iUnk174 == 4) {
            if (!m_apUnk1B8[0])
                m_apUnk1B8[0] = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    ms_strUnk80196EB0, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (!m_apUnk1B8[1])
                m_apUnk1B8[1] = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    ms_strUnk80196EB4, vPosition, TVector4::VEC_POSY, TTRUE);
        } else {
            m_apUnk1B8[0] = TNULL;
            m_apUnk1B8[1] = TNULL;
        }
    } else if (m_iUnk174 == 3) {
        if (!m_apUnk1B8[0])
            m_apUnk1B8[0] = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                ms_strUnk80196EA8, vPosition, TVector4::VEC_NEGY, TTRUE);
        if (!m_apUnk1B8[1])
            m_apUnk1B8[1] = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                ms_strUnk80196EAC, vOtherPosition, TVector4::VEC_POSY, TTRUE);
    } else {
        m_apUnk1B8[0] = TNULL;
        m_apUnk1B8[1] = TNULL;
    }
}

void APropShieldGenerator::Unk7F137414()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_apUnk1B8[i]) {
            m_apUnk1B8[i]->Unk7F22CF48(0, 1);
            m_apUnk1B8[i] = TNULL;
        }
    }
}

void APropShieldGenerator::Unk7F137470()
{
    Unk7F137120();
    m_iUnk170 = 3;
    m_fUnk1C0 = 0.0f;
}

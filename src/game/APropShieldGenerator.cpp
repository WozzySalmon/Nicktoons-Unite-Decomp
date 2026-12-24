// Unit 0x7F135708-0x7F1375A0: APropShieldGenerator
// (include/game/APropShieldGenerator.h).

#include <new>
#include "game/APropShieldGenerator.h"
#include "toshi/TTextureFactory.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AEntityParams.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ATimmyWeapon.h"
#include "game/AShieldCalamitous.h"
#include "game/AShieldCalamitousVlad.h"
#include "game/AShieldCalamitousPlankton.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/AModelManager.h"
#include "game/ABossData.h"
#include "toshi/TEvent.h"
#include "toshi/TStringManager.h"

TFLOAT sinf(TFLOAT a_fValue) __asm__("fn_7F312518");

TBOOL ModelEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData) __asm__("ModelEventCallback__22ANTWorldEntityAnimatedPvN21");
TDEFINE_CLASS(APropShieldGenerator, AWorldPropAnimated, 0x10000, 16);

APropShieldGenerator::APropShieldGenerator()
    : AWorldPropAnimated(),
      m_iShieldState(0),
      m_iBoss(0),
      m_oUnk190(0.0f, 0.0f),
      m_oUnk1A4(0.0f, 0.0f)
{
    m_fUnk1C0 = 0.0f;
    m_fUnk1C4 = 0.0f;
    m_pUnk1C8 = TNULL;
    m_iUnk1CC = 0;
    m_iUnk1D0 = 0;
    m_pUnk1D4 = TNULL;
    m_iUnk1D8 = 0;
    for (TINT i = 1; i >= 0; i--)
        m_apShieldEffects[i] = TNULL;
}

APropShieldGenerator::~APropShieldGenerator()
{
    if (m_pUnk178) {
        AModelInstance *pModel = m_pUnk178.Get();
        m_pUnk178 = TNULL;
        AModelManager::ms_pUnk801958A0->DestroyInstance(pModel);
    }

    if (m_pUnk17C) {
        AModelInstance *pModel = m_pUnk17C.Get();
        m_pUnk17C = TNULL;
        AModelManager::ms_pUnk801958A0->DestroyInstance(pModel);
    }

    if (m_pUnk180) {
        AModelInstance *pModel = m_pUnk180.Get();
        m_pUnk180 = TNULL;
        AModelManager::ms_pUnk801958A0->DestroyInstance(pModel);
    }

    if (m_pUnk184) {
        AModelInstance *pModel = m_pUnk184.Get();
        m_pUnk184 = TNULL;
        AModelManager::ms_pUnk801958A0->DestroyInstance(pModel);
    }

    for (TINT i = 0; i < 2; i++) {
        if (m_apShieldModels[i]) {
            AModelInstance *pModel = m_apShieldModels[i].Get();
            m_apShieldModels[i] = TNULL;
            AModelManager::ms_pUnk801958A0->DestroyInstance(pModel);
        }
    }

    delete m_pUnk1C8;
}

void APropShieldGenerator::ProcessParams(AEntityParams *a_pProperties)
{
    TPString8 oType;
    a_pProperties->GetValue(oType, "Type");
    TString8 strType(oType.GetString(), TNULL);
    strType = strType.MakeLower();
    SetKind(strType);

    if (m_iBoss == 0)
        return;

    TString8 strTerminal = "powersourceterminal_" + strType;
    strType += "powersource";
    TString8 strFx = "fx_" + strType;
    TString8 strAdd = ("fx_" + strType) + "add";
    TString8 strGlow = ("fx_" + strType) + "glow";
    TString8 strPulse = ("fx_" + strType) + "pulse";
    TString8 strPulseAdd = ("fx_" + strType) + "pulseadd";

    AAnimatableObjectManager *pTable = AAnimatableObjectManager::ms_pSingleton;
    void *pFound;
    {
        TPString8 oTerminal = TPString8::Create(TStringPools::GetTPString8Pool(), strTerminal);
        pFound = pTable->FindType(&oTerminal);
    }
    if (pFound == TNULL) {
        m_pAnimD0 = pTable->CreateObjectFromModel(strTerminal.m_pBuffer, (TINT)this, 0);
        if (m_pAnimD0) {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            m_oListenerD4.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
        }
    } else {
        m_pAnimD0 = pTable->CreateObjectFromType(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_oListenerD4.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
    }

    SetVisible(1);

    if (!m_pUnk178) {
        m_pUnk178 = AModelManager::ms_pUnk801958A0->CreateInstance(strFx);
        m_pUnk178->SetBlendModeAlpha();
        m_pUnk178->SetVisible(1);
        m_pUnk178->SetMatrix(TMatrix44::IDENTITY);
        m_pUnk178->SetUVWrap(0, 0);
    }
    if (!m_pUnk17C) {
        m_pUnk17C = AModelManager::ms_pUnk801958A0->CreateInstance(strAdd);
        m_pUnk17C->SetBlendModeAlpha();
        m_pUnk17C->SetVisible(1);
        m_pUnk17C->SetMatrix(TMatrix44::IDENTITY);
        m_pUnk17C->SetUVWrap(0, 0);
    }
    if (!m_pUnk180) {
        m_pUnk180 = AModelManager::ms_pUnk801958A0->CreateInstance(strGlow);
        m_pUnk180->SetBlendModeAlpha();
        m_pUnk180->SetVisible(1);
        m_pUnk180->SetMatrix(TMatrix44::IDENTITY);
        m_pUnk180->m_iFlags |= 0x10;
        m_pUnk180->SetBillboardUp(TVector4::VEC_NEGY);
    }
    if (!m_pUnk184) {
        m_pUnk184 = AModelManager::ms_pUnk801958A0->CreateInstance(strPulse);
        m_pUnk184->SetBlendModeAlpha();
        m_pUnk184->SetVisible(1);
        m_pUnk184->SetMatrix(TMatrix44::IDENTITY);
    }
    for (TINT i = 0; i < 2; i++) {
        if (!m_apShieldModels[i]) {
            m_apShieldModels[i] = AModelManager::ms_pUnk801958A0->CreateInstance(strPulseAdd);
            m_apShieldModels[i]->SetBlendModeAlpha();
            m_apShieldModels[i]->SetVisible(1);
            m_apShieldModels[i]->SetMatrix(TMatrix44::IDENTITY);
        }
    }

    TMatrix44 mBone = TMatrix44::IDENTITY;
    TINT iBone = m_pAnimD0->GetModelRef()->GetBone(TString8("dummy02"));
    m_pAnimD0->GetModelRef()->GetBoneLocalMatrix(iBone, mBone);

    TVector4 vShieldPosition = mBone.GetTranslation();
    TFLOAT fY = vShieldPosition.y;
    vShieldPosition.y = -vShieldPosition.z - ms_fUnk80198384;
    vShieldPosition.z = fY;

    switch (m_iBoss) {
    case 1:
        m_oUnk190.Set(1.0f, 0.0f);
        m_oUnk1A4.Set(1.5f, 0.0f);
        if (m_pUnk17C)
            m_pUnk17C->SetFXMaterialFlag(1);
        m_pUnk1C8 = new AShieldCalamitousVlad((TINT)this, vShieldPosition);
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
            m_pUnk178->m_iFlags |= 0x10;
            m_pUnk178->SetBillboardUp(TVector4::VEC_NEGY);
        }
        if (m_pUnk17C) {
            m_pUnk17C->m_iFlags |= 0x10;
            m_pUnk17C->SetBillboardUp(TVector4::VEC_NEGY);
        }
        m_oUnk190.Set(-0.5f, 0.0f);
        m_oUnk1A4.Set(-1.0f, 0.0f);
        m_pUnk1C8 = new AShieldCalamitous(this, vShieldPosition);
        break;
    }

    SetVisible(1);
    if (m_pUnk1C8)
        m_pUnk1C8->Raise();

    AWorldPropAnimated::ProcessParams(a_pProperties);

    SetHalfSize(TVector4(1.7f, 1.7f, 1.7f, 1.0f));
    UpdateRadius();
    m_pCollision->SetUnk20(TVector4(1.7f, 1.7f, 1.7f, 1.0f));

    m_pAnimD0->GetModelRef()->Unk7F05D0AC();
}

void APropShieldGenerator::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);

    if (m_pUnk178)
        m_pUnk178->SetPosition(a_rcPosition);
    if (m_pUnk17C)
        m_pUnk17C->SetPosition(a_rcPosition);
    if (m_pUnk180)
        m_pUnk180->SetPosition(a_rcPosition);
    if (m_pUnk184)
        m_pUnk184->SetPosition(a_rcPosition);
    if (m_apShieldModels[0])
        m_apShieldModels[0]->SetPosition(a_rcPosition);
    if (m_apShieldModels[1]) {
        TVector4 vPosition = a_rcPosition;
        vPosition.y += -3.0f;
        m_apShieldModels[1]->SetPosition(vPosition);
    }
}

void APropShieldGenerator::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_pUnk1C8)
        m_pUnk1C8->Tick(a_fDeltaTime);

    m_fUnk1C0 += a_fDeltaTime;
    switch (m_iShieldState) {
        case 0: {
            TFLOAT fPulse = sinf(m_fUnk1C0 * ms_fTwoPi);
            if (m_pUnk180)
                m_pUnk180->SetOpacity(fPulse * 0.125f + 0.875f);
            TFLOAT fGlow = sinf(m_fUnk1C0 * 1.5f * ms_fTwoPi) * 0.10000000149011612f + 1.100000023841858f;
            if (m_pUnk184)
                SetModelUnk20(m_pUnk184, fGlow);
            for (TINT i = 0; i < 2; i++) {
                AModelInstance *pPart = m_apShieldModels[i].Get();
                if (pPart)
                    SetModelUnk20(pPart, fGlow);
            }

            m_oUnk190.Update(a_fDeltaTime);
            m_oUnk1A4.Update(a_fDeltaTime);
            if (m_pUnk178)
                m_pUnk178->SetFXMeshValues(m_oUnk190.GetUnk0(), 0, m_oUnk190.GetUnk4(), 0);
            if (m_pUnk17C)
                m_pUnk17C->SetFXMeshValues(m_oUnk1A4.GetUnk0(), 0, m_oUnk1A4.GetUnk4(), 0);
            break;
        }
        case 2:
            if (ABossData::ms_pUnk80195B1C->m_pUnkC->m_fUnk124 <= m_fUnk1C0) {
                SwitchOn();
                m_iShieldState = 0;
                m_fUnk1C0 = 0.0f;
            }
            break;
        case 3:
            break;
    }
}

void APropShieldGenerator::PreRenderUpdate()
{
    AWorldPropAnimated::PreRenderUpdate();

    if (m_pUnk180)
        m_pUnk180->UpdateBillboard();
    if (m_iBoss == 3) {
        if (m_pUnk178)
            m_pUnk178->UpdateBillboard();
        if (m_pUnk17C)
            m_pUnk17C->UpdateBillboard();
    }
    if (m_pUnk1C8)
        m_pUnk1C8->PreRenderUpdate();
}

void APropShieldGenerator::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
}

void APropShieldGenerator::OnVisibilityChanged(TBOOL a_bOn)
{
    if ((TUINT32)(m_iShieldState - 2) > 1) {
        if (a_bOn == TTRUE)
            StartGeneratorEffects();
        else
            StopGeneratorEffects();
    }
}

void APropShieldGenerator::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iShieldState == 0) {
        m_pAnimD0->KillAllAnimations();
        StopGeneratorEffects();
        SwitchOff();
        m_iShieldState = 2;
        m_fUnk1C0 = 0.0f;
        if (m_pUnk1D4)
            m_pUnk1D4(this, m_iUnk1D8);
    }
}

void APropShieldGenerator::SetKind(const TString8 &a_rName)
{
    if (a_rName.Compare("vlad") == 0)
        m_iBoss = 1;
    else if (a_rName.Compare("plankton") == 0)
        m_iBoss = 2;
    else if (a_rName.Compare("crocker") == 0)
        m_iBoss = 4;
    else if (a_rName.Compare("calamitous") == 0)
        m_iBoss = 3;
    else
        m_iBoss = 0;
}

void APropShieldGenerator::SwitchOn()
{
    if (m_pUnk1C8 && m_pUnk1C8->IsUp() == 0)
        m_pUnk1C8->Raise();

    if (m_pUnk178)
        m_pUnk178->SetVisible(1);
    if (m_pUnk17C)
        m_pUnk17C->SetVisible(1);
    if (m_pUnk180)
        m_pUnk180->SetVisible(1);
    if (m_pUnk184)
        m_pUnk184->SetVisible(1);
    for (TINT i = 0; i < 2; i++) {
        if (m_apShieldModels[i])
            m_apShieldModels[i]->SetVisible(1);
    }

    StartGeneratorEffects();

    typedef T2SList<ATriggerUtilNode>::Iterator Iterator;
    Iterator it = m_oList.Begin();
    Iterator end = &m_oList.m_oRoot;
    while (it != end) {
        if (it->m_pUnk4)
            it->m_pUnk4->SetVisible(1);
        it++;
    }
}

void APropShieldGenerator::SwitchOff()
{
    if (m_pUnk178)
        m_pUnk178->SetVisible(0);
    if (m_pUnk17C)
        m_pUnk17C->SetVisible(0);
    if (m_pUnk180)
        m_pUnk180->SetVisible(0);
    if (m_pUnk184)
        m_pUnk184->SetVisible(0);
    for (TINT i = 0; i < 2; i++) {
        if (m_apShieldModels[i])
            m_apShieldModels[i]->SetVisible(0);
    }

    if (m_pUnk1C8 && m_pUnk1C8->IsUp() == 1)
        m_pUnk1C8->Lower();

    typedef T2SList<ATriggerUtilNode>::Iterator Iterator;
    Iterator it = m_oList.Begin();
    Iterator end = &m_oList.m_oRoot;
    while (it != end) {
        if (it->m_pUnk4)
            it->m_pUnk4->SetVisible(0);
        it++;
    }
}

void APropShieldGenerator::StartGeneratorEffects()
{
    TVector4 vPosition = m_vTranslation;
    TVector4 vOtherPosition = vPosition;
    vOtherPosition.y += -3.0f;

    switch (m_iBoss) {
        case 2:
            if (!m_apShieldEffects[0])
                m_apShieldEffects[0] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    ms_strUnk80196EB8, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (!m_apShieldEffects[1])
                m_apShieldEffects[1] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    ms_strUnk80196EBC, vPosition, TVector4::VEC_POSY, TTRUE);
            break;
        case 4:
            if (!m_apShieldEffects[0])
                m_apShieldEffects[0] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    ms_strUnk80196EB0, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (!m_apShieldEffects[1])
                m_apShieldEffects[1] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    ms_strUnk80196EB4, vPosition, TVector4::VEC_POSY, TTRUE);
            break;
        case 3:
            if (!m_apShieldEffects[0])
                m_apShieldEffects[0] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    ms_strUnk80196EA8, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (!m_apShieldEffects[1])
                m_apShieldEffects[1] = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    ms_strUnk80196EAC, vOtherPosition, TVector4::VEC_POSY, TTRUE);
            break;
        case 1:
        default:
            m_apShieldEffects[0] = TNULL;
            m_apShieldEffects[1] = TNULL;
            break;
    }
}

void APropShieldGenerator::StopGeneratorEffects()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_apShieldEffects[i]) {
            m_apShieldEffects[i]->StopEmitting(0, 1);
            m_apShieldEffects[i] = TNULL;
        }
    }
}

void APropShieldGenerator::Overload()
{
    SwitchOff();
    m_iShieldState = 3;
    m_fUnk1C0 = 0.0f;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F135708_StrippedConstant()
{
    return -1.0f;
}

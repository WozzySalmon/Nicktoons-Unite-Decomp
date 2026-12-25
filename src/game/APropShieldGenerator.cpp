// Unit 0x7F135708-0x7F1375A0: APropShieldGenerator
// (include/game/APropShieldGenerator.h).

#include <new>
#include "game/APropShieldGenerator.h"
#include "toshi/TTextureFactory.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AEntityParams.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticleManager.h"
#include "game/ATimmyWeapon.h"
#include "game/AShieldCalamitous.h"
#include "game/AShieldCalamitousVlad.h"
#include "game/AShieldCalamitousPlankton.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/AModelManager.h"
#include "game/ABossData.h"
#include "toshi/TEvent.h"
#include "toshi/TStringManager.h"
#include "toshi/TMathFunctions.h"

extern TPString8 g_strGenCalamitous1;
extern TPString8 g_strGenCalamitous2;
extern TPString8 g_strGenCrocker1;
extern TPString8 g_strGenCrocker2;
extern TPString8 g_strGenPlankton1;
extern TPString8 g_strGenPlankton2;

extern const TFLOAT g_fTwoPi;

TBOOL ModelEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
TDEFINE_CLASS(APropShieldGenerator, AWorldPropAnimated, 0x10000, 16);

APropShieldGenerator::APropShieldGenerator()
    : AWorldPropAnimated(),
      m_iShieldState(0),
      m_iBoss(0),
      m_oFxScroll(0.0f, 0.0f),
      m_oAddScroll(0.0f, 0.0f)
{
    m_fShieldTime = 0.0f;
    m_fUnk1C4 = 0.0f;
    m_pShield = TNULL;
    m_iToggledCallback = 0;
    m_iToggledOwner = 0;
    m_pfnOnDestroyed = TNULL;
    m_iOnDestroyedArg = 0;
    for (TINT i = 1; i >= 0; i--)
        m_apShieldEffects[i] = TNULL;
}

APropShieldGenerator::~APropShieldGenerator()
{
    if (m_pFxModel) {
        AModelInstance *pModel = m_pFxModel.Get();
        m_pFxModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }

    if (m_pAddModel) {
        AModelInstance *pModel = m_pAddModel.Get();
        m_pAddModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }

    if (m_pGlowModel) {
        AModelInstance *pModel = m_pGlowModel.Get();
        m_pGlowModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }

    if (m_pPulseModel) {
        AModelInstance *pModel = m_pPulseModel.Get();
        m_pPulseModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }

    for (TINT i = 0; i < 2; i++) {
        if (m_apShieldModels[i]) {
            AModelInstance *pModel = m_apShieldModels[i].Get();
            m_apShieldModels[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }

    delete m_pShield;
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
        m_pAnimatable = pTable->CreateObjectFromModel(strTerminal.m_pBuffer, (TINT)this, 0);
        if (m_pAnimatable) {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
        }
    } else {
        m_pAnimatable = pTable->CreateObjectFromType(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
    }

    SetVisible(1);

    if (!m_pFxModel) {
        m_pFxModel = AModelManager::ms_pSingleton->CreateInstance(strFx);
        m_pFxModel->SetBlendModeAlpha();
        m_pFxModel->SetVisible(1);
        m_pFxModel->SetMatrix(TMatrix44::IDENTITY);
        m_pFxModel->SetUVWrap(0, 0);
    }
    if (!m_pAddModel) {
        m_pAddModel = AModelManager::ms_pSingleton->CreateInstance(strAdd);
        m_pAddModel->SetBlendModeAlpha();
        m_pAddModel->SetVisible(1);
        m_pAddModel->SetMatrix(TMatrix44::IDENTITY);
        m_pAddModel->SetUVWrap(0, 0);
    }
    if (!m_pGlowModel) {
        m_pGlowModel = AModelManager::ms_pSingleton->CreateInstance(strGlow);
        m_pGlowModel->SetBlendModeAlpha();
        m_pGlowModel->SetVisible(1);
        m_pGlowModel->SetMatrix(TMatrix44::IDENTITY);
        m_pGlowModel->m_iFlags |= 0x10;
        m_pGlowModel->SetBillboardUp(TVector4::VEC_NEGY);
    }
    if (!m_pPulseModel) {
        m_pPulseModel = AModelManager::ms_pSingleton->CreateInstance(strPulse);
        m_pPulseModel->SetBlendModeAlpha();
        m_pPulseModel->SetVisible(1);
        m_pPulseModel->SetMatrix(TMatrix44::IDENTITY);
    }
    for (TINT i = 0; i < 2; i++) {
        if (!m_apShieldModels[i]) {
            m_apShieldModels[i] = AModelManager::ms_pSingleton->CreateInstance(strPulseAdd);
            m_apShieldModels[i]->SetBlendModeAlpha();
            m_apShieldModels[i]->SetVisible(1);
            m_apShieldModels[i]->SetMatrix(TMatrix44::IDENTITY);
        }
    }

    TMatrix44 mBone = TMatrix44::IDENTITY;
    TINT iBone = m_pAnimatable->GetModelRef()->GetBone(TString8("dummy02"));
    m_pAnimatable->GetModelRef()->GetBoneLocalMatrix(iBone, mBone);

    TVector4 vShieldPosition = mBone.GetTranslation();
    TFLOAT fY = vShieldPosition.y;
    vShieldPosition.y = -vShieldPosition.z - ms_fShieldHeight;
    vShieldPosition.z = fY;

    switch (m_iBoss) {
    case 1:
        m_oFxScroll.Set(1.0f, 0.0f);
        m_oAddScroll.Set(1.5f, 0.0f);
        if (m_pAddModel)
            m_pAddModel->SetFXMaterialFlag(1);
        m_pShield = new AShieldCalamitousVlad((TINT)this, vShieldPosition);
        break;
    case 2:
        m_oFxScroll.Set(1.0f, 0.0f);
        m_oAddScroll.Set(1.5f, 0.0f);
        m_pShield = new AShieldCalamitousPlankton(this, vShieldPosition);
        break;
    case 4:
        m_oFxScroll.Set(0.0f, 1.0f);
        m_oAddScroll.Set(0.0f, 1.5f);
        m_pShield = new AShieldCalamitousCrocker(this, vShieldPosition);
        break;
    case 3:
        if (m_pFxModel) {
            m_pFxModel->m_iFlags |= 0x10;
            m_pFxModel->SetBillboardUp(TVector4::VEC_NEGY);
        }
        if (m_pAddModel) {
            m_pAddModel->m_iFlags |= 0x10;
            m_pAddModel->SetBillboardUp(TVector4::VEC_NEGY);
        }
        m_oFxScroll.Set(-0.5f, 0.0f);
        m_oAddScroll.Set(-1.0f, 0.0f);
        m_pShield = new AShieldCalamitous(this, vShieldPosition);
        break;
    }

    SetVisible(1);
    if (m_pShield)
        m_pShield->Raise();

    AWorldPropAnimated::ProcessParams(a_pProperties);

    SetHalfSize(TVector4(1.7f, 1.7f, 1.7f, 1.0f));
    UpdateRadius();
    m_pCollision->SetHalfSize(TVector4(1.7f, 1.7f, 1.7f, 1.0f));

    m_pAnimatable->GetModelRef()->DisableMultiTexture();
}

void APropShieldGenerator::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);

    if (m_pFxModel)
        m_pFxModel->SetPosition(a_rcPosition);
    if (m_pAddModel)
        m_pAddModel->SetPosition(a_rcPosition);
    if (m_pGlowModel)
        m_pGlowModel->SetPosition(a_rcPosition);
    if (m_pPulseModel)
        m_pPulseModel->SetPosition(a_rcPosition);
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

    if (m_pShield)
        m_pShield->Tick(a_fDeltaTime);

    m_fShieldTime += a_fDeltaTime;
    switch (m_iShieldState) {
        case 0: {
            TFLOAT fPulse = sinf(m_fShieldTime * g_fTwoPi);
            if (m_pGlowModel)
                m_pGlowModel->SetOpacity(fPulse * 0.125f + 0.875f);
            TFLOAT fGlow = sinf(m_fShieldTime * 1.5f * g_fTwoPi) * 0.10000000149011612f + 1.100000023841858f;
            if (m_pPulseModel)
                SetModelScale(m_pPulseModel, fGlow);
            for (TINT i = 0; i < 2; i++) {
                AModelInstance *pPart = m_apShieldModels[i].Get();
                if (pPart)
                    SetModelScale(pPart, fGlow);
            }

            m_oFxScroll.Update(a_fDeltaTime);
            m_oAddScroll.Update(a_fDeltaTime);
            if (m_pFxModel)
                m_pFxModel->SetFXMeshValues(m_oFxScroll.GetValue1(), 0, m_oFxScroll.GetValue2(), 0);
            if (m_pAddModel)
                m_pAddModel->SetFXMeshValues(m_oAddScroll.GetValue1(), 0, m_oAddScroll.GetValue2(), 0);
            break;
        }
        case 2:
            if (ABossData::ms_pSingleton->m_pTuning->m_fCalamitousShieldTime <= m_fShieldTime) {
                SwitchOn();
                m_iShieldState = 0;
                m_fShieldTime = 0.0f;
            }
            break;
        case 3:
            break;
    }
}

void APropShieldGenerator::PreRenderUpdate()
{
    AWorldPropAnimated::PreRenderUpdate();

    if (m_pGlowModel)
        m_pGlowModel->UpdateBillboard();
    if (m_iBoss == 3) {
        if (m_pFxModel)
            m_pFxModel->UpdateBillboard();
        if (m_pAddModel)
            m_pAddModel->UpdateBillboard();
    }
    if (m_pShield)
        m_pShield->PreRenderUpdate();
}

void APropShieldGenerator::HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition)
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

void APropShieldGenerator::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iShieldState == 0) {
        m_pAnimatable->KillAllAnimations();
        StopGeneratorEffects();
        SwitchOff();
        m_iShieldState = 2;
        m_fShieldTime = 0.0f;
        if (m_pfnOnDestroyed)
            m_pfnOnDestroyed(this, m_iOnDestroyedArg);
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
    if (m_pShield && m_pShield->IsUp() == 0)
        m_pShield->Raise();

    if (m_pFxModel)
        m_pFxModel->SetVisible(1);
    if (m_pAddModel)
        m_pAddModel->SetVisible(1);
    if (m_pGlowModel)
        m_pGlowModel->SetVisible(1);
    if (m_pPulseModel)
        m_pPulseModel->SetVisible(1);
    for (TINT i = 0; i < 2; i++) {
        if (m_apShieldModels[i])
            m_apShieldModels[i]->SetVisible(1);
    }

    StartGeneratorEffects();

    typedef T2SList<ATriggerUtilNode>::Iterator Iterator;
    Iterator it = m_oList.Begin();
    Iterator end = &m_oList.m_oRoot;
    while (it != end) {
        if (it->m_pEntity)
            it->m_pEntity->SetVisible(1);
        it++;
    }
}

void APropShieldGenerator::SwitchOff()
{
    if (m_pFxModel)
        m_pFxModel->SetVisible(0);
    if (m_pAddModel)
        m_pAddModel->SetVisible(0);
    if (m_pGlowModel)
        m_pGlowModel->SetVisible(0);
    if (m_pPulseModel)
        m_pPulseModel->SetVisible(0);
    for (TINT i = 0; i < 2; i++) {
        if (m_apShieldModels[i])
            m_apShieldModels[i]->SetVisible(0);
    }

    if (m_pShield && m_pShield->IsUp() == 1)
        m_pShield->Lower();

    typedef T2SList<ATriggerUtilNode>::Iterator Iterator;
    Iterator it = m_oList.Begin();
    Iterator end = &m_oList.m_oRoot;
    while (it != end) {
        if (it->m_pEntity)
            it->m_pEntity->SetVisible(0);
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
                m_apShieldEffects[0] = AParticleManager::ms_pSingleton->StartEffect(
                    g_strGenPlankton1, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (!m_apShieldEffects[1])
                m_apShieldEffects[1] = AParticleManager::ms_pSingleton->StartEffect(
                    g_strGenPlankton2, vPosition, TVector4::VEC_POSY, TTRUE);
            break;
        case 4:
            if (!m_apShieldEffects[0])
                m_apShieldEffects[0] = AParticleManager::ms_pSingleton->StartEffect(
                    g_strGenCrocker1, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (!m_apShieldEffects[1])
                m_apShieldEffects[1] = AParticleManager::ms_pSingleton->StartEffect(
                    g_strGenCrocker2, vPosition, TVector4::VEC_POSY, TTRUE);
            break;
        case 3:
            if (!m_apShieldEffects[0])
                m_apShieldEffects[0] = AParticleManager::ms_pSingleton->StartEffect(
                    g_strGenCalamitous1, vPosition, TVector4::VEC_NEGY, TTRUE);
            if (!m_apShieldEffects[1])
                m_apShieldEffects[1] = AParticleManager::ms_pSingleton->StartEffect(
                    g_strGenCalamitous2, vOtherPosition, TVector4::VEC_POSY, TTRUE);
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
    m_fShieldTime = 0.0f;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT APropShieldGenerator_StrippedConstant()
{
    return -1.0f;
}

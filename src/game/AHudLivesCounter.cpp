// Unit 0x7F20A894-0x7F20B0CC: AHudLivesCounter.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"
#include "game/AHudIcon.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AHudHealthIcon.h"
#include "game/AHudLivesCounter.h"
#include "game/AHudCharacterIcon.h"
#include "game/AHudPlayerIcon.h"
#include "game/AHudEnergyIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/ACharacterHud.h"
#include "game/AHudCountIcon.h"
#include "game/AButtonHint.h"
#include "game/AGUIMenu.h"
#include "game/AButtonHintRow.h"
#include "game/AHudPlayerIconRow.h"
#include "game/ARandom.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponManager.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/T2GUIPolygon.h"
#include "game/AMessageBoxHudElement.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/AFonts.h"
#include "toshi/T2Locale.h"
#include "game/AInGameHud.h"
#include "game/APlayerEntity.h"
#include "game/ATokenManager.h"
#include "game/AGUIQuestionBox.h"
#include "game/ALivesManager.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

// ---- AHudLivesCounter: a HUD counter ----

// ---- AHudLivesCounter: the constructor ----

AHudLivesCounter::AHudLivesCounter()
{
    m_iShownLives = -1;
    m_pFont = TNULL;
    m_pNumber = TNULL;
    m_pPicture = TNULL;
    m_pNumberHolder = TNULL;
    m_fFlashToggleTime = 0.0f;
    m_uiNumberColour = MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f);
    m_iFlashing = 0;
    m_fFlashTime = 0.0f;
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    m_iShownLives = ALivesManager::ms_pSingleton->GetLives();
    FormatTags(m_awszNumber, 0x20, ALocaleString::ANickTokens_LevelThreeLeft, PPropertyValue(m_iShownLives));

    m_pNumber = new AGUIFadingText();
    T2GUIFont *pFont = g_pMediumFont;
    m_pFont = pFont;
    m_pNumber->SetUpText(pFont, TS16_LITERAL("\000\000\000"), pFont->GetTextWidth(m_awszNumber, 1.0f));
    m_pNumber->SetAttachment(4, 4);
    m_pNumber->SetFlag(1, TTRUE);
    m_pNumber->m_oTransform.Scale(pBlock->m_fLivesScale, pBlock->m_fLivesScale);
    m_pNumber->m_fAlphaDelay = pBlock->m_fLivesFadeDelay;
    m_pNumber->m_fAlphaSpeed = pBlock->m_fLivesFadeSpeed;
    TUINT32 uiColour = MakeColourFromFloats(pBlock->m_fLivesFlashRed, pBlock->m_fLivesFlashGreen, pBlock->m_fLivesFlashBlue, 1.0f);
    m_pNumber->m_uiBaseColour = uiColour;
    m_pNumber->m_uiColourNow = uiColour;
    m_pNumber->m_fColourSpeed = pBlock->m_fLivesFlashSpeed;
    TFLOAT fUnusedW, fUnusedH;
    m_pNumber->GetDimensions(fUnusedW, fUnusedH);
    m_pNumber->SetPulseLimits(pBlock->m_fLivesPulseStop, pBlock->m_fLivesPulseMin, pBlock->m_fLivesPulseMax);
    m_pNumber->m_fPulseSpeed = pBlock->m_fLivesPulseSpeed;
    m_pNumber->m_fRestScale = pBlock->m_fLivesScale;
    m_pNumber->m_iPulseStops = 1;

    T2GUITextureSection *pEntry = T2GUITextureSectionManager::GetTextureSection("LivesBit");
    m_pPicture = new AGUIFadingPicture();
    m_pPicture->SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPicture->SetAttachment(4, 4);
    m_pPicture->SetPicture(pEntry);
    m_pPicture->SetFlag(1, TTRUE);
    m_pPicture->m_fAlphaDelay = AHudData::ms_pSingleton->m_pBars->m_fLivesFadeDelay;
    m_pPicture->m_fAlphaSpeed = AHudData::ms_pSingleton->m_pBars->m_fLivesFadeSpeed;
    TFLOAT fW, fH;
    m_pPicture->GetDimensions(fW, fH);
    SetOwnDimensions(fW, fH);

    m_pNumberHolder = new T2GUIRectangle();
    m_pNumberHolder->Create(fW * pBlock->m_fLivesHolderWidth, fH);
    m_pNumberHolder->SetAttachment(3, 3);
    m_pNumberHolder->m_iColour = 0;
    m_pNumberHolder->SetFlag(1, TTRUE);
    m_pNumberHolder->AddChildTail(m_pNumber);
    AddChildTail(m_pPicture);
    AddChildTail(m_pNumberHolder);
    m_pNumber->m_pOwner = this;
}

AHudLivesCounter::~AHudLivesCounter()
{
    if (m_pNumber) {
        m_pNumber->RemoveFromParent();
        if (m_pNumber)
            delete m_pNumber;
        m_pNumber = TNULL;
    }
    if (m_pNumberHolder) {
        m_pNumberHolder->RemoveFromParent();
        if (m_pNumberHolder)
            delete m_pNumberHolder;
        m_pNumberHolder = TNULL;
    }
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
}

void AHudLivesCounter::Tick(TFLOAT a_fDeltaTime)
{
    if (ALivesManager::IsSingletonCreated()) {
        if (m_iFlashing == 1) {
            m_fFlashTime += a_fDeltaTime;
            if (m_fFlashTime > AHudData::ms_pSingleton->m_pBars->m_fLivesFlashTime)
                m_iFlashing = 0;
        }
        AGUIFader::Tick(a_fDeltaTime);
        if (m_fFlashToggleTime < 0.25f) {
            m_fFlashToggleTime += a_fDeltaTime;
        } else {
            m_fFlashToggleTime = 0.0f;
            UpdateLives();
        }
    }
}

void AHudLivesCounter::SetFadesRunning(TINT a_iRunning)
{
    m_pPicture->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pNumber->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudLivesCounter::StartFades()
{
    m_pPicture->StartFade();
    m_pNumber->StartFade();
}

void AHudLivesCounter::SetTargetAlpha(TFLOAT a_fAlpha)
{
    m_pPicture->m_fTargetAlpha = a_fAlpha;
    m_pNumber->m_fTargetAlpha = a_fAlpha;
}

void AHudLivesCounter::SetTextColour(TUINT32 a_uiColour)
{
    m_uiNumberColour = a_uiColour;
    m_pNumber->m_oText.m_iColour = a_uiColour;
    m_pNumber->m_uiTargetColour = a_uiColour;
}

// Shows the lives count; it flashes when the count changed.
void AHudLivesCounter::UpdateLives()
{
    TINT iLives = ALivesManager::ms_pSingleton->GetLives();
    if (m_iShownLives != iLives) {
        m_iFlashing = 1;
        m_pNumber->SetPulsing(1);
        m_pNumber->StartColourAnimation(1, 0);
    }
    m_iShownLives = iLives;
    if (iLives < 0)
        m_iShownLives = 0;
    FormatTags(m_awszNumber, 0x20, ALocaleString::ANickTokens_LevelThreeLeft, PPropertyValue(m_iShownLives));
    m_pNumber->GetText()->SetText(m_awszNumber);
    m_pNumber->GetText()->SetLayoutWidth(m_pFont->GetTextWidth(m_awszNumber, 1.0f));
}

void AHudLivesCounter::Render()
{
    T2GUIElement::Render();
}

void AHudLivesCounter::OnColourAnimationEnd()
{
    if (m_pNumber) {
        m_pNumber->SetAnimatedAlpha(m_pPicture->GetAnimatedAlpha());
        m_pNumber->m_oText.m_iColour = m_uiNumberColour;
    }
}

// Stand-ins for stripped functions: -1.0f and a signed int-to-float
// conversion, then "0", sit after UpdateLives's constants, before the vtable.
static TSTRIPPED void AHudLivesCounter_Stripped01(TFLOAT *a_pOut, TINT a_iValue)
{
    a_pOut[0] = -1.0f;
    a_pOut[1] = (TFLOAT)a_iValue;
}

static TSTRIPPED const TCHAR *AHudLivesCounter_Stripped02() { return "0"; }

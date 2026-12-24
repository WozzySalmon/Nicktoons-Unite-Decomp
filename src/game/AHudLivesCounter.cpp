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
#include "game/AMenuFont.h"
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

// ---- AHudLivesCounter: a HUD counter ----

// ---- AHudLivesCounter: the constructor ----

AHudLivesCounter::AHudLivesCounter()
{
    m_iUnk108 = -1;
    m_iFont = 0;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_fUnk104 = 0.0f;
    m_uiUnk10C = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
    m_iUnk110 = 0;
    m_fUnk114 = 0.0f;
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    m_iUnk108 = ALivesManager::ms_pSingleton->GetLives();
    Unk7F0124B0(m_awszNumber, 0x20, 0x5D, PPropertyValue(m_iUnk108));

    m_pUnkB8 = new AGUIFadingText();
    AMenuFont *pFont = AMenuFont::ms_pUnk801956C4;
    m_iFont = (TINT)pFont;
    m_pUnkB8->SetUpText((TINT)pFont, TS16_LITERAL("\000\000\000"), pFont->GetWidth(m_awszNumber, 1.0f));
    m_pUnkB8->SetAttachment(4, 4);
    m_pUnkB8->SetFlag(1, TTRUE);
    m_pUnkB8->m_oTransform.Scale(pBlock->m_fUnk18C, pBlock->m_fUnk18C);
    m_pUnkB8->m_fUnk84 = pBlock->m_fUnk174;
    m_pUnkB8->m_fAlphaSpeed = pBlock->m_fUnk16C;
    TUINT32 uiColour = Unk7F211480Colour(pBlock->m_fUnk1A4, pBlock->m_fUnk1A8, pBlock->m_fUnk1AC, 1.0f);
    m_pUnkB8->m_uiBaseColour = uiColour;
    m_pUnkB8->m_uiColourNow = uiColour;
    m_pUnkB8->m_fColourSpeed = pBlock->m_fUnk1B0;
    TFLOAT fUnusedW, fUnusedH;
    m_pUnkB8->GetDimensions(fUnusedW, fUnusedH);
    m_pUnkB8->SetPulseLimits(pBlock->m_fUnk1C0, pBlock->m_fUnk1BC, pBlock->m_fUnk1B8);
    m_pUnkB8->m_fUnkA0 = pBlock->m_fUnk1B4;
    m_pUnkB8->m_fUnkAC = pBlock->m_fUnk18C;
    m_pUnkB8->m_iUnk98 = 1;

    T2GUITextureSection *pEntry = Unk7F2AECAC("LivesBit");
    m_pUnkBC = new AGUIFadingPicture();
    m_pUnkBC->SetSize((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->SetAttachment(4, 4);
    m_pUnkBC->SetPicture(pEntry);
    m_pUnkBC->SetFlag(1, TTRUE);
    m_pUnkBC->m_fUnk84 = AHudData::ms_pSingleton->m_pBars->m_fUnk174;
    m_pUnkBC->m_fAlphaSpeed = AHudData::ms_pSingleton->m_pBars->m_fUnk16C;
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW, fH);

    m_pUnkC0 = new T2GUIRectangle();
    m_pUnkC0->Create(fW * pBlock->m_fUnk194, fH);
    m_pUnkC0->SetAttachment(3, 3);
    m_pUnkC0->m_iUnk3C = 0;
    m_pUnkC0->SetFlag(1, TTRUE);
    m_pUnkC0->AddChildTail(m_pUnkB8);
    AddChildTail(m_pUnkBC);
    AddChildTail(m_pUnkC0);
    m_pUnkB8->m_pOwner = this;
}

AHudLivesCounter::~AHudLivesCounter()
{
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
}

void AHudLivesCounter::Tick(TFLOAT a_fDeltaTime)
{
    if (ALivesManager::IsSingletonCreated()) {
        if (m_iUnk110 == 1) {
            m_fUnk114 += a_fDeltaTime;
            if (m_fUnk114 > AHudData::ms_pSingleton->m_pBars->m_fLivesFlashTime)
                m_iUnk110 = 0;
        }
        AGUIFader::Tick(a_fDeltaTime);
        if (m_fUnk104 < 0.25f) {
            m_fUnk104 += a_fDeltaTime;
        } else {
            m_fUnk104 = 0.0f;
            UpdateLives();
        }
    }
}

void AHudLivesCounter::SetFadesRunning(TINT a_iRunning)
{
    m_pUnkBC->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkB8->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudLivesCounter::StartFades()
{
    m_pUnkBC->StartFade();
    m_pUnkB8->StartFade();
}

void AHudLivesCounter::SetFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkBC->m_fUnk74 = a_fUnk;
    m_pUnkB8->m_fUnk74 = a_fUnk;
}

void AHudLivesCounter::SetTextColour(TUINT32 a_uiColour)
{
    m_uiUnk10C = a_uiColour;
    m_pUnkB8->m_oText.m_iUnk3C = a_uiColour;
    m_pUnkB8->m_uiUnk60 = a_uiColour;
}

// Shows the lives count; it flashes when the count changed.
void AHudLivesCounter::UpdateLives()
{
    TINT iLives = ALivesManager::ms_pSingleton->GetLives();
    if (m_iUnk108 != iLives) {
        m_iUnk110 = 1;
        m_pUnkB8->SetPulsing(1);
        m_pUnkB8->StartColourAnimation(1, 0);
    }
    m_iUnk108 = iLives;
    if (iLives < 0)
        m_iUnk108 = 0;
    Unk7F0124B0(m_awszNumber, 0x20, 0x5D, PPropertyValue(m_iUnk108));
    m_pUnkB8->GetText()->SetText(m_awszNumber);
    m_pUnkB8->GetText()->SetLayoutWidth(((AMenuFont *)m_iFont)->GetWidth(m_awszNumber, 1.0f));
}

void AHudLivesCounter::Render()
{
    T2GUIElement::Render();
}

void AHudLivesCounter::OnColourAnimationEnd()
{
    if (m_pUnkB8) {
        m_pUnkB8->SetAnimatedAlpha(m_pUnkBC->GetAnimatedAlpha());
        m_pUnkB8->m_oText.m_iUnk3C = m_uiUnk10C;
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

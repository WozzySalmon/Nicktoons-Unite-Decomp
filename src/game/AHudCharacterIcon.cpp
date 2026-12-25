// Unit 0x7F20B2E8-0x7F20BF94: AHudCharacterIcon.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TSkeleton.h"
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

// ---- AHudCharacterIcon: a character's HUD icon ----

AHudCharacterIcon::AHudCharacterIcon(APlayerEntity *a_pOwner, const TCHAR *a_szName)
{
    m_pPlayer = a_pOwner;
    m_iShownCharacter = 4;
    m_pPortrait = TNULL;
    m_pPortraitHolder = TNULL;
    m_pBack = TNULL;
    m_pArrowBar = TNULL;
    m_pArrowBarHolder = TNULL;
    m_pCircle = TNULL;
    m_uiBackColour = MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f);
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    T2GUITextureSection *pBack = T2GUITextureSectionManager::GetTextureSection("SelectArrowBack");
    TFLOAT fW = pSection->GetWidth();
    TFLOAT fH = pSection->GetHeight();

    m_pPortrait = new AGUIFadingPicture();
    m_pPortrait->SetSize(fW, fH);
    m_pPortrait->SetAttachment(4, 4);
    m_pPortrait->SetPicture(pSection);
    m_pPortrait->Show();
    m_pPortrait->m_fAlphaDelay = pBlock->m_fIconFadeDelay;
    m_pPortrait->m_fAlphaSpeed = pBlock->m_fIconFadeSpeed;

    m_pPortraitHolder = new T2GUIRectangle();
    m_pPortraitHolder->Create(fW * pBlock->m_fArrowWidth, fH);
    m_pPortraitHolder->SetAttachment(3, 3);
    m_pPortraitHolder->m_iColour = 0;
    m_pPortraitHolder->Show();
    m_pPortraitHolder->AddChildTail(m_pPortrait);

    TFLOAT fBackW = pBack->GetWidth();
    TFLOAT fBackH = pBack->GetHeight();
    m_pBack = new AGUIFadingPicture();
    m_pBack->SetSize(fBackW, fBackH);
    m_pBack->SetAttachment(4, 4);
    m_pBack->SetPicture(pBack);
    m_pBack->Show();
    m_uiBackColour = MakeColourFromFloats(pBlock->m_fIconBackRed, pBlock->m_fIconBackGreen, pBlock->m_fIconBackBlue, 1.0f);
    m_pBack->m_oPicture.m_iColour = m_uiBackColour;
    m_pBack->m_uiTargetColour = m_uiBackColour;
    m_pBack->m_fColourSpeed = pBlock->m_fIconBackColourSpeed;
    m_pBack->m_fColourDelay = pBlock->m_fIconBackColourDelay;
    m_pBack->m_pOwner = this;
    m_pBack->m_fAlphaDelay = pBlock->m_fIconFadeDelay;
    m_pBack->m_fAlphaSpeed = pBlock->m_fIconFadeSpeed;

    T2GUITextureSection *pBar = T2GUITextureSectionManager::GetTextureSection("BarBack");
    fW = pBar->GetWidth();
    fH = pBar->GetHeight();
    m_pArrowBar = new AGUIFadingPicture();
    m_pArrowBar->SetSize(fW, fH);
    m_pArrowBar->SetAttachment(4, 4);
    m_pArrowBar->SetPicture(pBar);
    m_pArrowBar->Show();
    m_pArrowBar->SetBaseColour(MakeColourFromFloats(pBlock->m_fArrowBarRed, pBlock->m_fArrowBarGreen, pBlock->m_fArrowBarBlue, 1.0f));
    m_pArrowBar->m_fAlphaDelay = pBlock->m_fIconFadeDelay;
    m_pArrowBar->m_fAlphaSpeed = pBlock->m_fIconFadeSpeed;

    m_pArrowBarHolder = new T2GUIRectangle();
    m_pArrowBarHolder->Create(fW * pBlock->m_fArrowBarWidth, fH);
    m_pArrowBarHolder->SetAttachment(5, 5);
    m_pArrowBarHolder->m_iColour = 0;
    m_pArrowBarHolder->Show();
    m_pArrowBarHolder->AddChildTail(m_pArrowBar);

    T2GUITextureSection *pCircle = T2GUITextureSectionManager::GetTextureSection("CircleBlob");
    fW = pCircle->GetWidth();
    fH = pCircle->GetHeight();
    m_pCircle = new AGUIFadingPicture();
    m_pCircle->SetSize(fW, fH);
    m_pCircle->SetAttachment(3, 3);
    m_pCircle->SetPicture(pCircle);
    m_pCircle->Show();
    m_pCircle->SetDimensions(fW * pBlock->m_fCircleScale, fH * pBlock->m_fCircleScale);
    m_pCircle->SetBaseColour(MakeColourFromFloats(pBlock->m_fCircleRed, pBlock->m_fCircleGreen, pBlock->m_fCircleBlue, 1.0f));
    m_pCircle->m_oTransform.Scale(pBlock->m_fArrowCircleScale, pBlock->m_fArrowCircleScale);
    m_pCircle->m_fAlphaDelay = pBlock->m_fIconFadeDelay;
    m_pCircle->m_fAlphaSpeed = pBlock->m_fIconFadeSpeed;

    AddChildTail(m_pBack);
    AddChildTail(m_pPortraitHolder);
    AddChildTail(m_pArrowBarHolder);
    SetOwnDimensions(fBackW, fBackH);
    m_uiFlags |= 1;
}

AHudCharacterIcon::~AHudCharacterIcon()
{
    if (m_pCircle) {
        m_pCircle->RemoveFromParent();
        if (m_pCircle)
            delete m_pCircle;
        m_pCircle = TNULL;
    }
    if (m_pBack) {
        m_pBack->RemoveFromParent();
        if (m_pBack)
            delete m_pBack;
        m_pBack = TNULL;
    }
    if (m_pPortrait) {
        m_pPortrait->RemoveFromParent();
        if (m_pPortrait)
            delete m_pPortrait;
        m_pPortrait = TNULL;
    }
    if (m_pPortraitHolder) {
        m_pPortraitHolder->RemoveFromParent();
        if (m_pPortraitHolder)
            delete m_pPortraitHolder;
        m_pPortraitHolder = TNULL;
    }
    if (m_pArrowBar) {
        m_pArrowBar->RemoveFromParent();
        if (m_pArrowBar)
            delete m_pArrowBar;
        m_pArrowBar = TNULL;
    }
    if (m_pArrowBarHolder) {
        m_pArrowBarHolder->RemoveFromParent();
        if (m_pArrowBarHolder)
            delete m_pArrowBarHolder;
        m_pArrowBarHolder = TNULL;
    }
}

void AHudCharacterIcon::SetPictureColour(TUINT32 a_uiColour)
{
    if (m_pPortrait)
        m_pPortrait->m_oPicture.m_iColour = a_uiColour;
}

void AHudCharacterIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pPlayer) {
        TINT iCharacter = m_pPlayer->m_iCharacterId;
        if (iCharacter != 4) {
            if (m_iShownCharacter != iCharacter) {
                TUINT32 uiColour = APlayerManager::ms_pSingleton->GetColour(iCharacter);
                SetPictureColour(uiColour);
                if (m_pBack->m_iColourRunning == 0)
                    m_pBack->StartColourAnimationFrom(1, uiColour, 0);
            }
            if (!m_pCircle->IsVisible())
                m_pCircle->Show();
            if (!m_pBack->IsVisible())
                m_pBack->Show();
            if (!m_pArrowBar->IsVisible())
                m_pArrowBar->Show();
        } else {
            AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
            m_pPortrait->m_oPicture.SetRGB(pBlock->m_fEmptySlotRed, pBlock->m_fEmptySlotGreen, pBlock->m_fEmptySlotBlue);
            if (m_pCircle->IsVisible() == TTRUE)
                m_pCircle->SetFlag(1, TFALSE);
        }
        m_iShownCharacter = iCharacter;
    }
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudCharacterIcon::StartFades()
{
    if (m_pPlayer->m_iCharacterId != 4)
        m_pPortrait->StartFade();
    else
        m_pPortrait->SetAnimatedAlpha(AHudData::ms_pSingleton->m_pBars->m_fPortraitStartAlpha);
    m_pCircle->StartFade();
    m_pBack->StartFade();
    m_pArrowBar->StartFade();
}

void AHudCharacterIcon::SetFadesRunning(TINT a_iRunning)
{
    m_pPortrait->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pCircle->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pBack->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pArrowBar->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudCharacterIcon::SetFaceTargetAlpha(TFLOAT a_fFaceTargetAlpha)
{
    m_pPortrait->m_fTargetAlpha = a_fFaceTargetAlpha;
}

void AHudCharacterIcon::SetTokenTargetAlpha(TFLOAT a_fTokenTargetAlpha)
{
    m_pBack->m_fTargetAlpha = a_fTokenTargetAlpha;
}

void AHudCharacterIcon::SetCountTargetAlpha(TFLOAT a_fCountTargetAlpha)
{
    m_pArrowBar->m_fTargetAlpha = a_fCountTargetAlpha;
}

void AHudCharacterIcon::SetBackTargetAlpha(TFLOAT a_fAlpha)
{
    m_pCircle->m_fTargetAlpha = a_fAlpha;
}

void AHudCharacterIcon::OnColourAnimationEnd()
{
    if (m_pBack) {
        m_pBack->m_oPicture.m_iColour = m_uiBackColour;
        m_pBack->SetAnimatedAlpha(m_pPortrait->GetAnimatedAlpha());
    }
}

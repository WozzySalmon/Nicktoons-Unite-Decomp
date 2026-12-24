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

// ---- AHudCharacterIcon: a character's HUD icon ----

AHudCharacterIcon::AHudCharacterIcon(APlayerEntity *a_pOwner, const TCHAR *a_szName)
{
    m_pUnkB4 = a_pOwner;
    m_iUnkB8 = 4;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    m_pUnkCC = TNULL;
    m_pUnkD0 = TNULL;
    m_uiUnkD4 = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    T2GUITextureSection *pBack = T2GUITextureSectionManager::GetTextureSection("SelectArrowBack");
    TFLOAT fW = pSection->GetWidth();
    TFLOAT fH = pSection->GetHeight();

    m_pUnkBC = new AGUIFadingPicture();
    m_pUnkBC->SetSize(fW, fH);
    m_pUnkBC->SetAttachment(4, 4);
    m_pUnkBC->SetPicture(pSection);
    m_pUnkBC->Show();
    m_pUnkBC->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkBC->m_fAlphaSpeed = pBlock->m_fUnkD8;

    m_pUnkC0 = new T2GUIRectangle();
    m_pUnkC0->Create(fW * pBlock->m_fArrowWidth, fH);
    m_pUnkC0->SetAttachment(3, 3);
    m_pUnkC0->m_iUnk3C = 0;
    m_pUnkC0->Show();
    m_pUnkC0->AddChildTail(m_pUnkBC);

    TFLOAT fBackW = pBack->GetWidth();
    TFLOAT fBackH = pBack->GetHeight();
    m_pUnkC4 = new AGUIFadingPicture();
    m_pUnkC4->SetSize(fBackW, fBackH);
    m_pUnkC4->SetAttachment(4, 4);
    m_pUnkC4->SetPicture(pBack);
    m_pUnkC4->Show();
    m_uiUnkD4 = Unk7F211480Colour(pBlock->m_fUnk124, pBlock->m_fUnk128, pBlock->m_fUnk12C, 1.0f);
    m_pUnkC4->m_oPicture.m_iUnk3C = m_uiUnkD4;
    m_pUnkC4->m_uiUnk60 = m_uiUnkD4;
    m_pUnkC4->m_fColourSpeed = pBlock->m_fUnk130;
    m_pUnkC4->m_fUnk68 = pBlock->m_fUnk134;
    m_pUnkC4->m_pOwner = this;
    m_pUnkC4->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkC4->m_fAlphaSpeed = pBlock->m_fUnkD8;

    T2GUITextureSection *pBar = T2GUITextureSectionManager::GetTextureSection("BarBack");
    fW = pBar->GetWidth();
    fH = pBar->GetHeight();
    m_pUnkC8 = new AGUIFadingPicture();
    m_pUnkC8->SetSize(fW, fH);
    m_pUnkC8->SetAttachment(4, 4);
    m_pUnkC8->SetPicture(pBar);
    m_pUnkC8->Show();
    m_pUnkC8->SetBaseColour(Unk7F211480Colour(pBlock->m_fUnk64, pBlock->m_fUnk68, pBlock->m_fUnk6C, 1.0f));
    m_pUnkC8->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkC8->m_fAlphaSpeed = pBlock->m_fUnkD8;

    m_pUnkCC = new T2GUIRectangle();
    m_pUnkCC->Create(fW * pBlock->m_fArrowBarWidth, fH);
    m_pUnkCC->SetAttachment(5, 5);
    m_pUnkCC->m_iUnk3C = 0;
    m_pUnkCC->Show();
    m_pUnkCC->AddChildTail(m_pUnkC8);

    T2GUITextureSection *pCircle = T2GUITextureSectionManager::GetTextureSection("CircleBlob");
    fW = pCircle->GetWidth();
    fH = pCircle->GetHeight();
    m_pUnkD0 = new AGUIFadingPicture();
    m_pUnkD0->SetSize(fW, fH);
    m_pUnkD0->SetAttachment(3, 3);
    m_pUnkD0->SetPicture(pCircle);
    m_pUnkD0->Show();
    m_pUnkD0->SetDimensions(fW * pBlock->m_fUnk14C, fH * pBlock->m_fUnk14C);
    m_pUnkD0->SetBaseColour(Unk7F211480Colour(pBlock->m_fUnk158, pBlock->m_fUnk15C, pBlock->m_fUnk160, 1.0f));
    m_pUnkD0->m_oTransform.Scale(pBlock->m_fArrowCircleScale, pBlock->m_fArrowCircleScale);
    m_pUnkD0->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkD0->m_fAlphaSpeed = pBlock->m_fUnkD8;

    AddChildTail(m_pUnkC4);
    AddChildTail(m_pUnkC0);
    AddChildTail(m_pUnkCC);
    Unk7F2AC9D8(fBackW, fBackH);
    m_uiFlags |= 1;
}

AHudCharacterIcon::~AHudCharacterIcon()
{
    if (m_pUnkD0) {
        m_pUnkD0->RemoveFromParent();
        if (m_pUnkD0)
            delete m_pUnkD0;
        m_pUnkD0 = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkCC) {
        m_pUnkCC->RemoveFromParent();
        if (m_pUnkCC)
            delete m_pUnkCC;
        m_pUnkCC = TNULL;
    }
}

void AHudCharacterIcon::SetPictureColour(TUINT32 a_uiColour)
{
    if (m_pUnkBC)
        m_pUnkBC->m_oPicture.m_iUnk3C = a_uiColour;
}

void AHudCharacterIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pUnkB4) {
        TINT iCharacter = m_pUnkB4->m_iCharacterId;
        if (iCharacter != 4) {
            if (m_iUnkB8 != iCharacter) {
                TUINT32 uiColour = APlayerManager::ms_pSingleton->GetColour(iCharacter);
                SetPictureColour(uiColour);
                if (m_pUnkC4->m_iColourRunning == 0)
                    m_pUnkC4->StartColourAnimationFrom(1, uiColour, 0);
            }
            if (!m_pUnkD0->IsVisible())
                m_pUnkD0->Show();
            if (!m_pUnkC4->IsVisible())
                m_pUnkC4->Show();
            if (!m_pUnkC8->IsVisible())
                m_pUnkC8->Show();
        } else {
            AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
            m_pUnkBC->m_oPicture.SetRGB(pBlock->m_fUnk108, pBlock->m_fUnk10C, pBlock->m_fUnk110);
            if (m_pUnkD0->IsVisible() == TTRUE)
                m_pUnkD0->SetFlag(1, TFALSE);
        }
        m_iUnkB8 = iCharacter;
    }
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudCharacterIcon::StartFades()
{
    if (m_pUnkB4->m_iCharacterId != 4)
        m_pUnkBC->StartFade();
    else
        m_pUnkBC->SetAnimatedAlpha(AHudData::ms_pSingleton->m_pBars->m_fUnk114);
    m_pUnkD0->StartFade();
    m_pUnkC4->StartFade();
    m_pUnkC8->StartFade();
}

void AHudCharacterIcon::SetFadesRunning(TINT a_iRunning)
{
    m_pUnkBC->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkD0->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkC4->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkC8->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudCharacterIcon::SetFaceFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkBC->m_fUnk74 = a_fUnk;
}

void AHudCharacterIcon::SetTokenFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkC4->m_fUnk74 = a_fUnk;
}

void AHudCharacterIcon::SetCountFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkC8->m_fUnk74 = a_fUnk;
}

void AHudCharacterIcon::SetBackFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkD0->m_fUnk74 = a_fUnk;
}

void AHudCharacterIcon::OnColourAnimationEnd()
{
    if (m_pUnkC4) {
        m_pUnkC4->m_oPicture.m_iUnk3C = m_uiUnkD4;
        m_pUnkC4->SetAnimatedAlpha(m_pUnkBC->GetAnimatedAlpha());
    }
}

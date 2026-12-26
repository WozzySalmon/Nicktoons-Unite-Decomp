// Unit 0x7F20E668-0x7F20EFA4: AHudCountIcon.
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
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

// ---- AHudCountIcon: a HUD icon with six children ----

// ---- AHudCountIcon: the constructor ----

AHudCountIcon::AHudCountIcon(TINT a_iTarget, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_pText1 = TNULL;
    m_pText1Holder = TNULL;
    m_pText2 = TNULL;
    m_pText2Holder = TNULL;
    m_pPicture = TNULL;
    m_pPictureHolder = TNULL;
    m_oCounter.SetTarget(a_iTarget);
    m_oCounter.m_iSound = -1;
    m_oCounter.m_iRunning = 1;
    m_oCounter.m_fShown = 0.0f;
    m_oCounter.m_pFont = TNULL;
    AHudMenuData *pBlock = AHudData::ms_pSingleton->m_pMenu;
    TUINT32 uiColour = MakeColourFromFloats(pBlock->m_fCountRed, pBlock->m_fCountGreen, pBlock->m_fCountBlue, 1.0f);

    T2GUIFont *pFont = g_pElektronFont;
    m_pText1 = new AGUIFadingText();
    const TWCHAR *wszTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_REALITY_RECALLS);
    m_pText1->SetUpText(pFont, wszTitle, pBlock->m_fCountTextWidth);
    m_pText1->SetAttachment(3, 3);
    m_pText1->m_oText.SetAttachment(3, 3);
    m_pText1->m_oText.m_iColour = uiColour;
    m_pText1->m_oText.SetAlignment(0);
    m_pText1->SetFlag(1, TTRUE);
    TFLOAT fW1, fH1;
    m_pText1->GetDimensions(fW1, fH1);

    m_pText1Holder = new T2GUIRectangle();
    m_pText1Holder->Create(pBlock->m_fCountTextWidth, pFont->GetLineHeight());
    m_pText1Holder->SetAttachment(3, 3);
    m_pText1Holder->SetFlag(1, TTRUE);
    m_pText1Holder->m_iColour = 0;

    FormatTags(m_oCounter.m_awszText, 0x20, ALocaleString::MENU_TOKENS, PPropertyValue(0));
    m_oCounter.m_pFont = g_pMediumFont;
    m_pText2 = new AGUIFadingText();
    m_pText2->SetUpText(m_oCounter.m_pFont, m_oCounter.m_awszText, m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, 1.0f));
    m_pText2->SetAttachment(5, 5);
    m_pText2->SetFlag(1, TTRUE);
    m_pText2->m_oText.m_iColour = uiColour;
    m_pText2->m_oText.SetAlignment(0);
    TFLOAT fW, fH;
    m_pText2->GetDimensions(fW, fH);

    m_pText2Holder = new T2GUIRectangle();
    m_pText2Holder->Create(pBlock->m_fCountValueWidth, fH);
    m_pText2Holder->SetAttachment(3, 5);
    m_pText2Holder->SetFlag(1, TTRUE);
    m_pText2Holder->m_iColour = 0;

    T2GUITextureSection *pEntry = T2GUITextureSectionManager::GetTextureSection("LivesBg");
    m_pPicture = new AGUIFadingPicture();
    m_pPicture->SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPicture->SetAttachment(4, 4);
    m_pPicture->SetPicture(pEntry);
    m_pPicture->SetFlag(1, TTRUE);
    m_pPicture->m_oTransform.Scale(pBlock->m_fCountPictureScale, pBlock->m_fCountPictureScale);
    TFLOAT fW2, fH2;
    m_pPicture->GetDimensions(fW2, fH2);

    m_pPictureHolder = new T2GUIRectangle();
    m_pPictureHolder->Create(fW2, fH2);
    m_pPictureHolder->SetAttachment(5, 5);
    m_pPictureHolder->SetFlag(1, TTRUE);
    m_pPictureHolder->m_iColour = 0;

    m_pText1Holder->AddChildTail(m_pText1);
    AddChildTail(m_pText1Holder);
    m_pText2Holder->AddChildTail(m_pText2);
    m_pPictureHolder->AddChildTail(m_pPicture);
    m_pPictureHolder->AddChildTail(m_pText2Holder);
    AddChildTail(m_pPictureHolder);
    SetOwnDimensions(a_fWidth, a_fHeight);
    m_uiFlags |= 1;
}

AHudCountIcon::~AHudCountIcon()
{
    if (m_pText1) {
        m_pText1->RemoveFromParent();
        if (m_pText1)
            delete m_pText1;
        m_pText1 = TNULL;
    }
    if (m_pText1Holder) {
        m_pText1Holder->RemoveFromParent();
        if (m_pText1Holder)
            delete m_pText1Holder;
        m_pText1Holder = TNULL;
    }
    if (m_pText2) {
        m_pText2->RemoveFromParent();
        if (m_pText2)
            delete m_pText2;
        m_pText2 = TNULL;
    }
    if (m_pText2Holder) {
        m_pText2Holder->RemoveFromParent();
        if (m_pText2Holder)
            delete m_pText2Holder;
        m_pText2Holder = TNULL;
    }
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
    if (m_pPictureHolder) {
        m_pPictureHolder->RemoveFromParent();
        if (m_pPictureHolder)
            delete m_pPictureHolder;
        m_pPictureHolder = TNULL;
    }
}

// Rolls the number up towards m_oCounter.m_fTarget (the huddata 0x2C block's 0x190 is
// the time it takes), with the counting sound while it moves.
void AHudCountIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_oCounter.m_fTarget > m_oCounter.m_fShown) {
        m_oCounter.m_fShown += m_oCounter.m_fTarget * a_fDeltaTime / AHudData::ms_pSingleton->m_pMenu->m_fRollUpTime;
        TMath::Clip(m_oCounter.m_fShown, 0.0f, m_oCounter.m_fTarget);
        SetCountSound(1);
        FormatTags(m_oCounter.m_awszText, 0x20, ALocaleString::MENU_TOKENS, PPropertyValue(TMath::Round(m_oCounter.m_fShown)));
        m_pText2->GetText()->SetText(m_oCounter.m_awszText);
        if (m_oCounter.m_pFont) {
            TFLOAT fWidth, fHeight;
            m_pText2->GetText()->GetDimensions(fWidth, fHeight);
            m_pText2->SetDimensions(m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, 1.0f), fHeight);
            m_pText2->GetText()->SetLayoutWidth(m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, 1.0f));
        }
    } else {
        SetCountSound(0);
        if (m_oCounter.m_iRunning == 1) {
            ASoundManager::ms_pSingleton->PlayCue(3);
            m_oCounter.m_iRunning = 0;
        }
    }
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudCountIcon::Render()
{
    T2GUIElement::Render();
}

void AHudCountIcon::SetCountSound(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_oCounter.m_iSound == -1)
            m_oCounter.m_iSound = ASoundManager::ms_pSingleton->PlayCue(0xC);
    } else if (m_oCounter.m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_oCounter.m_iSound);
        m_oCounter.m_iSound = -1;
    }
}

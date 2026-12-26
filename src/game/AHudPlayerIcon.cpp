// Unit 0x7F20C4B8-0x7F20CD9C: AHudPlayerIcon.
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

// ---- AHudPlayerIcon: a player's HUD icon ----

AHudPlayerIcon::AHudPlayerIcon(APlayerEntity *a_pPlayer, TFLOAT a_fScale)
    : m_pFont(TNULL), m_pNumber(TNULL), m_pPortrait(TNULL), m_pPortrait2(TNULL), m_pArrow(TNULL), m_pHolder(TNULL),
      m_iNumber(0), m_pPlayer(a_pPlayer), m_iLastController(4)
{
    AHudPlayerIconData *pBlock = AHudData::ms_pSingleton->m_pPlayerIcons;
    m_pFont = g_pMediumFont;
    UpdateCount(a_pPlayer);
    FormatTags(m_awszNumber, 0x20, ALocaleString::ANickTokens_LevelThreeLeft, PPropertyValue(m_iNumber));
    TUINT32 uiColour = MakeColourFromFloats(pBlock->m_fNameR, pBlock->m_fNameG, pBlock->m_fNameB, 1.0f);

    m_pNumber = new AGUIFadingText();
    m_pNumber->SetUpText(m_pFont, m_awszNumber, m_pFont->GetTextWidth(m_awszNumber, 1.0f));
    m_pNumber->m_iPivot = m_pNumber->m_iAnchor = 8;
    m_pNumber->m_uiFlags |= 1;
    m_pNumber->m_oTransform.Scale(pBlock->m_fNameScale, pBlock->m_fNameScale);
    m_pNumber->m_oText.m_iColour = uiColour;
    m_pNumber->m_oText.SetFixedSize(1, pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pNumber->SetDimensions(pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pNumber->m_oText.SetAlignment(0);

    T2GUITextureSection *pEntry = AInGameHud::ms_pSingleton->GetCharacterIcon(a_pPlayer->m_iPlayerIndex);
    m_pPortrait = new AGUIFadingPicture();
    m_pPortrait->SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPortrait->SetAttachment(4, 7);
    m_pPortrait->SetPicture(pEntry);
    m_pPortrait->m_uiFlags |= 1;
    m_pPortrait->SetTransform(pBlock->m_fPortraitX, pBlock->m_fPortraitY, 0.0f);
    m_pPortrait->m_oTransform.Scale(a_fScale, a_fScale);

    m_pPortrait2 = new AGUIFadingPicture();
    m_pPortrait2->SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPortrait2->SetAttachment(4, 7);
    m_pPortrait2->SetPicture(pEntry);
    m_pPortrait2->m_uiFlags |= 1;
    m_pPortrait2->SetTransform(pBlock->m_fPortraitX - pBlock->m_fPortraitShadowX, pBlock->m_fPortraitY + pBlock->m_fPortraitShadowY, 0.0f);
    m_pPortrait2->m_oTransform.Scale(a_fScale, a_fScale);
    m_pPortrait2->m_oPicture.m_iColour = 0xFF;

    T2GUITextureSection *pArrow = T2GUITextureSectionManager::GetTextureSection("SelectArrow");
    m_pArrow = new AGUIFadingPicture();
    m_pArrow->SetSize((TFLOAT)(pArrow->m_iRight - pArrow->m_iLeft), (TFLOAT)(pArrow->m_iBottom - pArrow->m_iTop));
    m_pArrow->m_iPivot = m_pArrow->m_iAnchor = 7;
    m_pArrow->SetPicture(pArrow);
    m_pArrow->m_uiFlags |= 1;
    m_pArrow->m_oTransform.Scale(pBlock->m_fArrowScale, pBlock->m_fArrowScale);
    TFLOAT fWidth, fHeight;
    m_pArrow->GetDimensions(fWidth, fHeight);

    m_pHolder = new T2GUIRectangle();
    m_pHolder->Create(fWidth, fHeight);
    m_pHolder->m_iPivot = m_pHolder->m_iAnchor = 6;
    m_pHolder->m_uiFlags |= 1;
    m_pHolder->m_iColour = 0;
    SetDimensions(pBlock->m_fWidth, pBlock->m_fHeight);
    m_pHolder->AddChildTail(m_pArrow);
    m_pHolder->AddChildTail(m_pPortrait2);
    m_pHolder->AddChildTail(m_pPortrait);
    AddChildTail(m_pHolder);
    AddChildTail(m_pNumber);
}

AHudPlayerIcon::~AHudPlayerIcon()
{
    if (m_pPortrait2) {
        m_pPortrait2->RemoveFromParent();
        if (m_pPortrait2)
            delete m_pPortrait2;
        m_pPortrait2 = TNULL;
    }
    if (m_pPortrait) {
        m_pPortrait->RemoveFromParent();
        if (m_pPortrait)
            delete m_pPortrait;
        m_pPortrait = TNULL;
    }
    if (m_pArrow) {
        m_pArrow->RemoveFromParent();
        if (m_pArrow)
            delete m_pArrow;
        m_pArrow = TNULL;
    }
    if (m_pHolder) {
        m_pHolder->RemoveFromParent();
        if (m_pHolder)
            delete m_pHolder;
        m_pHolder = TNULL;
    }
    if (m_pNumber) {
        m_pNumber->RemoveFromParent();
        if (m_pNumber)
            delete m_pNumber;
        m_pNumber = TNULL;
    }
}

void AHudPlayerIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pPlayer) {
        TINT iController = m_pPlayer->m_iCharacterId;
        if (iController != 4) {
            if (m_iLastController != iController) {
                SetPictureColour(APlayerManager::ms_pSingleton->GetColour(iController));
                m_pArrow->m_uiFlags |= 1;
            }
        } else if (m_pArrow->IsVisible() == TTRUE) {
            m_pArrow->m_uiFlags &= ~1;
        }
        m_iLastController = iController;
    }
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudPlayerIcon::UpdateCount(APlayerEntity *a_pPlayer)
{
    if (ATokenManager::IsSingletonCreated() == TTRUE) {
        if (a_pPlayer->m_iCharacterId != 4)
            m_iNumber = ATokenManager::ms_pSingleton->GetTokens(a_pPlayer->m_iCharacterId);
        else
            m_iNumber = 0;
    }
}

void AHudPlayerIcon::SetPictureColour(TUINT32 a_uiColour)
{
    if (m_pArrow)
        m_pArrow->m_oPicture.m_iColour = a_uiColour;
}

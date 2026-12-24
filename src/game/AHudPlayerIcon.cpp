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
#include "game/TUnk7F219FDC.h"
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
#include "game/TUnk801956C0.h"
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

// ---- AHudPlayerIcon: a player's HUD icon ----

AHudPlayerIcon::AHudPlayerIcon(APlayerEntity *a_pPlayer, TFLOAT a_fScale)
    : m_pFont(TNULL), m_pUnkB8(TNULL), m_pUnkBC(TNULL), m_pUnkC0(TNULL), m_pUnkC4(TNULL), m_pUnkC8(TNULL),
      m_iUnkCC(0), m_pPlayer(a_pPlayer), m_iUnkD4(4)
{
    TUnk8019565C38 *pBlock = AHudData::ms_pSingleton->m_pUnk38;
    m_pFont = TUnk801956C0::ms_pUnk801956C4;
    UpdateCount(a_pPlayer);
    Unk7F0124B0(m_awszUnkD8, 0x20, 0x5D, PPropertyValue(m_iUnkCC));
    TUINT32 uiColour = Unk7F211480Colour(pBlock->m_fNameR, pBlock->m_fNameG, pBlock->m_fNameB, 1.0f);

    m_pUnkB8 = new AGUIFadingText();
    m_pUnkB8->SetUpText((TINT)m_pFont, m_awszUnkD8, m_pFont->GetWidth(m_awszUnkD8, 1.0f));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 8;
    m_pUnkB8->m_uiFlags |= 1;
    m_pUnkB8->m_oTransform.Scale(pBlock->m_fNameScale, pBlock->m_fNameScale);
    m_pUnkB8->m_oText.m_iUnk3C = uiColour;
    m_pUnkB8->m_oText.SetFixedSize(1, pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pUnkB8->SetDimensions(pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pUnkB8->m_oText.SetUnk58(0);

    T2GUITextureSection *pEntry = AInGameHud::ms_pSingleton->GetCharacterIcon(a_pPlayer->m_pUnk318);
    m_pUnkBC = new AGUIFadingPicture();
    m_pUnkBC->SetSize((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->SetAttachment(4, 7);
    m_pUnkBC->SetPicture(pEntry);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->SetTransform(pBlock->m_fUnk48, pBlock->m_fUnk44, 0.0f);
    m_pUnkBC->m_oTransform.Scale(a_fScale, a_fScale);

    m_pUnkC0 = new AGUIFadingPicture();
    m_pUnkC0->SetSize((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC0->SetAttachment(4, 7);
    m_pUnkC0->SetPicture(pEntry);
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->SetTransform(pBlock->m_fUnk48 - pBlock->m_fUnk50, pBlock->m_fUnk44 + pBlock->m_fUnk54, 0.0f);
    m_pUnkC0->m_oTransform.Scale(a_fScale, a_fScale);
    m_pUnkC0->m_oPicture.m_iUnk3C = 0xFF;

    T2GUITextureSection *pArrow = Unk7F2AECAC("SelectArrow");
    m_pUnkC4 = new AGUIFadingPicture();
    m_pUnkC4->SetSize((TFLOAT)(pArrow->m_iUnk10 - pArrow->m_iUnk08), (TFLOAT)(pArrow->m_iUnk14 - pArrow->m_iUnk0C));
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 7;
    m_pUnkC4->SetPicture(pArrow);
    m_pUnkC4->m_uiFlags |= 1;
    m_pUnkC4->m_oTransform.Scale(pBlock->m_fArrowScale, pBlock->m_fArrowScale);
    TFLOAT fWidth, fHeight;
    m_pUnkC4->GetDimensions(fWidth, fHeight);

    m_pUnkC8 = new T2GUIRectangle();
    m_pUnkC8->Create(fWidth, fHeight);
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 6;
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->m_iUnk3C = 0;
    SetDimensions(pBlock->m_fWidth, pBlock->m_fHeight);
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkC0);
    m_pUnkC8->AddChildTail(m_pUnkBC);
    AddChildTail(m_pUnkC8);
    AddChildTail(m_pUnkB8);
}

AHudPlayerIcon::~AHudPlayerIcon()
{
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
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void AHudPlayerIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pPlayer) {
        TINT iController = m_pPlayer->m_iUnk314;
        if (iController != 4) {
            if (m_iUnkD4 != iController) {
                SetPictureColour(APlayerManager::ms_pSingleton->GetColour(iController));
                m_pUnkC4->m_uiFlags |= 1;
            }
        } else if (m_pUnkC4->IsVisible() == TTRUE) {
            m_pUnkC4->m_uiFlags &= ~1;
        }
        m_iUnkD4 = iController;
    }
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudPlayerIcon::UpdateCount(APlayerEntity *a_pPlayer)
{
    if (ATokenManager::IsSingletonCreated() == TTRUE) {
        if (a_pPlayer->m_iUnk314 != 4)
            m_iUnkCC = ATokenManager::ms_pSingleton->GetTokens(a_pPlayer->m_iUnk314);
        else
            m_iUnkCC = 0;
    }
}

void AHudPlayerIcon::SetPictureColour(TUINT32 a_uiColour)
{
    if (m_pUnkC4)
        m_pUnkC4->m_oPicture.m_iUnk3C = a_uiColour;
}

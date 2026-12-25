// Unit 0x7F219740-0x7F21A4EC: AEndLevelScoreRow (include/game/AGUIFader.h), a
// player's row in the end-of-level column.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMath.h"
#include "toshi/PPropertyReader.h"
#include "game/T2GUIFont.h"
#include "game/AHudData.h"
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALocationIcon.h"
#include "game/AGUIMessagePrompt.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingText.h"
#include "game/AGUIFadingPicture.h"
#include "game/T2GUIRectangle.h"
#include "game/AInGameHud.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/APlayerEntity.h"
#include "toshi/T2GUITransform.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/AMenuFont.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudTimer.h"

// ---- AEndLevelScoreRow ----

// The player's name (game/AInGameHud.cpp).
const TWCHAR *GetPlayerName(TINT a_iPlayer) __asm__("GetPlayerName__Fi");

// Two of the game's fonts.
extern T2GUIFont *g_pMediumFont __asm__("g_pMediumFont");

extern T2GUIFont *g_pElektronFont __asm__("g_pElektronFont");

AEndLevelScoreRow::AEndLevelScoreRow(APlayerEntity *a_pPlayer, TFLOAT a_fScale, TINT a_iCount)
    : m_pName(TNULL), m_pFrame(TNULL), m_pCharacter(TNULL), m_pFrameAfterCharacter(TNULL), m_pFrameAfterCounter(TNULL), m_pCounter(TNULL),
      m_pToken(TNULL), m_pStar(TNULL), m_pFrameAfterStar(TNULL)
{
    m_pPlayer = a_pPlayer;
    m_oCounter.SetTarget(a_iCount);
    m_oCounter.m_iSound = -1;
    m_oCounter.m_iRunning = 1;
    m_oCounter.m_fShown = 0.0f;
    m_oCounter.m_pFont = TNULL;

    const TFLOAT fTextScale = 1.0f;
    AHudMenuData *pData = AHudData::ms_pSingleton->m_pMenu;
    T2GUIFont *pFont = g_pElektronFont;
    TUINT32 uiColour = Unk7F211480Colour(pData->m_afScoreNameColour[0], pData->m_afScoreNameColour[1], pData->m_afScoreNameColour[2], 1.0f);

    // The name.
    m_pName = new AGUIFadingText();
    const TWCHAR *wszName = GetPlayerName(a_pPlayer->m_iCharacterId);
    m_pName->SetUpText((TINT)pFont, wszName, pData->m_fScoreNameScale);
    m_pName->SetAttachment(3, 3);
    m_pName->m_oText.SetAttachment(3, 3);
    m_pName->m_oText.m_iColour = uiColour;
    m_pName->m_oText.SetUnk58(0);
    m_pName->Show();
    TFLOAT fNameWidth, fNameHeight;
    m_pName->GetDimensions(fNameWidth, fNameHeight);

    m_pFrame = new T2GUIRectangle();
    m_pFrame->Create(pData->m_fScoreNameScale, pFont->GetLineHeight());
    m_pFrame->SetAttachment(3, 3);
    m_pFrame->Show();
    m_pFrame->m_iColour = 0;

    // The character's picture.
    T2GUITextureSection *pSection = AInGameHud::ms_pSingleton->GetCharacterIcon(m_pPlayer->m_iPlayerIndex);
    m_pCharacter = new AGUIFadingPicture();
    m_pCharacter->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                          (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pCharacter->SetAttachment(4, 4);
    m_pCharacter->SetPicture(pSection);
    m_pCharacter->Show();
    m_pCharacter->m_oTransform.Scale(a_fScale, a_fScale);
    TFLOAT fPictureWidth, fPictureHeight;
    m_pCharacter->GetDimensions(fPictureWidth, fPictureHeight);

    m_pFrameAfterCharacter = new T2GUIRectangle();
    m_pFrameAfterCharacter->Create(pData->m_fScoreCountGap, fPictureHeight);
    m_pFrameAfterCharacter->SetAttachment(5, 3);
    m_pFrameAfterCharacter->Show();
    m_pFrameAfterCharacter->m_iColour = 0;

    // The counter.
    FormatTagsValue(m_oCounter.m_awszText, 0x20, 0x171, PPropertyValue(0));
    m_oCounter.m_pFont = g_pMediumFont;
    TUINT32 uiCounterColour = Unk7F211480Colour(pData->m_afScoreCountColour[0], pData->m_afScoreCountColour[1], pData->m_afScoreCountColour[2], 1.0f);
    m_pCounter = new AGUIFadingText();
    m_pCounter->SetUpText((TINT)m_oCounter.m_pFont, m_oCounter.m_awszText, m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, fTextScale));
    m_pCounter->SetAttachment(3, 5);
    m_pCounter->Show();
    m_pCounter->m_oText.m_iColour = uiCounterColour;
    m_pCounter->m_oText.SetUnk58(0);

    pSection = T2GUITextureSectionManager::GetTextureSection("NickTokenBit");
    m_pToken = new AGUIFadingPicture();
    m_pToken->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                          (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pToken->SetAttachment(5, 5);
    m_pToken->SetPicture(pSection);
    m_pToken->Show();
    m_pToken->m_oTransform.Scale(pData->m_fScoreTokenScale, pData->m_fScoreTokenScale);
    TFLOAT fCounterWidth, fCounterHeight;
    m_pCounter->GetDimensions(fCounterWidth, fCounterHeight);
    TFLOAT fTokenWidth, fTokenHeight;
    m_pToken->GetDimensions(fTokenWidth, fTokenHeight);

    m_pFrameAfterCounter = new T2GUIRectangle();
    m_pFrameAfterCounter->Create(pData->m_fScoreTokenGap, TMath::Max(fCounterHeight, fTokenHeight));
    m_pFrameAfterCounter->SetAttachment(5, 3);
    m_pFrameAfterCounter->Show();
    m_pFrameAfterCounter->m_iColour = 0;

    pSection = T2GUITextureSectionManager::GetTextureSection("StarBit");
    m_pStar = new AGUIFadingPicture();
    m_pStar->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                          (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pStar->SetAttachment(4, 4);
    m_pStar->SetPicture(pSection);
    m_pStar->Show();
    m_pStar->m_oTransform.Scale(pData->m_fScoreStarScale, pData->m_fScoreStarScale);
    TFLOAT fStarWidth, fStarHeight;
    m_pStar->GetDimensions(fStarWidth, fStarHeight);

    m_pFrameAfterStar = new T2GUIRectangle();
    m_pFrameAfterStar->Create(pData->m_fScoreStarGap, fStarHeight);
    m_pFrameAfterStar->SetAttachment(5, 3);
    m_pFrameAfterStar->Show();
    m_pFrameAfterStar->m_iColour = 0;

    m_pFrameAfterCharacter->AddChildTail(m_pCharacter);
    m_pFrame->AddChildTail(m_pName);
    m_pFrame->AddChildTail(m_pFrameAfterCharacter);
    m_pToken->AddChildTail(m_pCounter);
    m_pFrameAfterCounter->AddChildTail(m_pToken);
    m_pFrameAfterCharacter->AddChildTail(m_pFrameAfterCounter);
    AddChildTail(m_pFrame);

    TFLOAT fWidth = 0.0f;
    TFLOAT fW, fH;
    m_pFrame->GetDimensions(fW, fH);
    if (fH > fWidth)
        fWidth = fW;
    m_pFrameAfterCharacter->GetDimensions(fW, fH);
    fWidth += fW;
    m_pFrameAfterCounter->GetDimensions(fW, fH);
    SetDimensions(fWidth + fW, pData->m_fScoreRowHeight);
    Show();
}

AEndLevelScoreRow::~AEndLevelScoreRow()
{
    if (m_pStar) {
        m_pStar->RemoveFromParent();
        delete m_pStar;
        m_pStar = TNULL;
    }
    if (m_pFrameAfterStar) {
        m_pFrameAfterStar->RemoveFromParent();
        delete m_pFrameAfterStar;
        m_pFrameAfterStar = TNULL;
    }
    if (m_pCounter) {
        m_pCounter->RemoveFromParent();
        delete m_pCounter;
        m_pCounter = TNULL;
    }
    if (m_pToken) {
        m_pToken->RemoveFromParent();
        delete m_pToken;
        m_pToken = TNULL;
    }
    if (m_pFrameAfterCounter) {
        m_pFrameAfterCounter->RemoveFromParent();
        delete m_pFrameAfterCounter;
        m_pFrameAfterCounter = TNULL;
    }
    if (m_pCharacter) {
        m_pCharacter->RemoveFromParent();
        delete m_pCharacter;
        m_pCharacter = TNULL;
    }
    if (m_pFrameAfterCharacter) {
        m_pFrameAfterCharacter->RemoveFromParent();
        delete m_pFrameAfterCharacter;
        m_pFrameAfterCharacter = TNULL;
    }
    if (m_pName) {
        m_pName->RemoveFromParent();
        delete m_pName;
        m_pName = TNULL;
    }
    if (m_pFrame) {
        m_pFrame->RemoveFromParent();
        delete m_pFrame;
        m_pFrame = TNULL;
    }
}

void AEndLevelScoreRow::Tick(TFLOAT a_fDeltaTime)
{
    if (m_oCounter.m_fTarget > m_oCounter.m_fShown) {
        SetSound(1);
        m_oCounter.m_fShown = a_fDeltaTime * (TFLOAT)AHudData::ms_pSingleton->m_pMenu->m_iCountSpeed + m_oCounter.m_fShown;
        TMath::Clip(m_oCounter.m_fShown, 0.0f, m_oCounter.m_fTarget);
        FormatTagsValue(m_oCounter.m_awszText, 0x20, 0x171, PPropertyValue(TMath::Round(m_oCounter.m_fShown)));
        T2GUITextBox *pText = (T2GUITextBox *)((TUINT8 *)m_pCounter + 0xB8);
        pText->m_wszText = m_oCounter.m_awszText;
        pText->m_iHeightDirty = 1;
        if (m_oCounter.m_pFont) {
            TFLOAT fUnused, fHeight;
            T2GUITextBox *pBoxText = (T2GUITextBox *)((TUINT8 *)m_pCounter + 0xB8);
            pBoxText->GetDimensions(fUnused, fHeight);
            m_pCounter->SetDimensions(m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, 1.0f), fHeight);
            T2GUITextBox *pText2 = (T2GUITextBox *)((TUINT8 *)m_pCounter + 0xB8);
            pText2->m_fWidth = m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, 1.0f);
            pText2->m_iHeightDirty = 1;
        }
    } else {
        SetSound(0);
        if (m_oCounter.m_iRunning == 1) {
            ASoundManager::ms_pSingleton->PlayCue(3);
            m_oCounter.m_iRunning = 0;
        }
    }
    AGUIFader::Tick(a_fDeltaTime);
}

void AEndLevelScoreRow::SetSound(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_oCounter.m_iSound == -1)
            m_oCounter.m_iSound = ASoundManager::ms_pSingleton->PlayCue(0xC);
    } else if (m_oCounter.m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_oCounter.m_iSound);
        m_oCounter.m_iSound = -1;
    }
}

void AEndLevelScoreRow::Render()
{
    T2GUIElement::Render();
}

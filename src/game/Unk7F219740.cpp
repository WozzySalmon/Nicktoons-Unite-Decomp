// Unit 0x7F219740-0x7F21A4EC: AEndLevelScoreRow (include/game/TUnk7F219FDC.h), a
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
#include "game/TUnk7F219FDC.h"
#include "game/AGUIFadingText.h"
#include "game/AGUIFadingPicture.h"
#include "game/T2GUIRectangle.h"
#include "game/AInGameHud.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/APlayerEntity.h"
#include "toshi/T2GUITransform.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudTimer.h"

// ---- AEndLevelScoreRow ----

// The player's name (game/AInGameHud.cpp).
const TWCHAR *GetPlayerName(TINT a_iPlayer) __asm__("GetPlayerName__Fi");

// Two of the game's fonts.
extern T2GUIFont *lbl_801956C4 __asm__("lbl_801956C4");

extern T2GUIFont *lbl_801956C8 __asm__("lbl_801956C8");

AEndLevelScoreRow::AEndLevelScoreRow(APlayerEntity *a_pPlayer, TFLOAT a_fScale, TINT a_iCount)
    : m_pUnkB4(TNULL), m_pUnkB8(TNULL), m_pUnkBC(TNULL), m_pUnkC0(TNULL), m_pUnkC4(TNULL), m_pUnkC8(TNULL),
      m_pUnkCC(TNULL), m_pUnkD0(TNULL), m_pUnkD4(TNULL)
{
    m_pPlayer = a_pPlayer;
    m_oCounter.SetTarget(a_iCount);
    m_oCounter.m_iSound = -1;
    m_oCounter.m_iUnk50 = 1;
    m_oCounter.m_fShown = 0.0f;
    m_oCounter.m_pFont = TNULL;

    const TFLOAT fTextScale = 1.0f;
    TUnk8019565C2C *pData = AHudData::ms_pSingleton->m_pUnk2C;
    T2GUIFont *pFont = lbl_801956C8;
    TUINT32 uiColour = Unk7F211480Colour(pData->m_afUnkE8[0], pData->m_afUnkE8[1], pData->m_afUnkE8[2], 1.0f);

    // The name.
    m_pUnkB4 = new AGUIFadingText();
    const TWCHAR *wszName = GetPlayerName(a_pPlayer->m_iUnk314);
    m_pUnkB4->SetUpText((TINT)pFont, wszName, pData->m_fUnk110);
    m_pUnkB4->SetAttachment(3, 3);
    m_pUnkB4->m_oText.SetAttachment(3, 3);
    m_pUnkB4->m_oText.m_iUnk3C = uiColour;
    m_pUnkB4->m_oText.SetUnk58(0);
    m_pUnkB4->Show();
    TFLOAT fNameWidth, fNameHeight;
    m_pUnkB4->GetDimensions(fNameWidth, fNameHeight);

    m_pUnkB8 = new T2GUIRectangle();
    m_pUnkB8->Create(pData->m_fUnk110, pFont->GetLineHeight());
    m_pUnkB8->SetAttachment(3, 3);
    m_pUnkB8->Show();
    m_pUnkB8->m_iUnk3C = 0;

    // The character's picture.
    T2GUITextureSection *pSection = AInGameHud::ms_pSingleton->GetCharacterIcon(m_pPlayer->m_pUnk318);
    m_pUnkBC = new AGUIFadingPicture();
    m_pUnkBC->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkBC->SetAttachment(4, 4);
    m_pUnkBC->SetPicture(pSection);
    m_pUnkBC->Show();
    m_pUnkBC->m_oTransform.Scale(a_fScale, a_fScale);
    TFLOAT fPictureWidth, fPictureHeight;
    m_pUnkBC->GetDimensions(fPictureWidth, fPictureHeight);

    m_pUnkC0 = new T2GUIRectangle();
    m_pUnkC0->Create(pData->m_fUnk170, fPictureHeight);
    m_pUnkC0->SetAttachment(5, 3);
    m_pUnkC0->Show();
    m_pUnkC0->m_iUnk3C = 0;

    // The counter.
    Unk7F0124B0(m_oCounter.m_awszText, 0x20, 0x171, PPropertyValue(0));
    m_oCounter.m_pFont = lbl_801956C4;
    TUINT32 uiCounterColour = Unk7F211480Colour(pData->m_afUnkF4[0], pData->m_afUnkF4[1], pData->m_afUnkF4[2], 1.0f);
    m_pUnkC8 = new AGUIFadingText();
    m_pUnkC8->SetUpText((TINT)m_oCounter.m_pFont, m_oCounter.m_awszText, m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, fTextScale));
    m_pUnkC8->SetAttachment(3, 5);
    m_pUnkC8->Show();
    m_pUnkC8->m_oText.m_iUnk3C = uiCounterColour;
    m_pUnkC8->m_oText.SetUnk58(0);

    pSection = T2GUITextureSectionManager::GetTextureSection("NickTokenBit");
    m_pUnkCC = new AGUIFadingPicture();
    m_pUnkCC->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkCC->SetAttachment(5, 5);
    m_pUnkCC->SetPicture(pSection);
    m_pUnkCC->Show();
    m_pUnkCC->m_oTransform.Scale(pData->m_fUnk118, pData->m_fUnk118);
    TFLOAT fCounterWidth, fCounterHeight;
    m_pUnkC8->GetDimensions(fCounterWidth, fCounterHeight);
    TFLOAT fTokenWidth, fTokenHeight;
    m_pUnkCC->GetDimensions(fTokenWidth, fTokenHeight);

    m_pUnkC4 = new T2GUIRectangle();
    m_pUnkC4->Create(pData->m_fUnk114, TMath::Max(fCounterHeight, fTokenHeight));
    m_pUnkC4->SetAttachment(5, 3);
    m_pUnkC4->Show();
    m_pUnkC4->m_iUnk3C = 0;

    pSection = T2GUITextureSectionManager::GetTextureSection("StarBit");
    m_pUnkD0 = new AGUIFadingPicture();
    m_pUnkD0->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkD0->SetAttachment(4, 4);
    m_pUnkD0->SetPicture(pSection);
    m_pUnkD0->Show();
    m_pUnkD0->m_oTransform.Scale(pData->m_fUnk11C, pData->m_fUnk11C);
    TFLOAT fStarWidth, fStarHeight;
    m_pUnkD0->GetDimensions(fStarWidth, fStarHeight);

    m_pUnkD4 = new T2GUIRectangle();
    m_pUnkD4->Create(pData->m_fUnk168, fStarHeight);
    m_pUnkD4->SetAttachment(5, 3);
    m_pUnkD4->Show();
    m_pUnkD4->m_iUnk3C = 0;

    m_pUnkC0->AddChildTail(m_pUnkBC);
    m_pUnkB8->AddChildTail(m_pUnkB4);
    m_pUnkB8->AddChildTail(m_pUnkC0);
    m_pUnkCC->AddChildTail(m_pUnkC8);
    m_pUnkC4->AddChildTail(m_pUnkCC);
    m_pUnkC0->AddChildTail(m_pUnkC4);
    AddChildTail(m_pUnkB8);

    TFLOAT fWidth = 0.0f;
    TFLOAT fW, fH;
    m_pUnkB8->GetDimensions(fW, fH);
    if (fH > fWidth)
        fWidth = fW;
    m_pUnkC0->GetDimensions(fW, fH);
    fWidth += fW;
    m_pUnkC4->GetDimensions(fW, fH);
    SetDimensions(fWidth + fW, pData->m_fUnk198);
    Show();
}

AEndLevelScoreRow::~AEndLevelScoreRow()
{
    if (m_pUnkD0) {
        m_pUnkD0->RemoveFromParent();
        delete m_pUnkD0;
        m_pUnkD0 = TNULL;
    }
    if (m_pUnkD4) {
        m_pUnkD4->RemoveFromParent();
        delete m_pUnkD4;
        m_pUnkD4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkCC) {
        m_pUnkCC->RemoveFromParent();
        delete m_pUnkCC;
        m_pUnkCC = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkB4) {
        m_pUnkB4->RemoveFromParent();
        delete m_pUnkB4;
        m_pUnkB4 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void AEndLevelScoreRow::Tick(TFLOAT a_fDeltaTime)
{
    if (m_oCounter.m_fTarget > m_oCounter.m_fShown) {
        SetSound(1);
        m_oCounter.m_fShown = a_fDeltaTime * (TFLOAT)AHudData::ms_pSingleton->m_pUnk2C->m_iUnk124 + m_oCounter.m_fShown;
        TMath::Clip(m_oCounter.m_fShown, 0.0f, m_oCounter.m_fTarget);
        Unk7F0124B0(m_oCounter.m_awszText, 0x20, 0x171, PPropertyValue(TMath::Round(m_oCounter.m_fShown)));
        T2GUITextBox *pText = (T2GUITextBox *)((TUINT8 *)m_pUnkC8 + 0xB8);
        pText->m_pUnk4C = m_oCounter.m_awszText;
        pText->m_iUnk5C = 1;
        if (m_oCounter.m_pFont) {
            TFLOAT fUnused, fHeight;
            T2GUITextBox *pBoxText = (T2GUITextBox *)((TUINT8 *)m_pUnkC8 + 0xB8);
            pBoxText->GetDimensions(fUnused, fHeight);
            m_pUnkC8->SetDimensions(m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, 1.0f), fHeight);
            T2GUITextBox *pText2 = (T2GUITextBox *)((TUINT8 *)m_pUnkC8 + 0xB8);
            pText2->m_fUnk34 = m_oCounter.m_pFont->GetTextWidth(m_oCounter.m_awszText, 1.0f);
            pText2->m_iUnk5C = 1;
        }
    } else {
        SetSound(0);
        if (m_oCounter.m_iUnk50 == 1) {
            ASoundManager::ms_pSingleton->PlayCue(3);
            m_oCounter.m_iUnk50 = 0;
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

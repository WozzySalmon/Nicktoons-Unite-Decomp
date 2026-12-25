// Unit 0x7F018898-0x7F019BD4: APictureHudElement, the floating score text HUD
// element (include/game/AFloatHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "toshi/T2Locale.h"
#include "game/AHudShownState.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUITextBox.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "game/ASubquestItemManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "game/ACalamitous.h"
#include "game/AFreeCamera.h"
#include "game/AGameStateController.h"

// The 1.0f the score-text width function reads by address.
static const TFLOAT s_f_800466DC = 1.0f;

APictureHudElement::APictureHudElement(TUINT32 a_uiUnk)
    : AHudElement(2), m_iUnk18(0), m_pCharacter((ANTCharEntity *)a_uiUnk), m_pShown(TNULL),
      m_oPictures(10, 0), m_pShownText(TNULL), m_oTexts(10, 0), m_iUnk48(0)
{
    m_iNormalColour = 0xFF;
    m_iPicture = -1;
    m_iText = -1;
}

APictureHudElement::~APictureHudElement()
{
}

void APictureHudElement::SetHudRecord(AHudRecord a_oRecord)
{
    *(AHudRecord *)&m_oRecord = a_oRecord;
}

TBOOL APictureHudElement::OnAttach()
{
    if (m_oRecord.m_wszText) {
        TINT iWidth = (TINT)m_oRecord.m_pFont->GetTextWidth(m_oRecord.m_wszText, s_f_800466DC);
        AddText(m_oRecord.m_wszText, m_oRecord.m_pFont, m_oRecord.m_iTextX - iWidth,
                    m_oRecord.m_iTextY, m_oRecord.m_iShadowX, m_oRecord.m_iShadowY);
        m_iText = 0;
        m_pShownText = &m_oTexts[0];
    }
    if (m_oRecord.m_szPicture) {
        AddPicture(m_oRecord.m_szPicture, m_oRecord.m_iPictureX, m_oRecord.m_iPictureY);
        m_pShown = m_oPictures[0];
        m_iPicture = 0;
    }
    if (m_pShown)
        m_iNormalColour = m_pShown->m_oPicture.m_iColour;
    return TTRUE;
}

void APictureHudElement::OnDetach()
{
    for (TArray<AGUIFadingPicture *>::Iterator it = m_oPictures.Begin(); it != m_oPictures.End(); ++it) {
        (*it)->RemoveFromParent();
        delete *it;
    }
    m_oPictures.FreeData();
    m_pShown = TNULL;

    for (TArray<TextPair>::Iterator it = m_oTexts.Begin(); it != m_oTexts.End(); ++it) {
        if (it->m_pText) {
            it->m_pText->RemoveFromParent();
            delete it->m_pText;
            it->m_pText = TNULL;
        }
        if (it->m_pShadow) {
            it->m_pShadow->RemoveFromParent();
            delete it->m_pShadow;
            it->m_pShadow = TNULL;
        }
    }
    m_oTexts.FreeData();
    m_pShownText = TNULL;
}

TBOOL APictureHudElement::Show()
{
    // An enemy's ANTCharEntity part is 0x10 bytes into it; the original
    // converts without a null test.
    if (m_pCharacter->IsHostile()) {
        AEnemy *pEnemy = (AEnemy *)((TUINT8 *)m_pCharacter - 0x10);
        if (pEnemy->IsSpawned() == TTRUE)
            ShowElement(1);
    }
    const TClass *pClass = &AFriendEntity::ms_oClass;
    if (m_pCharacter->GetClass()->IsA(pClass) == TTRUE &&
        m_pCharacter->IsVisible() == 1 && m_pCharacter->IsDead() == 0)
        ShowElement(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void APictureHudElement::Hide()
{
    ShowElement(0);
    m_bCurrentlyVisible = TFALSE;
}

void APictureHudElement::ShowElement(TINT a_iUnk)
{
    m_iUnk18 = a_iUnk;
    if (a_iUnk == 1) {
        if (m_pShown && m_pShown->IsVisible() == TFALSE)
            m_pShown->Show();
        if (m_pShownText) {
            if (m_pShownText->m_pText->IsVisible() == TFALSE)
                m_pShownText->m_pText->Show();
            if (m_pShownText->m_pShadow->IsVisible() == TFALSE)
                m_pShownText->m_pShadow->Show();
        }
        if (AHudShownState::IsSingletonCreated() == TTRUE)
            AHudShownState::ms_pSingleton->m_iPictureShown = TTRUE;
    } else {
        if (m_pShown && m_pShown->IsVisible() == TTRUE)
            m_pShown->SetFlag(1, TFALSE);
        if (m_pShownText) {
            if (m_pShownText->m_pText->IsVisible() == TTRUE)
                m_pShownText->m_pText->SetFlag(1, TFALSE);
            if (m_pShownText->m_pShadow->IsVisible() == TTRUE)
                m_pShownText->m_pShadow->SetFlag(1, TFALSE);
        }
        if (AHudShownState::IsSingletonCreated() == TTRUE)
            AHudShownState::ms_pSingleton->m_iPictureShown = TFALSE;
    }
}

void APictureHudElement::Update(TFLOAT a_fDeltaTime)
{
}

void APictureHudElement::AddPicture(const TCHAR *a_szName, TINT a_iX, TINT a_iY)
{
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    AGUIFadingPicture *pPicture = new AGUIFadingPicture();
    pPicture->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                          (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    pPicture->SetPicture(pSection);
    pPicture->m_uiVisibilityMask = 1;
    pPicture->SetFlag(1, TFALSE);
    pPicture->RemoveFromParent();
    pPicture->SetAttachment(0, 0);
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pHudLayer;
    pRoot->AddChildTail(pPicture);
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    pPicture->SetTransform((TFLOAT)((TINT)fRootW - a_iX), (TFLOAT)a_iY, 0.0f);
    m_oPictures.Push(pPicture);
}

void APictureHudElement::SetPicture(TINT a_iIndex)
{
    if (a_iIndex == m_iPicture)
        return;
    if (m_pShown && m_pShown->IsVisible() == TTRUE)
        m_pShown->SetFlag(1, TFALSE);
    m_iPicture = a_iIndex;
    if (a_iIndex == -1)
        m_pShown = TNULL;
    else
        m_pShown = m_oPictures[a_iIndex];
    if (m_iUnk18 && m_pShown)
        m_pShown->Show();
}

void APictureHudElement::AddText(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TINT a_iX, TINT a_iY,
                                TINT a_iShadowX, TINT a_iShadowY)
{
    TextPair oPair;
    oPair.m_pText = new AGUIText();
    TFLOAT fWidth = a_pFont->GetTextWidth(a_wszText, 1.0f);
    oPair.m_pText->SetUpText(a_pFont, a_wszText, fWidth);
    oPair.m_pText->SetEnabled(TTRUE);
    oPair.m_pText->m_uiVisibilityMask = 1;
    oPair.m_pText->SetFlag(1, TFALSE);

    oPair.m_pShadow = new AGUIText();
    oPair.m_pShadow->SetUpText(a_pFont, a_wszText, fWidth);
    oPair.m_pShadow->m_oText.m_iColour = 0xFF;
    TFLOAT fZ = 0.0f;
    oPair.m_pShadow->SetEnabled(TTRUE);
    oPair.m_pShadow->m_uiVisibilityMask = 1;
    oPair.m_pShadow->SetFlag(1, TFALSE);

    oPair.m_pShadow->RemoveFromParent();
    T2GUIElement *pParent = AInGameHud::ms_pSingleton->m_pHudLayer;
    oPair.m_pShadow->SetAttachment(0, 0);
    pParent->AddChildTail(oPair.m_pShadow);
    oPair.m_pText->RemoveFromParent();
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pHudLayer;
    oPair.m_pText->SetAttachment(0, 0);
    pRoot->AddChildTail(oPair.m_pText);

    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iX = (TINT)fRootW - a_iX;
    oPair.m_pText->SetTransform((TFLOAT)iX - fWidth, (TFLOAT)a_iY, fZ);
    oPair.m_pShadow->SetTransform((TFLOAT)(iX + a_iShadowX) - fWidth, (TFLOAT)(a_iY + a_iShadowY), fZ);
    m_oTexts.Push(oPair);
}

void APictureHudElement::SetText(TINT a_iIndex)
{
    if (a_iIndex == m_iText)
        return;
    if (m_pShownText) {
        if (m_pShownText->m_pShadow->IsVisible() == TTRUE)
            m_pShownText->m_pShadow->SetFlag(1, TFALSE);
        if (m_pShownText->m_pText->IsVisible() == TTRUE)
            m_pShownText->m_pText->SetFlag(1, TFALSE);
    }
    m_iText = a_iIndex;
    if (a_iIndex == -1)
        m_pShownText = TNULL;
    else
        m_pShownText = &m_oTexts[a_iIndex];
    if (m_iUnk18 && m_pShownText) {
        if (m_pShownText->m_pShadow->IsVisible() == TFALSE)
            m_pShownText->m_pShadow->Show();
        if (m_pShownText->m_pText->IsVisible() == TFALSE)
            m_pShownText->m_pText->Show();
    }
}

// AHarvesterWalkBar's function at 0x7F019B70 (its class is declared in
// game/ALetterBoxHudElement.h, with the label).
TBOOL AHarvesterWalkBar::IsNotInSequence()
{
    return AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&ASSeqState::ms_oClass) == TFALSE;
}

void *APictureHudElement::IsElementShown()
{
    return (void *)(TUINT)m_iUnk18;
}

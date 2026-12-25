// Unit 0x7F017890-0x7F018898: AWalkBarHudElement, the boss walk-bar with four
// pictures (include/game/ALetterBoxHudElement.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ACamera.h"
#include "game/AEnemyBoss.h"
#include "game/ANTCharEntity.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ABossBarHudElement.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "toshi/TColor.h"
#include "game/AGUIPicture.h"
#include "game/AInGameHud.h"

// The three colour indices of the bars, set by the static initialiser.
static TColor s_oColour80196B58 = TColor(0xA305FFFF);

static TColor s_oColour80196B5C = TColor(0x28FF19FF);

static TColor s_oColour80196B60 = TColor(0x7F);

// The record block the second walk-bar reads its layout from
// (AHudData::m_pUnk04), as integers.
struct TWalkerLayout {
    TINT m_iUnk00;
    TINT m_iTop;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iLeftBarX;
    TINT m_iLeftBarY;
    TINT m_iRightBarX;
    TINT m_iRightBarY;
};

AWalkBarHudElement::AWalkBarHudElement(void *a_pTrackedCharacter)
    : APictureHudElement((TUINT32)a_pTrackedCharacter)
{
    m_pTrackedCharacter = (ANTCharEntity *)a_pTrackedCharacter;
    m_iUnk7C = 0;
    m_fUnk80 = 0.0f;
    m_iBarX = 0;
    m_iBarY = 0;
    m_pRightBar = TNULL;
    m_pLeftBar = TNULL;
    m_vBarUVSize = TVector2::VEC_ZERO;
    m_fBarWidth = 0.0f;
    m_fRightBarX = 0.0f;
    m_fRightBarY = 0.0f;
    m_fLeftBarX = 0.0f;
    m_pBackgroundTop = TNULL;
    m_fLeftBarY = 0.0f;
    m_pBackgroundBottom = TNULL;
}

AWalkBarHudElement::~AWalkBarHudElement()
{
}

TBOOL AWalkBarHudElement::OnAttach()
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pHudLayer;
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iRootW = (TINT)fRootW;
    TWalkerLayout *pLayout = (TWalkerLayout *)AHudData::ms_pSingleton->m_pWalker;

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBackground");
    m_pBackgroundTop = new AGUIPicture();
    m_pBackgroundTop->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                      (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pBackgroundTop->SetSection(pSection);
    TINT iColour = s_oColour80196B60.m_uiValue;
    m_pBackgroundTop->m_oPicture.m_iColour = iColour;
    m_pBackgroundTop->SetEnabled(TTRUE);
    m_pBackgroundTop->m_uiVisibilityMask = 1;
    m_pBackgroundTop->m_uiFlags &= ~1;

    m_pBackgroundBottom = new AGUIPicture();
    m_pBackgroundBottom->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                      (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pBackgroundBottom->SetSection(pSection);
    m_pBackgroundBottom->m_oPicture.m_iColour = iColour;
    m_pBackgroundBottom->SetEnabled(TTRUE);
    m_pBackgroundBottom->m_uiVisibilityMask = 1;
    m_pBackgroundBottom->m_uiFlags &= ~1;

    T2GUITextureSection *pBarSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pLeftBar = new AGUIPicture();
    m_pLeftBar->SetSize((TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft),
                      (TFLOAT)(pBarSection->m_iBottom - pBarSection->m_iTop));
    m_pLeftBar->SetSection(pBarSection);
    m_pLeftBar->m_oPicture.m_iColour = s_oColour80196B58.m_uiValue;
    m_pLeftBar->SetEnabled(TTRUE);
    m_pLeftBar->m_uiVisibilityMask = 1;
    m_pLeftBar->m_uiFlags &= ~1;

    pBarSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pRightBar = new AGUIPicture();
    m_pRightBar->SetSize((TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft),
                      (TFLOAT)(pBarSection->m_iBottom - pBarSection->m_iTop));
    m_pRightBar->SetSection(pBarSection);
    m_pRightBar->m_oPicture.m_iColour = s_oColour80196B5C.m_uiValue;
    m_pRightBar->m_uiVisibilityMask = 1;
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pRightBar->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    m_vBarUVSize = vUV1 - vUV0;
    m_fBarWidth = (TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft);
    m_pRightBar->SetEnabled(TTRUE);
    m_pRightBar->m_uiFlags &= ~1;

    m_pBackgroundTop->RemoveFromParent();
    m_pBackgroundTop->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pBackgroundTop);
    iRootW -= m_iBarX;
    TINT iTop = pLayout->m_iTop;
    TFLOAT fLeft = (TFLOAT)iRootW;
    m_pBackgroundTop->SetTransform(fLeft, (TFLOAT)iTop, 0.0f);
    TFLOAT fW, fH;
    m_pBackgroundTop->GetDimensions(fW, fH);

    m_pBackgroundBottom->RemoveFromParent();
    m_pBackgroundBottom->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pBackgroundBottom);
    m_pBackgroundBottom->SetTransform(fLeft, (TFLOAT)(iTop + (TINT)fH), 0.0f);
    TVector2 vFlip0, vFlip1, vFlip2, vFlip3;
    m_pBackgroundBottom->GetPicture()->GetUV(&vFlip0, &vFlip1, &vFlip2, &vFlip3);
    m_pBackgroundBottom->GetPicture()->SetUV(&vFlip3, &vFlip2, &vFlip1, &vFlip0);

    m_pLeftBar->RemoveFromParent();
    m_pLeftBar->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pLeftBar);
    TFLOAT fX = (TFLOAT)(iRootW + pLayout->m_iLeftBarX);
    TFLOAT fY = (TFLOAT)(iTop + pLayout->m_iLeftBarY);
    m_fLeftBarX = fX;
    m_fLeftBarY = fY;
    m_pLeftBar->SetTransform(fX, fY, 0.0f);

    m_pRightBar->RemoveFromParent();
    m_pRightBar->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pRightBar);
    TFLOAT fX2 = (TFLOAT)(iRootW + pLayout->m_iRightBarX);
    TFLOAT fY2 = (TFLOAT)(iTop + pLayout->m_iRightBarY);
    m_fRightBarX = fX2;
    m_fRightBarY = fY2;
    m_pRightBar->SetTransform(fX2, fY2, 0.0f);
    m_pRightBar->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    m_pRightBar->GetPicture()->SetUV(&vUV3, &vUV2, &vUV1, &vUV0);
    return APictureHudElement::OnAttach();
}

void AWalkBarHudElement::OnDetach()
{
    if (m_pLeftBar != TNULL) {
        m_pLeftBar->RemoveFromParent();
        if (m_pLeftBar != TNULL)
            delete m_pLeftBar;
        m_pLeftBar = TNULL;
    }
    if (m_pRightBar != TNULL) {
        m_pRightBar->RemoveFromParent();
        if (m_pRightBar != TNULL)
            delete m_pRightBar;
        m_pRightBar = TNULL;
    }
    if (m_pBackgroundTop != TNULL) {
        m_pBackgroundTop->RemoveFromParent();
        if (m_pBackgroundTop != TNULL)
            delete m_pBackgroundTop;
        m_pBackgroundTop = TNULL;
    }
    if (m_pBackgroundBottom != TNULL) {
        m_pBackgroundBottom->RemoveFromParent();
        if (m_pBackgroundBottom != TNULL)
            delete m_pBackgroundBottom;
        m_pBackgroundBottom = TNULL;
    }
    APictureHudElement::OnDetach();
}

TBOOL AWalkBarHudElement::Show()
{
    return APictureHudElement::Show();
}

void AWalkBarHudElement::Hide()
{
    APictureHudElement::Hide();
}

void AWalkBarHudElement::ShowElement(TINT a_iShow)
{
    if (m_pRightBar != TNULL && m_pLeftBar != TNULL && m_pBackgroundTop != TNULL && m_pBackgroundBottom != TNULL) {
        if (a_iShow == 1) {
            if (m_pRightBar->IsVisible() == TFALSE)
                m_pRightBar->SetFlag(1, TTRUE);
            if (m_pLeftBar->IsVisible() == TFALSE)
                m_pLeftBar->SetFlag(1, TTRUE);
            if (m_pBackgroundTop->IsVisible() == TFALSE)
                m_pBackgroundTop->SetFlag(1, TTRUE);
            if (m_pBackgroundBottom->IsVisible() == TFALSE)
                m_pBackgroundBottom->SetFlag(1, TTRUE);
        } else {
            if (m_pRightBar->IsVisible() == TTRUE)
                m_pRightBar->SetFlag(1, TFALSE);
            if (m_pLeftBar->IsVisible() == TTRUE)
                m_pLeftBar->SetFlag(1, TFALSE);
            if (m_pBackgroundTop->IsVisible() == TTRUE)
                m_pBackgroundTop->SetFlag(1, TFALSE);
            if (m_pBackgroundBottom->IsVisible() == TTRUE)
                m_pBackgroundBottom->SetFlag(1, TFALSE);
        }
        APictureHudElement::ShowElement(a_iShow);
    }
}

void AWalkBarHudElement::Update(TFLOAT a_fDeltaTime)
{
    if (IsElementShown() == 1 && m_pTrackedCharacter != TNULL && m_pLeftBar != TNULL && m_pRightBar != TNULL) {
        SetBackgroundFraction((TFLOAT)m_pTrackedCharacter->m_iHealth / (TFLOAT)m_pTrackedCharacter->m_iMaxHealth);
        AEnemyBoss *pBoss = (AEnemyBoss *)((TUINT8 *)m_pTrackedCharacter - 0x10);
        SetBarFraction(pBoss->GetBossHealthFraction());
    }
    APictureHudElement::Update(a_fDeltaTime);
}

void AWalkBarHudElement::SetBackgroundFraction(TFLOAT a_fFraction)
{
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pRightBar->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vBarUVSize.x * a_fFraction, m_vBarUVSize.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pRightBar->GetPicture()->SetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fBarWidth * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pRightBar->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pRightBar->m_oTransform;
    TFLOAT fY = m_fRightBarY;
    pTransform->m_aVectors[2].x = m_fRightBarX + m_fBarWidth - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pRightBar->GetPicture()->SetDimensions(fWidth, fPictureH);
}

void AWalkBarHudElement::SetBarFraction(TFLOAT a_fFraction)
{
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pLeftBar->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vBarUVSize.x * a_fFraction, m_vBarUVSize.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pLeftBar->GetPicture()->SetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fBarWidth * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pLeftBar->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pLeftBar->m_oTransform;
    TFLOAT fY = m_fLeftBarY;
    pTransform->m_aVectors[2].x = m_fLeftBarX + m_fBarWidth - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pLeftBar->GetPicture()->SetDimensions(fWidth, fPictureH);
}

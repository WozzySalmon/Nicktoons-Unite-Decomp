// Unit 0x7F016E88-0x7F017890: ABossBarHudElement, the boss walk-bar with two
// pictures ("WalkerBackground", "WalkerBar"; its colour set by its owner),
// scaled by the owner's health (include/game/ABossBarHudElement.h).

#include <new>
// This header's "[ERROR] %s is to long..." is in this unit's .rodata after
// "bad_alloc".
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

ABossBarHudElement::ABossBarHudElement(void *a_pTrackedCharacter)
    : APictureHudElement((TUINT32)a_pTrackedCharacter)
{
    m_pTrackedCharacter = (ANTCharEntity *)a_pTrackedCharacter;
    m_uiBarColour = 0x28FF19FF;
    m_iBackgroundColour = 0x7F;
    m_pBar = TNULL;
    m_vBarUVSize = TVector2::VEC_ZERO;
    m_fBarWidth = 0.0f;
    m_fBarX = 0.0f;
    m_fBarY = 0.0f;
    m_oMargins.Set(0, 0, 0, 0);
    m_pBackground = TNULL;
}

ABossBarHudElement::~ABossBarHudElement()
{
}

void ABossBarHudElement::SetBarColour(TINT a_iColour)
{
    if (m_pBar != TNULL)
        m_pBar->m_oPicture.m_iColour = a_iColour;
}

void ABossBarHudElement::SetBackgroundColour(TINT a_iColour)
{
    if (m_pBackground != TNULL)
        m_pBackground->m_oPicture.m_iColour = a_iColour;
}

TBOOL ABossBarHudElement::OnAttach()
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pHudLayer;
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iRootW = (TINT)fRootW;

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBackground");
    m_pBackground = new AGUIPicture();
    m_pBackground->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                      (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pBackground->SetSection(pSection);
    m_pBackground->m_oPicture.m_iColour = m_iBackgroundColour;
    m_pBackground->SetEnabled(TTRUE);
    m_pBackground->m_uiVisibilityMask = 1;
    m_pBackground->m_uiFlags &= ~1;

    T2GUITextureSection *pBarSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pBar = new AGUIPicture();
    m_pBar->SetSize((TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft),
                      (TFLOAT)(pBarSection->m_iBottom - pBarSection->m_iTop));
    m_pBar->SetSection(pBarSection);
    m_pBar->m_oPicture.m_iColour = m_uiBarColour;
    m_pBar->m_uiVisibilityMask = 1;
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pBar->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vSpan(vUV1.x - vUV0.x, vUV1.y - vUV0.y);
    m_vBarUVSize = vSpan;
    m_fBarWidth = (TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft);
    m_pBar->SetEnabled(TTRUE);
    m_pBar->m_uiFlags &= ~1;

    m_pBackground->RemoveFromParent();
    m_pBackground->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pBackground);
    TINT iX = m_oMargins.m_iX;
    TINT iY = m_oMargins.m_iY;
    iRootW -= iX;
    m_pBackground->SetTransform((TFLOAT)iRootW, (TFLOAT)iY, 0.0f);
    TFLOAT fW, fH;
    m_pBackground->GetDimensions(fW, fH);

    m_pBar->RemoveFromParent();
    m_pBar->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pBar);
    iRootW += m_oMargins.m_iWidth;
    iY += m_oMargins.m_iHeight;
    m_fBarX = (TFLOAT)iRootW;
    m_fBarY = (TFLOAT)iY;
    m_pBar->SetTransform(m_fBarX, m_fBarY, 0.0f);
    return APictureHudElement::OnAttach();
}

void ABossBarHudElement::OnDetach()
{
    if (m_pBar != TNULL) {
        m_pBar->RemoveFromParent();
        if (m_pBar != TNULL)
            delete m_pBar;
        m_pBar = TNULL;
    }
    if (m_pBackground != TNULL) {
        m_pBackground->RemoveFromParent();
        if (m_pBackground != TNULL)
            delete m_pBackground;
        m_pBackground = TNULL;
    }
    APictureHudElement::OnDetach();
}

TBOOL ABossBarHudElement::Show()
{
    return APictureHudElement::Show();
}

void ABossBarHudElement::Hide()
{
    APictureHudElement::Hide();
}

void ABossBarHudElement::ShowElement(TINT a_iShow)
{
    if (m_pBar != TNULL && m_pBackground != TNULL) {
        if (a_iShow == 1) {
            if (m_pBar->IsVisible() == TFALSE)
                m_pBar->SetFlag(1, TTRUE);
            if (m_pBackground->IsVisible() == TFALSE)
                m_pBackground->SetFlag(1, TTRUE);
        } else {
            if (m_pBar->IsVisible() == TTRUE)
                m_pBar->SetFlag(1, TFALSE);
            if (m_pBackground->IsVisible() == TTRUE)
                m_pBackground->SetFlag(1, TFALSE);
        }
        APictureHudElement::ShowElement(a_iShow);
    }
}

void ABossBarHudElement::Update(TFLOAT a_fDeltaTime)
{
    if (IsElementShown() == 1 && m_pTrackedCharacter != TNULL && m_pBar != TNULL)
        SetBarFraction((TFLOAT)m_pTrackedCharacter->m_iHealth / (TFLOAT)m_pTrackedCharacter->m_iMaxHealth);
    APictureHudElement::Update(a_fDeltaTime);
}

void ABossBarHudElement::SetBarFraction(TFLOAT a_fFraction)
{
    T2GUIRectangle *pPicture = m_pBar->GetPicture();
    TVector2 vUV0, vUV1, vUV2, vUV3;
    pPicture->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vBarUVSize.x * a_fFraction, m_vBarUVSize.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pBar->GetPicture()->SetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fBarWidth * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pBar->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pBar->m_oTransform;
    TFLOAT fY = m_fBarY;
    pTransform->m_aVectors[2].x = m_fBarX + m_fBarWidth - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pBar->GetPicture()->SetDimensions(fWidth, fPictureH);
}

void ABossBarHudElement::SetRecord(AHudRecord a_oRecord)
{
    SetHudRecord(a_oRecord);
}

void ABossBarHudElement::SetBarRect(const ABossBarRect &a_rRect)
{
    m_oMargins = a_rRect;
}

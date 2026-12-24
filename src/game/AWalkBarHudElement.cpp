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

// The three colour indices of the bars, set by the static initialiser.
static TColor s_oColour80196B58 __asm__("lbl_80196B58") = TColor(0xA305FFFF);

static TColor s_oColour80196B5C __asm__("lbl_80196B5C") = TColor(0x28FF19FF);

static TColor s_oColour80196B60 __asm__("lbl_80196B60") = TColor(0x7F);

// The record block the second walk-bar reads its layout from
// (AHudData::m_pUnk04), as integers.
struct TWalkerLayout {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
    TINT m_iUnk24;
};

AWalkBarHudElement::AWalkBarHudElement(void *a_pUnk)
    : APictureHudElement((TUINT32)a_pUnk)
{
    m_pUnk88 = (ANTCharEntity *)a_pUnk;
    m_iUnk7C = 0;
    m_fUnk80 = 0.0f;
    m_p8C = TNULL;
    m_p90 = TNULL;
    m_pUnkA0 = TNULL;
    m_pUnkA4 = TNULL;
    m_vUnkA8 = TVector2::VEC_ZERO;
    m_fBarWidth = 0.0f;
    m_fUnkB4 = 0.0f;
    m_fUnkB8 = 0.0f;
    m_fUnkBC = 0.0f;
    m_pUnk94 = TNULL;
    m_fUnkC0 = 0.0f;
    m_pUnk98 = TNULL;
}

AWalkBarHudElement::~AWalkBarHudElement()
{
}

TBOOL AWalkBarHudElement::OnAttach()
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pUnk28;
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iRootW = (TINT)fRootW;
    TWalkerLayout *pLayout = (TWalkerLayout *)AHudData::ms_pSingleton->m_pUnk04;

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBackground");
    m_pUnk94 = new AGUIPicture();
    m_pUnk94->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                      (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pUnk94->SetSection(pSection);
    TINT iColour = s_oColour80196B60.m_uiValue;
    m_pUnk94->m_iUnk94 = iColour;
    m_pUnk94->SetEnabled(TTRUE);
    m_pUnk94->m_uiVisibilityMask = 1;
    m_pUnk94->m_uiFlags &= ~1;

    m_pUnk98 = new AGUIPicture();
    m_pUnk98->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                      (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pUnk98->SetSection(pSection);
    m_pUnk98->m_iUnk94 = iColour;
    m_pUnk98->SetEnabled(TTRUE);
    m_pUnk98->m_uiVisibilityMask = 1;
    m_pUnk98->m_uiFlags &= ~1;

    T2GUITextureSection *pBarSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pUnkA4 = new AGUIPicture();
    m_pUnkA4->SetSize((TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft),
                      (TFLOAT)(pBarSection->m_iBottom - pBarSection->m_iTop));
    m_pUnkA4->SetSection(pBarSection);
    m_pUnkA4->m_iUnk94 = s_oColour80196B58.m_uiValue;
    m_pUnkA4->SetEnabled(TTRUE);
    m_pUnkA4->m_uiVisibilityMask = 1;
    m_pUnkA4->m_uiFlags &= ~1;

    pBarSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pUnkA0 = new AGUIPicture();
    m_pUnkA0->SetSize((TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft),
                      (TFLOAT)(pBarSection->m_iBottom - pBarSection->m_iTop));
    m_pUnkA0->SetSection(pBarSection);
    m_pUnkA0->m_iUnk94 = s_oColour80196B5C.m_uiValue;
    m_pUnkA0->m_uiVisibilityMask = 1;
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnkA0->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    m_vUnkA8 = vUV1 - vUV0;
    m_fBarWidth = (TFLOAT)(pBarSection->m_iRight - pBarSection->m_iLeft);
    m_pUnkA0->SetEnabled(TTRUE);
    m_pUnkA0->m_uiFlags &= ~1;

    m_pUnk94->RemoveFromParent();
    m_pUnk94->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pUnk94);
    iRootW -= (TINT)m_p8C;
    TINT iTop = pLayout->m_iUnk04;
    TFLOAT fLeft = (TFLOAT)iRootW;
    m_pUnk94->SetTransform(fLeft, (TFLOAT)iTop, 0.0f);
    TFLOAT fW, fH;
    m_pUnk94->GetDimensions(fW, fH);

    m_pUnk98->RemoveFromParent();
    m_pUnk98->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pUnk98);
    m_pUnk98->SetTransform(fLeft, (TFLOAT)(iTop + (TINT)fH), 0.0f);
    TVector2 vFlip0, vFlip1, vFlip2, vFlip3;
    m_pUnk98->GetPicture()->GetUV(&vFlip0, &vFlip1, &vFlip2, &vFlip3);
    m_pUnk98->GetPicture()->SetUV(&vFlip3, &vFlip2, &vFlip1, &vFlip0);

    m_pUnkA4->RemoveFromParent();
    m_pUnkA4->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pUnkA4);
    TFLOAT fX = (TFLOAT)(iRootW + pLayout->m_iUnk18);
    TFLOAT fY = (TFLOAT)(iTop + pLayout->m_iUnk1C);
    m_fUnkBC = fX;
    m_fUnkC0 = fY;
    m_pUnkA4->SetTransform(fX, fY, 0.0f);

    m_pUnkA0->RemoveFromParent();
    m_pUnkA0->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pUnkA0);
    TFLOAT fX2 = (TFLOAT)(iRootW + pLayout->m_iUnk20);
    TFLOAT fY2 = (TFLOAT)(iTop + pLayout->m_iUnk24);
    m_fUnkB4 = fX2;
    m_fUnkB8 = fY2;
    m_pUnkA0->SetTransform(fX2, fY2, 0.0f);
    m_pUnkA0->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    m_pUnkA0->GetPicture()->SetUV(&vUV3, &vUV2, &vUV1, &vUV0);
    return APictureHudElement::OnAttach();
}

void AWalkBarHudElement::OnDetach()
{
    if (m_pUnkA4 != TNULL) {
        m_pUnkA4->RemoveFromParent();
        if (m_pUnkA4 != TNULL)
            delete m_pUnkA4;
        m_pUnkA4 = TNULL;
    }
    if (m_pUnkA0 != TNULL) {
        m_pUnkA0->RemoveFromParent();
        if (m_pUnkA0 != TNULL)
            delete m_pUnkA0;
        m_pUnkA0 = TNULL;
    }
    if (m_pUnk94 != TNULL) {
        m_pUnk94->RemoveFromParent();
        if (m_pUnk94 != TNULL)
            delete m_pUnk94;
        m_pUnk94 = TNULL;
    }
    if (m_pUnk98 != TNULL) {
        m_pUnk98->RemoveFromParent();
        if (m_pUnk98 != TNULL)
            delete m_pUnk98;
        m_pUnk98 = TNULL;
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

void AWalkBarHudElement::ShowElement(TINT a_iUnk)
{
    if (m_pUnkA0 != TNULL && m_pUnkA4 != TNULL && m_pUnk94 != TNULL && m_pUnk98 != TNULL) {
        if (a_iUnk == 1) {
            if (m_pUnkA0->IsVisible() == TFALSE)
                m_pUnkA0->SetFlag(1, TTRUE);
            if (m_pUnkA4->IsVisible() == TFALSE)
                m_pUnkA4->SetFlag(1, TTRUE);
            if (m_pUnk94->IsVisible() == TFALSE)
                m_pUnk94->SetFlag(1, TTRUE);
            if (m_pUnk98->IsVisible() == TFALSE)
                m_pUnk98->SetFlag(1, TTRUE);
        } else {
            if (m_pUnkA0->IsVisible() == TTRUE)
                m_pUnkA0->SetFlag(1, TFALSE);
            if (m_pUnkA4->IsVisible() == TTRUE)
                m_pUnkA4->SetFlag(1, TFALSE);
            if (m_pUnk94->IsVisible() == TTRUE)
                m_pUnk94->SetFlag(1, TFALSE);
            if (m_pUnk98->IsVisible() == TTRUE)
                m_pUnk98->SetFlag(1, TFALSE);
        }
        APictureHudElement::ShowElement(a_iUnk);
    }
}

void AWalkBarHudElement::Update(TFLOAT a_fDeltaTime)
{
    if (IsElementShown() == (void *)1 && m_pUnk88 != TNULL && m_pUnkA4 != TNULL && m_pUnkA0 != TNULL) {
        SetBackgroundFraction((TFLOAT)m_pUnk88->m_iHealth / (TFLOAT)m_pUnk88->m_iMaxHealth);
        AEnemyBoss *pBoss = (AEnemyBoss *)((TUINT8 *)m_pUnk88 - 0x10);
        SetBarFraction(pBoss->GetBossHealthFraction());
    }
    APictureHudElement::Update(a_fDeltaTime);
}

void AWalkBarHudElement::SetBackgroundFraction(TFLOAT a_fFraction)
{
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnkA0->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vUnkA8.x * a_fFraction, m_vUnkA8.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pUnkA0->GetPicture()->SetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fBarWidth * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pUnkA0->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pUnkA0->m_oTransform;
    TFLOAT fY = m_fUnkB8;
    pTransform->m_aVectors[2].x = m_fUnkB4 + m_fBarWidth - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pUnkA0->GetPicture()->SetDimensions(fWidth, fPictureH);
}

void AWalkBarHudElement::SetBarFraction(TFLOAT a_fFraction)
{
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnkA4->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vUnkA8.x * a_fFraction, m_vUnkA8.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pUnkA4->GetPicture()->SetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fBarWidth * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pUnkA4->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pUnkA4->m_oTransform;
    TFLOAT fY = m_fUnkC0;
    pTransform->m_aVectors[2].x = m_fUnkBC + m_fBarWidth - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pUnkA4->GetPicture()->SetDimensions(fWidth, fPictureH);
}

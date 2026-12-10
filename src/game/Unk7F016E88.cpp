// Unit 0x7F016E88-0x7F018898: the boss walk-bars. TUnk7F016E88 (two
// pictures, the bar's colour set by its owner) and TUnk7F017890 (four
// pictures) both derive from TUnk7F018898 and show "WalkerBackground" and
// "WalkerBar" scaled by the owner's health. The classes are in
// include/game/TUnk7F016E88.h and include/game/ALetterBoxHudElement.h.

#include <new>
// This header's "[ERROR] %s is to long..." is in this unit's .rodata after
// "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ACamera.h"
#include "game/AEnemyBoss.h"
#include "game/ANTCharEntity.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F016E88.h"
#include "game/TUnk7F2AE5C0.h"
#include "game/TUnk7F2AECAC.h"
#include "toshi/TColor.h"

// The three colour indices of the bars, set by the static initialiser.
static TColor s_oColour80196B58 __asm__("lbl_80196B58") = TColor(0xA305FFFF);
static TColor s_oColour80196B5C __asm__("lbl_80196B5C") = TColor(0x28FF19FF);
static TColor s_oColour80196B60 __asm__("lbl_80196B60") = TColor(0x7F);

// The record block the second walk-bar reads its layout from
// (TUnk8019565C::m_pUnk04), as integers.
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

TUnk7F016E88::TUnk7F016E88(void *a_pUnk)
    : TUnk7F018898((TUINT32)a_pUnk)
{
    m_pUnk7C = (ANTCharEntity *)a_pUnk;
    m_uiUnk88 = 0x28FF19FF;
    m_iUnk8C = 0x7F;
    m_pUnk80 = TNULL;
    m_vUnk90 = TVector2::VEC_ZERO;
    m_fUnk98 = 0.0f;
    m_fUnk9C = 0.0f;
    m_fUnkA0 = 0.0f;
    m_oRectA8.Set(0, 0, 0, 0);
    m_pUnk84 = TNULL;
}

TUnk7F016E88::~TUnk7F016E88()
{
}

void TUnk7F016E88::Unk15(TINT a_iColour)
{
    if (m_pUnk80 != TNULL)
        m_pUnk80->m_iUnk94 = a_iColour;
}

void TUnk7F016E88::Unk16(TINT a_iColour)
{
    if (m_pUnk84 != TNULL)
        m_pUnk84->m_iUnk94 = a_iColour;
}

TBOOL TUnk7F016E88::OnAttach()
{
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk28;
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iRootW = (TINT)fRootW;

    TUnk7F2AECAC *pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBackground");
    m_pUnk84 = new TUnk7F038C88();
    m_pUnk84->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                      (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnk84->SetSection(pSection);
    m_pUnk84->m_iUnk94 = m_iUnk8C;
    m_pUnk84->SetEnabled(TTRUE);
    m_pUnk84->m_uiUnk44 = 1;
    m_pUnk84->m_uiFlags &= ~1;

    pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pUnk80 = new TUnk7F038C88();
    m_pUnk80->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                      (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnk80->SetSection(pSection);
    m_pUnk80->m_iUnk94 = m_uiUnk88;
    m_pUnk80->m_uiUnk44 = 1;
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnk80->GetPicture()->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vSpan(vUV1.x - vUV0.x, vUV1.y - vUV0.y);
    m_vUnk90 = vSpan;
    m_fUnk98 = (TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08);
    m_pUnk80->SetEnabled(TTRUE);
    m_pUnk80->m_uiFlags &= ~1;

    TUnkGUIElement *pElement = m_pUnk84;
    pElement->Unk7F2AC218();
    pElement->m_pParent = TNULL;
    m_pUnk84->m_iUnk30 = 0;
    m_pUnk84->m_iUnk2C = 0;
    pRoot->AddChildTail(m_pUnk84);
    TINT iX = m_oRectA8.m_iX;
    TINT iY = m_oRectA8.m_iY;
    iRootW -= iX;
    m_pUnk84->Unk7F2AC944((TFLOAT)iRootW, (TFLOAT)iY, 0.0f);
    TFLOAT fW, fH;
    m_pUnk84->GetDimensions(fW, fH);

    pElement = m_pUnk80;
    pElement->Unk7F2AC218();
    pElement->m_pParent = TNULL;
    m_pUnk80->m_iUnk30 = 0;
    m_pUnk80->m_iUnk2C = 0;
    pRoot->AddChildTail(m_pUnk80);
    iRootW += m_oRectA8.m_iWidth;
    iY += m_oRectA8.m_iHeight;
    m_fUnk9C = (TFLOAT)iRootW;
    m_fUnkA0 = (TFLOAT)iY;
    m_pUnk80->Unk7F2AC944(m_fUnk9C, m_fUnkA0, 0.0f);
    return TUnk7F018898::OnAttach();
}

void TUnk7F016E88::OnDetach()
{
    if (m_pUnk80 != TNULL) {
        m_pUnk80->RemoveFromParent();
        if (m_pUnk80 != TNULL)
            delete m_pUnk80;
        m_pUnk80 = TNULL;
    }
    if (m_pUnk84 != TNULL) {
        m_pUnk84->RemoveFromParent();
        if (m_pUnk84 != TNULL)
            delete m_pUnk84;
        m_pUnk84 = TNULL;
    }
    TUnk7F018898::OnDetach();
}

TBOOL TUnk7F016E88::Show()
{
    return TUnk7F018898::Show();
}

void TUnk7F016E88::Hide()
{
    TUnk7F018898::Hide();
}

void TUnk7F016E88::Unk7F0181B0(TINT a_iUnk)
{
    if (m_pUnk80 != TNULL && m_pUnk84 != TNULL) {
        if (a_iUnk == 1) {
            if (m_pUnk80->IsVisible() == TFALSE)
                m_pUnk80->SetFlag(1, TTRUE);
            if (m_pUnk84->IsVisible() == TFALSE)
                m_pUnk84->SetFlag(1, TTRUE);
        } else {
            if (m_pUnk80->IsVisible() == TTRUE)
                m_pUnk80->SetFlag(1, TFALSE);
            if (m_pUnk84->IsVisible() == TTRUE)
                m_pUnk84->SetFlag(1, TFALSE);
        }
        TUnk7F018898::Unk7F0181B0(a_iUnk);
    }
}

void TUnk7F016E88::Update(TFLOAT a_fDeltaTime)
{
    if (Unk7F019BCC() == (void *)1 && m_pUnk7C != TNULL && m_pUnk80 != TNULL)
        Unk7F017674((TFLOAT)m_pUnk7C->m_iUnk180 / (TFLOAT)m_pUnk7C->m_iUnk17C);
    TUnk7F018898::Update(a_fDeltaTime);
}

void TUnk7F016E88::Unk7F017674(TFLOAT a_fFraction)
{
    TUnk7F2AE5C0 *pPicture = m_pUnk80->GetPicture();
    TVector2 vUV0, vUV1, vUV2, vUV3;
    pPicture->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vUnk90.x * a_fFraction, m_vUnk90.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pUnk80->GetPicture()->Unk7F2AE6CC(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fUnk98 * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pUnk80->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pUnk80->m_oTransform;
    TFLOAT fY = m_fUnkA0;
    pTransform->m_aVectors[2].x = m_fUnk9C + m_fUnk98 - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pUnk80->GetPicture()->SetDimensions(fWidth, fPictureH);
}

void TUnk7F016E88::Unk14(TUnk24 a_oRecord)
{
    Unk7F018998(a_oRecord);
}

void TUnk7F016E88::Unk17(const TUnk7F016E88Rect &a_rRect)
{
    m_oRectA8 = a_rRect;
}

// ---- TUnk7F017890 --------------------------------------------------------

TUnk7F017890::TUnk7F017890(void *a_pUnk)
    : TUnk7F018898((TUINT32)a_pUnk)
{
    m_pUnk88 = (ANTCharEntity *)a_pUnk;
    m_iUnk7C = 0;
    m_fUnk80 = 0.0f;
    m_p8C = TNULL;
    m_p90 = TNULL;
    m_pUnkA0 = TNULL;
    m_pUnkA4 = TNULL;
    m_vUnkA8 = TVector2::VEC_ZERO;
    m_fUnkB0 = 0.0f;
    m_fUnkB4 = 0.0f;
    m_fUnkB8 = 0.0f;
    m_fUnkBC = 0.0f;
    m_pUnk94 = TNULL;
    m_fUnkC0 = 0.0f;
    m_pUnk98 = TNULL;
}

TUnk7F017890::~TUnk7F017890()
{
}

TBOOL TUnk7F017890::OnAttach()
{
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk28;
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iRootW = (TINT)fRootW;
    TWalkerLayout *pLayout = (TWalkerLayout *)TUnk8019565C::ms_pSingleton->m_pUnk04;

    TUnk7F2AECAC *pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBackground");
    m_pUnk94 = new TUnk7F038C88();
    m_pUnk94->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                      (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnk94->SetSection(pSection);
    TINT iColour = s_oColour80196B60.m_uiValue;
    m_pUnk94->m_iUnk94 = iColour;
    m_pUnk94->Unk16(1);
    m_pUnk94->m_uiUnk44 = 1;
    m_pUnk94->m_uiFlags &= ~1;

    m_pUnk98 = new TUnk7F038C88();
    m_pUnk98->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                      (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnk98->SetSection(pSection);
    m_pUnk98->m_iUnk94 = iColour;
    m_pUnk98->Unk16(1);
    m_pUnk98->m_uiUnk44 = 1;
    m_pUnk98->m_uiFlags &= ~1;

    pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pUnkA4 = new TUnk7F038C88();
    m_pUnkA4->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                      (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkA4->SetSection(pSection);
    m_pUnkA4->m_iUnk94 = s_oColour80196B58.m_uiValue;
    m_pUnkA4->Unk16(1);
    m_pUnkA4->m_uiUnk44 = 1;
    m_pUnkA4->m_uiFlags &= ~1;

    pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pUnkA0 = new TUnk7F038C88();
    m_pUnkA0->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                      (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnkA0->SetSection(pSection);
    m_pUnkA0->m_iUnk94 = s_oColour80196B5C.m_uiValue;
    m_pUnkA0->m_uiUnk44 = 1;
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnkA0->GetPicture()->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vSpan(vUV1.x - vUV0.x, vUV1.y - vUV0.y);
    m_vUnkA8 = vSpan;
    m_fUnkB0 = (TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08);
    m_pUnkA0->Unk16(1);
    m_pUnkA0->m_uiFlags &= ~1;

    TUnkGUIElement *pElement = m_pUnk94;
    pElement->Unk7F2AC218();
    pElement->m_pParent = TNULL;
    m_pUnk94->m_iUnk30 = 0;
    m_pUnk94->m_iUnk2C = 0;
    pRoot->AddChildTail(m_pUnk94);
    iRootW -= (TINT)m_p8C;
    TINT iTop = pLayout->m_iUnk04;
    TFLOAT fLeft = (TFLOAT)iRootW;
    m_pUnk94->Unk7F2AC944(fLeft, (TFLOAT)iTop, 0.0f);
    TFLOAT fW, fH;
    m_pUnk94->GetDimensions(fW, fH);

    pElement = m_pUnk98;
    pElement->Unk7F2AC218();
    pElement->m_pParent = TNULL;
    m_pUnk98->m_iUnk30 = 0;
    m_pUnk98->m_iUnk2C = 0;
    pRoot->AddChildTail(m_pUnk98);
    m_pUnk98->Unk7F2AC944(fLeft, (TFLOAT)(iTop + (TINT)fH), 0.0f);
    TVector2 vFlip0, vFlip1, vFlip2, vFlip3;
    m_pUnk98->GetPicture()->Unk7F2AE748(&vFlip0, &vFlip1, &vFlip2, &vFlip3);
    m_pUnk98->GetPicture()->Unk7F2AE6CC(&vFlip3, &vFlip2, &vFlip1, &vFlip0);

    pElement = m_pUnkA4;
    pElement->Unk7F2AC218();
    pElement->m_pParent = TNULL;
    m_pUnkA4->m_iUnk30 = 0;
    m_pUnkA4->m_iUnk2C = 0;
    pRoot->AddChildTail(m_pUnkA4);
    m_fUnkBC = (TFLOAT)(iRootW + pLayout->m_iUnk18);
    m_fUnkC0 = (TFLOAT)(iTop + pLayout->m_iUnk1C);
    m_pUnkA4->Unk7F2AC944(m_fUnkBC, m_fUnkC0, 0.0f);

    pElement = m_pUnkA0;
    pElement->Unk7F2AC218();
    pElement->m_pParent = TNULL;
    m_pUnkA0->m_iUnk30 = 0;
    m_pUnkA0->m_iUnk2C = 0;
    pRoot->AddChildTail(m_pUnkA0);
    m_fUnkB4 = (TFLOAT)(iRootW + pLayout->m_iUnk20);
    m_fUnkB8 = (TFLOAT)(iTop + pLayout->m_iUnk24);
    m_pUnkA0->Unk7F2AC944(m_fUnkB4, m_fUnkB8, 0.0f);
    m_pUnkA0->GetPicture()->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    m_pUnkA0->GetPicture()->Unk7F2AE6CC(&vUV3, &vUV2, &vUV1, &vUV0);
    return TUnk7F018898::OnAttach();
}

void TUnk7F017890::OnDetach()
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
    TUnk7F018898::OnDetach();
}

TBOOL TUnk7F017890::Show()
{
    return TUnk7F018898::Show();
}

void TUnk7F017890::Hide()
{
    TUnk7F018898::Hide();
}

void TUnk7F017890::Unk7F0181B0(TINT a_iUnk)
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
        TUnk7F018898::Unk7F0181B0(a_iUnk);
    }
}

void TUnk7F017890::Update(TFLOAT a_fDeltaTime)
{
    if (Unk7F019BCC() == (void *)1 && m_pUnk88 != TNULL && m_pUnkA4 != TNULL && m_pUnkA0 != TNULL) {
        Unk7F018558((TFLOAT)m_pUnk88->m_iUnk180 / (TFLOAT)m_pUnk88->m_iUnk17C);
        AEnemyBoss *pBoss = (AEnemyBoss *)((TUINT8 *)m_pUnk88 - 0x10);
        Unk7F0186C4(pBoss->Unk7F0C3D00());
    }
    TUnk7F018898::Update(a_fDeltaTime);
}

void TUnk7F017890::Unk7F018558(TFLOAT a_fFraction)
{
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnkA0->GetPicture()->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vUnkA8.x * a_fFraction, m_vUnkA8.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pUnkA0->GetPicture()->Unk7F2AE6CC(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fUnkB0 * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pUnkA0->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pUnkA0->m_oTransform;
    TFLOAT fY = m_fUnkB8;
    pTransform->m_aVectors[2].x = m_fUnkB4 + m_fUnkB0 - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pUnkA0->GetPicture()->SetDimensions(fWidth, fPictureH);
}

void TUnk7F017890::Unk7F0186C4(TFLOAT a_fFraction)
{
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnkA4->GetPicture()->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vUnkA8.x * a_fFraction, m_vUnkA8.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pUnkA4->GetPicture()->Unk7F2AE6CC(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fUnkB0 * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pUnkA4->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pUnkA4->m_oTransform;
    TFLOAT fY = m_fUnkC0;
    pTransform->m_aVectors[2].x = m_fUnkBC + m_fUnkB0 - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pUnkA4->GetPicture()->SetDimensions(fWidth, fPictureH);
}

// Unit 0x7F016E88-0x7F017890: TUnk7F016E88, the boss walk-bar with two
// pictures ("WalkerBackground", "WalkerBar"; its colour set by its owner),
// scaled by the owner's health (include/game/TUnk7F016E88.h).

#include <new>
// This header's "[ERROR] %s is to long..." is in this unit's .rodata after
// "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ACamera.h"
#include "game/AEnemyBoss.h"
#include "game/ANTCharEntity.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F016E88.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "toshi/TColor.h"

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

void TUnk7F016E88::SetBarColour(TINT a_iColour)
{
    if (m_pUnk80 != TNULL)
        m_pUnk80->m_iUnk94 = a_iColour;
}

void TUnk7F016E88::SetBackgroundColour(TINT a_iColour)
{
    if (m_pUnk84 != TNULL)
        m_pUnk84->m_iUnk94 = a_iColour;
}

TBOOL TUnk7F016E88::OnAttach()
{
    T2GUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk28;
    TFLOAT fRootW, fRootH;
    pRoot->GetDimensions(fRootW, fRootH);
    TINT iRootW = (TINT)fRootW;

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("WalkerBackground");
    m_pUnk84 = new TUnk7F038C88();
    m_pUnk84->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                      (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnk84->SetSection(pSection);
    m_pUnk84->m_iUnk94 = m_iUnk8C;
    m_pUnk84->SetEnabled(TTRUE);
    m_pUnk84->m_uiUnk44 = 1;
    m_pUnk84->m_uiFlags &= ~1;

    T2GUITextureSection *pBarSection = T2GUITextureSectionManager::GetTextureSection("WalkerBar");
    m_pUnk80 = new TUnk7F038C88();
    m_pUnk80->SetSize((TFLOAT)(pBarSection->m_iUnk10 - pBarSection->m_iUnk08),
                      (TFLOAT)(pBarSection->m_iUnk14 - pBarSection->m_iUnk0C));
    m_pUnk80->SetSection(pBarSection);
    m_pUnk80->m_iUnk94 = m_uiUnk88;
    m_pUnk80->m_uiUnk44 = 1;
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_pUnk80->GetPicture()->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vSpan(vUV1.x - vUV0.x, vUV1.y - vUV0.y);
    m_vUnk90 = vSpan;
    m_fUnk98 = (TFLOAT)(pBarSection->m_iUnk10 - pBarSection->m_iUnk08);
    m_pUnk80->SetEnabled(TTRUE);
    m_pUnk80->m_uiFlags &= ~1;

    m_pUnk84->RemoveFromParent();
    m_pUnk84->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pUnk84);
    TINT iX = m_oRectA8.m_iX;
    TINT iY = m_oRectA8.m_iY;
    iRootW -= iX;
    m_pUnk84->SetTransform((TFLOAT)iRootW, (TFLOAT)iY, 0.0f);
    TFLOAT fW, fH;
    m_pUnk84->GetDimensions(fW, fH);

    m_pUnk80->RemoveFromParent();
    m_pUnk80->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pUnk80);
    iRootW += m_oRectA8.m_iWidth;
    iY += m_oRectA8.m_iHeight;
    m_fUnk9C = (TFLOAT)iRootW;
    m_fUnkA0 = (TFLOAT)iY;
    m_pUnk80->SetTransform(m_fUnk9C, m_fUnkA0, 0.0f);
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

void TUnk7F016E88::ShowElement(TINT a_iUnk)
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
        TUnk7F018898::ShowElement(a_iUnk);
    }
}

void TUnk7F016E88::Update(TFLOAT a_fDeltaTime)
{
    if (IsElementShown() == (void *)1 && m_pUnk7C != TNULL && m_pUnk80 != TNULL)
        SetBarFraction((TFLOAT)m_pUnk7C->m_iUnk180 / (TFLOAT)m_pUnk7C->m_iUnk17C);
    TUnk7F018898::Update(a_fDeltaTime);
}

void TUnk7F016E88::SetBarFraction(TFLOAT a_fFraction)
{
    T2GUIRectangle *pPicture = m_pUnk80->GetPicture();
    TVector2 vUV0, vUV1, vUV2, vUV3;
    pPicture->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TVector2 vOffset(m_vUnk90.x * a_fFraction, m_vUnk90.y * a_fFraction);
    vUV0 = TVector2(vUV1.x - vOffset.x, vUV1.y - vOffset.y);
    vUV3 = TVector2(vUV2.x - vOffset.x, vUV2.y - vOffset.y);
    m_pUnk80->GetPicture()->SetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    TFLOAT fWidth = m_fUnk98 * a_fFraction;
    TFLOAT fPictureW, fPictureH;
    m_pUnk80->GetPicture()->GetDimensions(fPictureW, fPictureH);
    T2GUITransform *pTransform = &m_pUnk80->m_oTransform;
    TFLOAT fY = m_fUnkA0;
    pTransform->m_aVectors[2].x = m_fUnk9C + m_fUnk98 - fWidth;
    pTransform->m_aVectors[2].y = fY;
    m_pUnk80->GetPicture()->SetDimensions(fWidth, fPictureH);
}

void TUnk7F016E88::SetRecord(TUnk24 a_oRecord)
{
    SetHudRecord(a_oRecord);
}

void TUnk7F016E88::SetBarRect(const TUnk7F016E88Rect &a_rRect)
{
    m_oRectA8 = a_rRect;
}

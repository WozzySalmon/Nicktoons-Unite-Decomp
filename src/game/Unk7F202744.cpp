// Unit 0x7F202744-0x7F21863C: the HUD and menu GUI elements (credit lines,
// the plasma background, the lives and weapon icons, the front-end menu).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F2AE338.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"

// ---- TUnk7F202744: a line of the credits ----

TUnk7F202744::TUnk7F202744(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fUnk64 = a_fHeight * 0.5f;
    Unk7F2AE9D0(this, TNULL, a_fWidth);
    m_iUnk30 = m_iUnk2C = 7;
    m_uiFlags &= ~1;
}

void TUnk7F202744::SetText(const TWCHAR *a_wszText, TUnk801956C0 *a_pFont, TFLOAT a_fSpacing)
{
    m_iUnk50 = (TINT)a_pFont;
    m_pUnk4C = (void *)a_wszText;
    m_iUnk5C = 1;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    SetDimensions(fWidth, Unk7F2AD1B8(pFont));
    m_fUnk68 = Unk7F2AD1B8(pFont) + a_fSpacing;
    Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
    m_uiFlags |= 1;
}

TUnk7F202744::~TUnk7F202744()
{
    RemoveFromParent();
}

void TUnk7F202744::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_fUnk68 -= a_fDeltaTime * 25.0f;
        if (!(-m_fUnk68 <= m_fUnk64))
            m_uiFlags &= ~1;
        Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
        TUnkGUIElement::Tick(a_fDeltaTime);
    }
}

TBOOL TUnk7F202744::Unk7F2029B8()
{
    return m_fUnk68 <= 0.0f;
}

// ---- TUnk7F2029D8: the plasma background ----

extern TFLOAT lbl_80195DD8;
extern TFLOAT lbl_80195DDC;

TUnk7F2029D8::TUnk7F2029D8(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    m_fUnk5C = m_fUnk58 = 0.0f;
    m_iUnk60 = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4(a_szMatLib);
    Unk7F2AEFB4();
    TUtil::MemClear(m_apPicture, 0xC);
    Init(a_szGradient, a_szCloud, a_szCloudAdditive);
}

TUnk7F2029D8::~TUnk7F2029D8()
{
    Clear();
    TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_iUnk60);
    Unk7F2AEFB4();
}

void TUnk7F2029D8::Tick(TFLOAT a_fDeltaTime)
{
    UpdatePicture(0, a_fDeltaTime);
    UpdatePicture(1, a_fDeltaTime);
    UpdatePicture(2, a_fDeltaTime);
}

void TUnk7F2029D8::Init(const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    m_apPicture[0] = new TUnk7F2AE338();
    m_apPicture[0]->Unk7F2AE3F0(4);
    m_apPicture[0]->m_iUnk30 = m_apPicture[0]->m_iUnk2C = 0;
    m_apPicture[0]->m_iUnk3C = 0x911CBCFF;
    TUnkGUIElement *pElement = Unk7F2AECAC(a_szGradient)->m_pUnk18;
    pElement->Unk7(0);
    m_apPicture[0]->m_pUnk4C = pElement;
    AddChildTail(m_apPicture[0]);

    m_apPicture[1] = new TUnk7F2AE338();
    m_apPicture[1]->Unk7F2AE3F0(4);
    m_apPicture[1]->m_iUnk30 = m_apPicture[1]->m_iUnk2C = 0;
    pElement = Unk7F2AECAC(a_szCloud)->m_pUnk18;
    pElement->Unk7(0);
    m_apPicture[1]->m_pUnk4C = pElement;
    m_apPicture[1]->m_iUnk3C = 0x911CBCFF;
    AddChildTail(m_apPicture[1]);

    m_apPicture[2] = new TUnk7F2AE338();
    m_apPicture[2]->Unk7F2AE3F0(4);
    m_apPicture[2]->m_iUnk30 = m_apPicture[2]->m_iUnk2C = 0;
    pElement = Unk7F2AECAC(a_szCloudAdditive)->m_pUnk18;
    pElement->Unk7(3);
    m_apPicture[2]->m_pUnk4C = pElement;
    m_apPicture[2]->m_iUnk3C = 0x911CBCFF;
    AddChildTail(m_apPicture[2]);
}

void TUnk7F2029D8::Clear()
{
    TUnk7F2AE338 **ppPicture = m_apPicture;
    for (TINT i = 3; i != 0; i--) {
        if (*ppPicture) {
            (*ppPicture)->RemoveFromParent();
            if (*ppPicture)
                delete *ppPicture;
            *ppPicture = TNULL;
        }
        ppPicture++;
    }
}

void TUnk7F2029D8::UpdatePicture(TINT a_iIndex, TFLOAT a_fDeltaTime)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    switch (a_iIndex) {
    case 0: {
        TFLOAT *pPos = m_apPicture[a_iIndex]->m_pFloats54;
        pPos[0] = 0.0f;
        pPos[1] = 0.0f;
        pPos[3] = 0.0f;
        pPos[2] = fWidth;
        pPos[4] = 0.0f;
        pPos[5] = fHeight;
        pPos[6] = fWidth;
        pPos[7] = fHeight;
        TFLOAT *pUV = m_apPicture[a_iIndex]->m_pFloats58;
        pUV[7] = 1.0f;
        pUV[4] = 0.0f;
        pUV[0] = 0.0f;
        pUV[1] = 0.0f;
        pUV[2] = 1.0f;
        pUV[3] = 0.0f;
        pUV[5] = 1.0f;
        pUV[6] = 1.0f;
        return;
    }
    case 1: {
        m_fUnk58 = a_fDeltaTime * lbl_80195DD8 + m_fUnk58;
        TMath::NormaliseAngle(m_fUnk58);
        TVector2 vOffset;
        vOffset.x = 0.0f;
        vOffset.y = 1.0f;
        vOffset.Rotate(m_fUnk58);
        TFLOAT *pPos = m_apPicture[a_iIndex]->m_pFloats54;
        pPos[0] = 0.0f;
        pPos[1] = 0.0f;
        pPos[3] = 0.0f;
        pPos[2] = fWidth;
        pPos[4] = 0.0f;
        pPos[5] = fHeight;
        pPos[6] = fWidth;
        pPos[7] = fHeight;
        TFLOAT *pUV = m_apPicture[a_iIndex]->m_pFloats58;
        pUV[0] = vOffset.x;
        pUV[1] = vOffset.y;
        pUV[2] = vOffset.x + 2.0f;
        pUV[3] = vOffset.y;
        pUV[4] = vOffset.x;
        pUV[5] = vOffset.y + 2.0f;
        pUV[6] = vOffset.x + 2.0f;
        pUV[7] = vOffset.y + 2.0f;
        return;
    }
    case 2: {
        TFLOAT fScroll = a_fDeltaTime * lbl_80195DDC + m_fUnk5C;
        m_fUnk5C = fScroll;
        if (!(fScroll < 1.0f))
            m_fUnk5C = 0.0f;
        TFLOAT *pPos = m_apPicture[a_iIndex]->m_pFloats54;
        pPos[0] = 0.0f;
        pPos[1] = 0.0f;
        pPos[3] = 0.0f;
        pPos[2] = fWidth;
        pPos[4] = 0.0f;
        pPos[5] = fHeight;
        pPos[6] = fWidth;
        pPos[7] = fHeight;
        TFLOAT *pUV = m_apPicture[a_iIndex]->m_pFloats58;
        pUV[1] = m_fUnk5C;
        pUV[0] = 0.0f;
        pUV[2] = 1.0f;
        pUV[3] = m_fUnk5C;
        pUV[4] = 0.0f;
        pUV[5] = m_fUnk5C + 1.0f;
        pUV[6] = 1.0f;
        pUV[7] = m_fUnk5C + 1.0f;
        return;
    }
    }
}

void TUnk7F2029D8::Unk7F202FE0(TFLOAT a_fAlpha)
{
    TUnk7F2AE338 **ppPicture = m_apPicture;
    for (TINT i = 3; i != 0; i--) {
        TUnk7F2AE338 *pPicture = *ppPicture++;
        if (pPicture)
            pPicture->SetAlpha(a_fAlpha);
    }
}

TFLOAT TUnk7F2029D8::Unk7F20303C(TINT a_iIndex)
{
    return m_apPicture[a_iIndex]->GetAlpha();
}

// ---- TUnk7F203068: the AI network editor's debug button ----

TUnk7F203068::TUnk7F203068(const void *a_pStyle, void *a_pFont)
    : TUnk7F21A4EC(-1, 0x77000000, 0, 0, (const TCHAR **)a_pStyle), m_pText(TNULL), m_pfnCallback(TNULL), m_pUserData(TNULL), m_pFont(a_pFont)
{
    m_bUnkD0 = 0;
    m_bPressed = 0;
    m_bUnkD4 = 1;
    m_pText = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pText, m_pFont, 0.0f);
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 1;
    AddChildTail(m_pText);
}

TUnk7F203068::~TUnk7F203068()
{
    m_pText->RemoveFromParent();
    if (m_pText)
        delete m_pText;
}

void TUnk7F203068::SetText(const TWCHAR *a_wszText)
{
    m_strText = a_wszText;
    m_pText->m_pUnk4C = (void *)m_strText.GetString(0);
    m_pText->m_iUnk5C = 1;
    TFLOAT fScale = Unk7F2AD250(m_pFont, m_strText.GetString(0), 1.0f);
    m_pText->m_fUnk34 = fScale;
    m_pText->m_iUnk5C = 1;
    TFLOAT fWidth, fHeight;
    Unk7F21AF44(fWidth, fHeight);
    TFLOAT fTextWidth, fTextHeight;
    m_pText->GetDimensions(fTextWidth, fTextHeight);
    fTextWidth += fWidth;
    fTextHeight += fHeight;
    SetDimensions(fTextWidth, fTextHeight);
}

void TUnk7F203068::SetVisible(TBOOL a_bVisible)
{
    m_bUnkD4 = a_bVisible;
    if (a_bVisible != 0) {
        m_pText->m_iUnk3C = -1;
        return;
    }
    m_pText->m_iUnk3C = 0x7F7F7FFF;
}

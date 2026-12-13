// Unit 0x7F21A4EC-0x7F21B410: the glow picture.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/Helpers.h"
#include "game/AWeaponUpgradeState.h"

// ---- TUnk7F21A4EC: the glowing picture with eight icons ----

void Unk7F209E5C(TUnkGUIElement *a_pElement, TFLOAT a_fAlpha) __asm__("SetAlpha__14TUnkGUIElementf");

// Functions the original linker dropped left these here: a frame of
// "metalbar" and "metalcorner" pieces, the edge and corner cells of a 3x3
// grid, and their constants.
static TSTRIPPED void TUnk7F21A4EC_StrippedNames(const TCHAR **a_ppName)
{
    a_ppName[0] = "metalbar";
    a_ppName[1] = "metalcorner";
}

static TSTRIPPED TFLOAT TUnk7F21A4EC_StrippedCells(TINT a_iCell, TINT *a_pCells, TFLOAT a_fValue)
{
    static const TINT s_aUnk[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    static const TINT s_aEdges[4] = { 1, 7, 3, 5 };
    static const TINT s_aCorners[4] = { 0, 2, 6, 8 };
    a_pCells[0] = s_aUnk[a_iCell];
    a_pCells[1] = s_aEdges[a_iCell];
    a_pCells[2] = s_aCorners[a_iCell];
    return a_fValue - 2.0f;
}

static TSTRIPPED TFLOAT TUnk7F21A4EC_StrippedConstants(TFLOAT a_fValue)
{
    return (a_fValue - 2.0f) * 5.0f;
}

TUnk7F21A4EC::TUnk7F21A4EC(TINT a_iIconColour, TINT a_iGlowColour, TINT a_iUnk98, TINT a_iUnkA0,
                           const TCHAR **a_ppNames)
{
    TINT iZero = 0;
    m_iUnk98 = a_iUnk98;
    m_iUnkA0 = a_iUnkA0;
    m_ppUnkA4 = a_ppNames;
    m_fUnkA8 = 1.0f;
    m_iUnkB0 = iZero;
    m_iUnkAC = 1;

    m_pUnk94 = new TUnk7F2AE338();
    m_pUnk94->Unk7F2AE3F0(4);
    m_pUnk94->m_iUnk30 = m_pUnk94->m_iUnk2C = iZero;
    m_pUnk94->m_iUnk3C = -0x81;
    TUnk7F2AECAC *pEntry = Unk7F2AECAC("GreenGlow");
    m_pUnk94->m_pUnk4C = pEntry->m_pUnk18;
    TFLOAT *pUV = m_pUnk94->m_pFloats58;
    pUV[7] = 1.0f;
    pUV[4] = 0.0f;
    pUV[0] = 0.0f;
    pUV[1] = 0.0f;
    pUV[2] = 1.0f;
    pUV[3] = 0.0f;
    pUV[5] = 1.0f;
    pUV[6] = 1.0f;
    AddChildHead(m_pUnk94);

    m_pUnk90 = new TUnk7F2AE338();
    m_pUnk90->Unk7F2AE3F0(8);
    m_pUnk90->m_iUnk3C = a_iGlowColour;
    m_pUnk90->m_iUnk30 = m_pUnk90->m_iUnk2C = iZero;
    AddChildHead(m_pUnk90);

    TINT iOffset = 0;
    TUnk7F2AE338 **ppIcon = m_apIcon;
    for (TINT n = 8; n != 0; n--) {
        ppIcon[8] = (TUnk7F2AE338 *)Unk7F2AECAC(*(const TCHAR **)((TUINT8 *)m_ppUnkA4 + iOffset));
        *ppIcon = new TUnk7F2AE338();
        (*ppIcon)->Unk7F2AE3F0(4);
        (*ppIcon)->m_pUnk4C = ((TUnk7F2AECAC *)ppIcon[8])->m_pUnk18;
        TINT *pValues = (TINT *)(m_ppUnkA4 + 8);
        (*ppIcon)->m_iUnk2C = *(TINT *)((TUINT8 *)pValues + iOffset);
        (*ppIcon)->m_iUnk30 = 4;
        iOffset += 4;
        (*ppIcon)->m_iUnk3C = a_iIconColour;
        AddChildTail(*ppIcon);
        ppIcon++;
    }

    m_pUnk9C = new TUnkGUIElement();
    AddChildTail(m_pUnk9C);
}

TUnk7F21A4EC::~TUnk7F21A4EC()
{
    m_pUnk90->RemoveFromParent();
    delete m_pUnk90;
    m_pUnk94->RemoveFromParent();
    delete m_pUnk94;
    m_pUnk9C->RemoveFromParent();
    delete m_pUnk9C;
    for (TINT i = 0; i < 8; i++) {
        m_apIcon[i]->RemoveFromParent();
        delete m_apIcon[i];
    }
}

void TUnk7F21A4EC::SetShown(TINT a_iShown)
{
    m_iUnkAC = a_iShown;
    if (m_pUnk90)
        m_pUnk90->SetFlag(1, a_iShown);
    if (m_pUnk94)
        m_pUnk94->SetFlag(1, a_iShown);
    if (m_pUnk9C)
        m_pUnk9C->SetFlag(1, a_iShown);
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->SetFlag(1, a_iShown);
}

void TUnk7F21A4EC::Unk7F21A918(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk,
                               TFLOAT a_fPos)
{
    TUnk7F2AECAC *pEntry = m_apEntry[a_iIcon];
    TUnk7F2AECAC *pEntryB = m_apEntry[a_iIconB];
    TUnk7F2AECAC *pEntryC = m_apEntry[a_iIconC];
    TFLOAT fHeight = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C);
    TFLOAT fWidthB = (TFLOAT)(pEntryB->m_iUnk10 - pEntryB->m_iUnk08);
    TFLOAT fWidthC = (TFLOAT)(pEntryC->m_iUnk10 - pEntryC->m_iUnk08);
    TFLOAT fY0 = 0.0f;
    TFLOAT fY1 = 0.0f;
    TFLOAT fPos = a_fPos * 0.5f;
    if (a_iUnk != 0)
        fPos -= m_fUnkA8 * 10.0f;
    if (a_iFlip != 0)
        fY0 = fHeight;
    else
        fY1 = -fHeight;
    if (a_iFlip != 0) {
        fY0 += *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x44);
        fY1 += *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x44);
    } else {
        fY0 -= *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x44);
        fY1 -= *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x44);
    }
    TFLOAT *pXY = m_apIcon[a_iIcon]->m_pFloats54;
    TFLOAT fRight = fPos - fWidthC;
    TFLOAT fLeft = fWidthB - fPos;
    pXY[7] = fY0;
    pXY[3] = fY1;
    pXY[4] = fLeft;
    pXY[6] = fRight;
    pXY[0] = fLeft;
    pXY[1] = fY1;
    pXY[2] = fRight;
    pXY[5] = fY0;
    TFLOAT *pUV = m_apIcon[a_iIcon]->m_pFloats58;
    ((TVector2 *)&pUV[0])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk1C)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk1C)->y);
    ((TVector2 *)&pUV[2])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk24)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk24)->y);
    ((TVector2 *)&pUV[4])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk34)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk34)->y);
    ((TVector2 *)&pUV[6])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk2C)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk2C)->y);
}

void TUnk7F21A4EC::Unk7F21AAD4(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk,
                               TFLOAT a_fPos)
{
    TUnk7F2AECAC *pEntry = m_apEntry[a_iIcon];
    TUnk7F2AECAC *pEntryB = m_apEntry[a_iIconB];
    TUnk7F2AECAC *pEntryC = m_apEntry[a_iIconC];
    TFLOAT fHeight = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C);
    TFLOAT fX0 = 0.0f;
    TFLOAT fX1 = 0.0f;
    TFLOAT fPos = a_fPos * 0.5f;
    if (a_iFlip != 0)
        fX0 = fHeight;
    else
        fX1 = -fHeight;
    if (a_iFlip != 0) {
        fX0 += *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x40);
        fX1 += *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x40);
    } else {
        fX0 -= *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x40);
        fX1 -= *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x40);
    }
    TFLOAT fShift;
    if (a_iUnk != 0) {
        fShift = m_fUnkA8 * 10.0f;
        if (a_iFlip == 0)
            fShift = -fShift;
    } else {
        fShift = 0.0f;
    }
    TFLOAT *pXY = m_apIcon[a_iIcon]->m_pFloats54;
    TFLOAT fTop = fPos - (TFLOAT)(pEntryC->m_iUnk14 - pEntryC->m_iUnk0C);
    TFLOAT fBottom = (TFLOAT)(pEntryB->m_iUnk14 - pEntryB->m_iUnk0C) - fPos;
    pXY[7] = fTop;
    pXY[3] = fBottom;
    pXY[4] = fX1 + fShift;
    pXY[6] = fX0 + fShift;
    pXY[0] = fX1;
    pXY[1] = fBottom;
    pXY[2] = fX0;
    pXY[5] = fTop;
    TFLOAT *pUV = m_apIcon[a_iIcon]->m_pFloats58;
    ((TVector2 *)&pUV[0])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk34)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk34)->y);
    ((TVector2 *)&pUV[2])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk1C)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk1C)->y);
    ((TVector2 *)&pUV[4])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk2C)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk2C)->y);
    ((TVector2 *)&pUV[6])->Set(((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk24)->x, ((TVector2 *)&m_apEntry[a_iIcon]->m_fUnk24)->y);
}

void TUnk7F21A4EC::Unk7F21ACAC(TINT a_iIcon, TINT a_iFlipX, TINT a_iFlipY, TINT a_iSwapU, TINT a_iSwapV,
                               TINT a_iShift)
{
    TUnk7F2AECAC *pEntry = m_apEntry[a_iIcon];
    TFLOAT fWidth = (TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08);
    TFLOAT fHeight = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C);
    TFLOAT fX0 = 0.0f;
    TFLOAT fY0 = 0.0f;
    TFLOAT fX1 = 0.0f;
    TFLOAT fY1 = 0.0f;
    if (a_iFlipX != 0)
        fX1 = fWidth;
    else
        fX0 = -fWidth;
    if (a_iFlipY != 0)
        fY1 = fHeight;
    else
        fY0 = -fHeight;
    if (m_iUnkAC == 1)
        m_apIcon[a_iIcon]->m_uiFlags |= 1;
    TFLOAT *pXY = m_apIcon[a_iIcon]->m_pFloats54;
    TFLOAT *pUV = m_apIcon[a_iIcon]->m_pFloats58;
    TFLOAT fShift;
    if (a_iShift != 0) {
        fShift = m_fUnkA8 * 10.0f;
        if (a_iIcon != 6)
            fShift = -fShift;
    } else {
        fShift = 0.0f;
    }
    pXY[0] = fX0 + fShift;
    pXY[1] = fY0;
    pXY[2] = fX1 + fShift;
    pXY[5] = fY1;
    pXY[4] = fX0 + fShift;
    pXY[3] = fY0;
    pXY[6] = fX1 + fShift;
    pXY[7] = fY1;
    TVector2 aUV[4];
    aUV[0].Set(m_apEntry[a_iIcon]->m_fUnk1C, m_apEntry[a_iIcon]->m_fUnk20);
    aUV[1].Set(m_apEntry[a_iIcon]->m_fUnk24, m_apEntry[a_iIcon]->m_fUnk28);
    aUV[2].Set(m_apEntry[a_iIcon]->m_fUnk34, m_apEntry[a_iIcon]->m_fUnk38);
    aUV[3].Set(m_apEntry[a_iIcon]->m_fUnk2C, m_apEntry[a_iIcon]->m_fUnk30);
    if (a_iSwapU != 0) {
        TSwapValues(aUV[0], aUV[1]);
        TSwapValues(aUV[2], aUV[3]);
    }
    if (a_iSwapV != 0) {
        TSwapValues(aUV[0], aUV[2]);
        TSwapValues(aUV[1], aUV[3]);
    }
    for (TINT i = 0; i < 4; i++)
        ((TVector2 *)pUV)[i] = aUV[i];
}

void TUnk7F21A4EC::Unk7F21AF44(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    a_rfHeight = 2.0f * (TFLOAT)(m_apEntry[0]->m_iUnk14 - m_apEntry[0]->m_iUnk0C);
    a_rfWidth = 2.0f * (TFLOAT)(m_apEntry[0]->m_iUnk14 - m_apEntry[0]->m_iUnk0C);
    if (m_iUnk98 != 0)
        a_rfWidth = m_fUnkA8 * 10.0f + a_rfWidth;
}

// Lays the picture out in its size (the parent's, when it follows it): the
// child element inside the corners, the glow's eight corners and its four
// inner ones, then the side and corner icons.
void TUnk7F21A4EC::Render()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    if (m_pParent && m_iUnkA0) {
        m_pParent->GetDimensions(fWidth, fHeight);
        SetDimensions(fWidth, fHeight);
    } else {
        GetDimensions(fWidth, fHeight);
    }
    TFLOAT fCornerW;
    TFLOAT fCornerH;
    Unk7F21AF44(fCornerW, fCornerH);
    m_pUnk9C->SetDimensions(fWidth - 2.0f * fCornerW, fHeight - 2.0f * fCornerH);
    TUnk7F2AECAC *pEntry = m_apEntry[4];
    TFLOAT fIconW = (TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08);
    TFLOAT fIconH = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C);
    TINT iShift = m_iUnk98;
    TFLOAT fShift;
    if (iShift != 0)
        fShift = m_fUnkA8 * 10.0f;
    else
        fShift = 0.0f;
    TFLOAT fBorder = *(TFLOAT *)((TUINT8 *)m_ppUnkA4 + 0x48);
    TFLOAT fInnerW = fWidth - 2.0f * fBorder;
    TFLOAT fInnerH = fHeight - 2.0f * fBorder;
    TFLOAT fRatio = fInnerH / fInnerW;
    TFLOAT fHalfW = fIconW * 0.5f;
    TFLOAT *pGlow = m_pUnk90->m_pFloats54;
    pGlow[0] = fBorder + fHalfW;
    pGlow[1] = fBorder;
    pGlow[2] = fBorder + fInnerW - fHalfW;
    pGlow[3] = fBorder;
    pGlow[4] = fBorder;
    pGlow[5] = fBorder + fIconH;
    pGlow[6] = fBorder + fInnerW;
    pGlow[7] = fBorder + fIconH;
    pGlow[8] = fBorder + fShift;
    pGlow[9] = fInnerH + fBorder - fIconH;
    pGlow[10] = fBorder - fShift + fInnerW;
    pGlow[11] = fInnerH + fBorder - fIconH;
    pGlow[12] = fBorder + fShift + fHalfW;
    pGlow[13] = fInnerH + fBorder;
    pGlow[14] = fBorder - fShift + fInnerW - fHalfW;
    pGlow[15] = fInnerH + fBorder;
    if (!(fRatio >= 0.5f) && m_iUnkB0 == 0)
        m_pUnk94->m_uiFlags &= ~1u;
    TFLOAT *pInner = m_pUnk94->m_pFloats54;
    pInner[0] = fBorder;
    pInner[1] = fBorder + fIconH;
    pInner[2] = fBorder + fInnerW;
    pInner[3] = fBorder + fIconH;
    pInner[4] = fBorder + fShift;
    pInner[5] = fInnerH + fBorder - fIconH;
    pInner[6] = fBorder - fShift + fInnerW;
    pInner[7] = fInnerH + fBorder - fIconH;
    Unk7F21A918(0, 4, 5, 1, 0, fWidth);
    Unk7F21A918(1, 6, 7, 0, iShift, fWidth);
    Unk7F21AAD4(2, 4, 6, 1, iShift, fHeight);
    Unk7F21AAD4(3, 5, 7, 0, iShift, fHeight);
    Unk7F21ACAC(4, 1, 1, 1, 0, 0);
    Unk7F21ACAC(5, 0, 1, 0, 0, 0);
    Unk7F21ACAC(7, 0, 0, 0, 1, iShift);
    Unk7F21ACAC(6, 1, 0, 1, 1, iShift);
    TUnkGUIElement::Render();
}

void TUnk7F21A4EC::SetColourA(TUINT32 a_uiColour)
{
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->m_iUnk3C = a_uiColour;
}

void TUnk7F21A4EC::SetColourB(TUINT32 a_uiColour)
{
    if (m_pUnk90)
        m_pUnk90->m_iUnk3C = a_uiColour;
}

void TUnk7F21A4EC::Unk7F21B3A4(TFLOAT a_fAlpha)
{
    if (m_pUnk90)
        Unk7F209E5C(m_pUnk90, a_fAlpha);
}

void TUnk7F21A4EC::Unk7F21B3D0(TFLOAT a_fAlpha)
{
    if (m_pUnk94)
        Unk7F209E5C(m_pUnk94, a_fAlpha);
}

void TUnk7F21A4EC::Unk7F21B3FC()
{
    m_pUnk94->m_uiFlags &= ~1u;
}

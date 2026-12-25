// Unit 0x7F21A4EC-0x7F21B410: the glow picture.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/Helpers.h"
#include "game/AWeaponUpgradeState.h"

// ---- AGUIFrame: the glowing picture with eight icons ----

void T2GUIElement_SetAlpha(T2GUIElement *a_pElement, TFLOAT a_fAlpha) __asm__("SetAlpha__12T2GUIElementf");

// The metal frame, the style most pictures use (the other users declare it as
// its name table).
extern const AGUIFrameStyle g_apszFrameStyle = {
    { "metalbar", "metalbar", "metalbar", "metalbar", "metalcorner", "metalcorner", "metalcorner", "metalcorner" },
    { 1, 7, 3, 5, 0, 2, 6, 8 },
    2.0f, 2.0f, 5.0f
};

AGUIFrame::AGUIFrame(TINT a_iIconColour, TINT a_iGlowColour, TINT a_iUnk98, TINT a_iUnkA0,
                           const TCHAR **a_ppNames)
{
    m_iBorderShift = a_iUnk98;
    m_iFillsParent = a_iUnkA0;
    m_ppStyle = a_ppNames;
    m_fBorderScale = 1.0f;
    m_iKeepsWidth = 0;
    m_iShown = 1;

    m_pBackground = new T2GUIPolygon();
    m_pBackground->CreateBuffers(4);
    m_pBackground->m_iPivot = m_pBackground->m_iAnchor = 0;
    m_pBackground->m_iColour = -0x81;
    T2GUITextureSection *pEntry = T2GUITextureSectionManager_GetTextureSection("GreenGlow");
    m_pBackground->m_pMaterial = pEntry->m_pMaterial;
    TVector2 *pUV = reinterpret_cast<TVector2 *>(m_pBackground->m_pFloats58);
    pUV[0].Set(0.0f, 0.0f);
    pUV[1].Set(1.0f, 0.0f);
    pUV[2].Set(0.0f, 1.0f);
    pUV[3].Set(1.0f, 1.0f);
    AddChildHead(m_pBackground);

    m_pGlow = new T2GUIPolygon();
    m_pGlow->CreateBuffers(8);
    m_pGlow->m_iColour = a_iGlowColour;
    m_pGlow->m_iPivot = m_pGlow->m_iAnchor = 0;
    AddChildHead(m_pGlow);

    for (TINT i = 0; i < 8; i++) {
        m_apEntry[i] = T2GUITextureSectionManager_GetTextureSection(GetStyle()->m_apszNames[i]);
        m_apIcon[i] = new T2GUIPolygon();
        m_apIcon[i]->CreateBuffers(4);
        m_apIcon[i]->m_pMaterial = m_apEntry[i]->m_pMaterial;
        m_apIcon[i]->SetAttachment(GetStyle()->m_aiCells[i], 4);
        m_apIcon[i]->m_iColour = a_iIconColour;
        AddChildTail(m_apIcon[i]);
    }

    m_pContent = new T2GUIElement();
    AddChildTail(m_pContent);
}

AGUIFrame::~AGUIFrame()
{
    m_pGlow->RemoveFromParent();
    delete m_pGlow;
    m_pBackground->RemoveFromParent();
    delete m_pBackground;
    m_pContent->RemoveFromParent();
    delete m_pContent;
    for (TINT i = 0; i < 8; i++) {
        m_apIcon[i]->RemoveFromParent();
        delete m_apIcon[i];
    }
}

void AGUIFrame::SetShown(TINT a_iShown)
{
    m_iShown = a_iShown;
    if (m_pGlow)
        m_pGlow->SetFlag(1, a_iShown);
    if (m_pBackground)
        m_pBackground->SetFlag(1, a_iShown);
    if (m_pContent)
        m_pContent->SetFlag(1, a_iShown);
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->SetFlag(1, a_iShown);
}

void AGUIFrame::PlaceHorizontalPiece(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk,
                               TFLOAT a_fPos)
{
    T2GUITextureSection *pEntry = m_apEntry[a_iIcon];
    T2GUITextureSection *pEntryB = m_apEntry[a_iIconB];
    T2GUITextureSection *pEntryC = m_apEntry[a_iIconC];
    TFLOAT fHeight = (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop);
    TFLOAT fWidthB = (TFLOAT)(pEntryB->m_iRight - pEntryB->m_iLeft);
    TFLOAT fWidthC = (TFLOAT)(pEntryC->m_iRight - pEntryC->m_iLeft);
    TFLOAT fY0 = 0.0f;
    TFLOAT fY1 = 0.0f;
    TFLOAT fPos = a_fPos * 0.5f;
    if (a_iUnk != 0)
        fPos -= m_fBorderScale * 10.0f;
    if (a_iFlip != 0)
        fY0 = fHeight;
    else
        fY1 = -fHeight;
    if (a_iFlip != 0) {
        fY1 += GetStyle()->m_fInsetY;
        fY0 += GetStyle()->m_fInsetY;
    } else {
        fY1 -= GetStyle()->m_fInsetY;
        fY0 -= GetStyle()->m_fInsetY;
    }
    TVector2 *pXY = reinterpret_cast<TVector2 *>(m_apIcon[a_iIcon]->m_pFloats54);
    TFLOAT fLeft = fWidthB - fPos;
    TFLOAT fRight = fPos - fWidthC;
    pXY[0].Set(fLeft, fY1);
    pXY[1].Set(fRight, fY1);
    pXY[2].Set(fLeft, fY0);
    pXY[3].Set(fRight, fY0);
    TVector2 *pUV = reinterpret_cast<TVector2 *>(m_apIcon[a_iIcon]->m_pFloats58);
    pUV[0].Set(m_apEntry[a_iIcon]->m_fU0, m_apEntry[a_iIcon]->m_fV0);
    pUV[1].Set(m_apEntry[a_iIcon]->m_fU1, m_apEntry[a_iIcon]->m_fV1);
    pUV[2].Set(m_apEntry[a_iIcon]->m_fU3, m_apEntry[a_iIcon]->m_fV3);
    pUV[3].Set(m_apEntry[a_iIcon]->m_fU2, m_apEntry[a_iIcon]->m_fV2);
}

void AGUIFrame::PlaceVerticalPiece(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk,
                               TFLOAT a_fPos)
{
    T2GUITextureSection *pEntry = m_apEntry[a_iIcon];
    T2GUITextureSection *pEntryB = m_apEntry[a_iIconB];
    T2GUITextureSection *pEntryC = m_apEntry[a_iIconC];
    TFLOAT fHeight = (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop);
    TFLOAT fHeightB = (TFLOAT)(pEntryB->m_iBottom - pEntryB->m_iTop);
    TFLOAT fHeightC = (TFLOAT)(pEntryC->m_iBottom - pEntryC->m_iTop);
    TFLOAT fX0 = 0.0f;
    TFLOAT fX1 = 0.0f;
    TFLOAT fPos = a_fPos * 0.5f;
    if (a_iFlip != 0)
        fX0 = fHeight;
    else
        fX1 = -fHeight;
    if (a_iFlip != 0) {
        fX1 += GetStyle()->m_fInsetX;
        fX0 += GetStyle()->m_fInsetX;
    } else {
        fX1 -= GetStyle()->m_fInsetX;
        fX0 -= GetStyle()->m_fInsetX;
    }
    TFLOAT fShift;
    if (a_iUnk != 0) {
        fShift = m_fBorderScale * 10.0f;
        if (a_iFlip == 0)
            fShift = -fShift;
    } else {
        fShift = 0.0f;
    }
    TVector2 *pXY = reinterpret_cast<TVector2 *>(m_apIcon[a_iIcon]->m_pFloats54);
    TFLOAT fBottom = fHeightB - fPos;
    TFLOAT fTop = fPos - fHeightC;
    pXY[0].Set(fX1, fBottom);
    pXY[1].Set(fX0, fBottom);
    pXY[2].Set(fX1 + fShift, fTop);
    pXY[3].Set(fX0 + fShift, fTop);
    TVector2 *pUV = reinterpret_cast<TVector2 *>(m_apIcon[a_iIcon]->m_pFloats58);
    pUV[0].Set(m_apEntry[a_iIcon]->m_fU3, m_apEntry[a_iIcon]->m_fV3);
    pUV[1].Set(m_apEntry[a_iIcon]->m_fU0, m_apEntry[a_iIcon]->m_fV0);
    pUV[2].Set(m_apEntry[a_iIcon]->m_fU2, m_apEntry[a_iIcon]->m_fV2);
    pUV[3].Set(m_apEntry[a_iIcon]->m_fU1, m_apEntry[a_iIcon]->m_fV1);
}

void AGUIFrame::PlaceCorner(TINT a_iIcon, TINT a_iFlipX, TINT a_iFlipY, TINT a_iSwapU, TINT a_iSwapV,
                               TINT a_iShift)
{
    T2GUITextureSection *pEntry = m_apEntry[a_iIcon];
    TFLOAT fWidth = (TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft);
    TFLOAT fHeight = (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop);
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
    if (m_iShown == 1)
        m_apIcon[a_iIcon]->m_uiFlags |= 1;
    TFLOAT *pXY = m_apIcon[a_iIcon]->m_pFloats54;
    TFLOAT *pUV = m_apIcon[a_iIcon]->m_pFloats58;
    TFLOAT fShift;
    if (a_iShift != 0) {
        fShift = m_fBorderScale * 10.0f;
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
    // DEADLOCAL: 8 bytes of the original's frame that no instruction touches;
    // the function matches only with an unused local here. Its type and name
    // are guesses.
    TVector2 vUnused;
    aUV[0].Set(m_apEntry[a_iIcon]->m_fU0, m_apEntry[a_iIcon]->m_fV0);
    aUV[1].Set(m_apEntry[a_iIcon]->m_fU1, m_apEntry[a_iIcon]->m_fV1);
    aUV[2].Set(m_apEntry[a_iIcon]->m_fU3, m_apEntry[a_iIcon]->m_fV3);
    aUV[3].Set(m_apEntry[a_iIcon]->m_fU2, m_apEntry[a_iIcon]->m_fV2);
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

void AGUIFrame::GetMinimumSize(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    a_rfHeight = 2.0f * (TFLOAT)(m_apEntry[0]->m_iBottom - m_apEntry[0]->m_iTop);
    a_rfWidth = 2.0f * (TFLOAT)(m_apEntry[0]->m_iBottom - m_apEntry[0]->m_iTop);
    if (m_iBorderShift != 0)
        a_rfWidth = m_fBorderScale * 10.0f + a_rfWidth;
}

// Lays the picture out in its size (the parent's, when it follows it): the
// child element inside the corners, the glow's eight corners and its four
// inner ones, then the side and corner icons.
void AGUIFrame::Render()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    if (m_pParent && m_iFillsParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        SetDimensions(fWidth, fHeight);
    } else {
        GetDimensions(fWidth, fHeight);
    }
    TFLOAT fCornerW;
    TFLOAT fCornerH;
    GetMinimumSize(fCornerW, fCornerH);
    m_pContent->SetDimensions(fWidth - 2.0f * fCornerW, fHeight - 2.0f * fCornerH);
    T2GUITextureSection *pEntry = m_apEntry[4];
    TFLOAT fIconW = (TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft);
    TFLOAT fIconH = (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop);
    TINT iShift = m_iBorderShift;
    TFLOAT fShift;
    if (iShift != 0)
        fShift = m_fBorderScale * 10.0f;
    else
        fShift = 0.0f;
    TFLOAT fBorder = GetStyle()->m_fBorder;
    TFLOAT fInnerW = fWidth - 2.0f * fBorder;
    TFLOAT fInnerH = fHeight - 2.0f * fBorder;
    TFLOAT fRatio = fInnerH / fInnerW;
    TFLOAT fHalfW = fIconW * 0.5f;
    // One pointer for both corner arrays (the glow's, then the inner
    // frame's): the original reuses the variable.
    TFLOAT *pFloats = m_pGlow->m_pFloats54;
    pFloats[0] = fBorder + fHalfW;
    pFloats[1] = fBorder;
    pFloats[2] = fBorder + fInnerW - fHalfW;
    pFloats[3] = fBorder;
    pFloats[4] = fBorder;
    pFloats[5] = fBorder + fIconH;
    pFloats[6] = fBorder + fInnerW;
    pFloats[7] = fBorder + fIconH;
    pFloats[8] = fBorder + fShift;
    pFloats[9] = fInnerH + fBorder - fIconH;
    pFloats[10] = fBorder - fShift + fInnerW;
    pFloats[11] = fInnerH + fBorder - fIconH;
    pFloats[12] = fBorder + fShift + fHalfW;
    pFloats[13] = fInnerH + fBorder;
    pFloats[14] = fBorder - fShift + fInnerW - fHalfW;
    pFloats[15] = fInnerH + fBorder;
    if (fRatio < 0.5f && m_iKeepsWidth == 0)
        m_pBackground->m_uiFlags &= ~1u;
    pFloats = m_pBackground->m_pFloats54;
    pFloats[0] = fBorder;
    pFloats[1] = fBorder + fIconH;
    pFloats[2] = fBorder + fInnerW;
    pFloats[3] = fBorder + fIconH;
    pFloats[4] = fBorder + fShift;
    pFloats[5] = fInnerH + fBorder - fIconH;
    pFloats[6] = fBorder - fShift + fInnerW;
    pFloats[7] = fInnerH + fBorder - fIconH;
    PlaceHorizontalPiece(0, 4, 5, 1, 0, fWidth);
    PlaceHorizontalPiece(1, 6, 7, 0, iShift, fWidth);
    PlaceVerticalPiece(2, 4, 6, 1, iShift, fHeight);
    PlaceVerticalPiece(3, 5, 7, 0, iShift, fHeight);
    PlaceCorner(4, 1, 1, 1, 0, 0);
    PlaceCorner(5, 0, 1, 0, 0, 0);
    PlaceCorner(7, 0, 0, 0, 1, iShift);
    PlaceCorner(6, 1, 0, 1, 1, iShift);
    T2GUIElement::Render();
}

void AGUIFrame::SetColourA(TUINT32 a_uiColour)
{
    for (TINT i = 0; i < 8; i++)
        if (m_apIcon[i])
            m_apIcon[i]->m_iColour = a_uiColour;
}

void AGUIFrame::SetColourB(TUINT32 a_uiColour)
{
    if (m_pGlow)
        m_pGlow->m_iColour = a_uiColour;
}

void AGUIFrame::SetGlowAlpha(TFLOAT a_fAlpha)
{
    if (m_pGlow)
        T2GUIElement_SetAlpha(m_pGlow, a_fAlpha);
}

void AGUIFrame::SetTextAlpha(TFLOAT a_fAlpha)
{
    if (m_pBackground)
        T2GUIElement_SetAlpha(m_pBackground, a_fAlpha);
}

void AGUIFrame::HideText()
{
    m_pBackground->m_uiFlags &= ~1u;
}

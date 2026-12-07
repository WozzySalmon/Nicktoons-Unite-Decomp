// Unit 0x7F21A4EC-0x7F21B410: the glow picture.


#include <new>
#include "game/TUnk7F2AECAC.h"
#include "toshi/TMemory.h"
#include "toshi/Helpers.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F21863C.h"
#include "game/TUnk7F219FDC.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F218C84.h"


// ---- TUnk7F21A4EC: the glowing picture with eight icons ----

void Unk7F209E5C(TUnkGUIElement *a_pElement, TFLOAT a_fAlpha) __asm__("SetAlpha__14TUnkGUIElementf");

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

void TUnk7F21A4EC::Unk7F21A918(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk,
                               TFLOAT a_fPos)
{
    TUnk7F2AECAC *pEntry = m_apEntry[a_iIcon];
    TUnk7F2AECAC *pEntryB = m_apEntry[a_iIconB];
    TUnk7F2AECAC *pEntryC = m_apEntry[a_iIconC];
    TFLOAT fHeight = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C);
    TFLOAT fWidthB = (TFLOAT)(pEntryB->m_iUnk10 - pEntryB->m_iUnk08);
    TFLOAT fWidthC = (TFLOAT)(pEntryC->m_iUnk10 - pEntryC->m_iUnk08);
    TFLOAT fPos = a_fPos * 0.5f;
    TFLOAT fY0 = 0.0f;
    TFLOAT fY1 = 0.0f;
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
    TFLOAT fPos = a_fPos * 0.5f;
    TFLOAT fX0 = 0.0f;
    TFLOAT fX1 = 0.0f;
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

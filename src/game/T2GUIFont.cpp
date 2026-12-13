// Unit 0x7F2AD0B0-0x7F2ADC30: T2GUIFont (include/game/T2GUIFont.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnkGUIElement.h"
#include "toshi/T2GUITransform.h"
#include "toshi/TVector2.h"
#include "toshi/TMemory.h"
#include "game/T2GUIFont.h"
#include "game/T2GUIFontManager.h"
#include "toshi/TUnk7F26245C.h"
#include <string.h>
#include "toshi/TStringManager.h"
#include "game/TUnk7F2AE894.h"

// ---- The font ----

// The game's own iswspace for 16-bit characters (only the first 256 count).
// A macro: as an inline function the && chains it is used in would make a
// 0 or 1 first.
#define IS_SPACE(C) ((((C)&0xFF) - 9 <= 4u || ((C)&0xFF) == 0x20) && ((C)&0xFF00) == 0)

static inline TUnk7F2AE894 *GetRenderer()
{
    return (TUnk7F2AE894 *)lbl_80196140->GetUnk00();
}

T2GUIFont::T2GUIFont()
{
    m_pFontDef = TNULL;
    m_pMaterial = TNULL;
}

T2GUIFont::~T2GUIFont()
{
    Destroy();
}

TBOOL T2GUIFont::Create(T2GUIFontDef *a_pFontDef)
{
    m_pFontDef = a_pFontDef;
    m_pMaterial = GetRenderer()->CreateMaterialFromName(m_pFontDef->m_szTextureName);
    return TTRUE;
}

void T2GUIFont::Destroy()
{
    GetRenderer()->DestroyMaterial(m_pMaterial);
    m_pMaterial = TNULL;
    m_pFontDef = TNULL;
}

TFLOAT T2GUIFont::GetLineHeight()
{
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef)
        return (TFLOAT)pDef->m_uiLineHeight;
    return 0.0f;
}

TFLOAT T2GUIFont::GetLinesMargin()
{
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef)
        return (TFLOAT)pDef->m_iLinesMargin;
    return 0.0f;
}

// The original has an unread 0.0f between GetLinesMargin's and
// GetTextWidth's constants: a function the linker removed (TSTRIPPED).
static TSTRIPPED TFLOAT T2GUIFont_StrippedC() { return 0.0f; }

TFLOAT T2GUIFont::GetTextWidth(const TWCHAR *a_wszText, TFLOAT a_fScale)
{
    if (a_wszText && m_pFontDef)
        return GetTextWidth(a_wszText, TStringManager::String16Length(a_wszText), a_fScale);
    return 0.0f;
}

TFLOAT T2GUIFont::GetTextHeightWrapped(const TWCHAR *a_wszText, TFLOAT a_fMaxWidth, TFLOAT a_fScale)
{
    TFLOAT fHeight = 0.0f;
    if (a_wszText == TNULL)
        return fHeight;
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef == TNULL)
        return fHeight;
    TFLOAT fLineStep = (pDef->m_uiLineHeight + pDef->m_iLinesMargin) * a_fScale;
    do {
        while (*a_wszText != 0 && IS_SPACE(*a_wszText) && *a_wszText != '\n')
            a_wszText++;
        if (*a_wszText == '\n') {
            a_wszText++;
            fHeight += fLineStep;
        } else {
            if (*a_wszText == 0)
                return fHeight;
            fHeight += fLineStep;
            TFLOAT fWidth = 0.0f;
            const TWCHAR *pBreak = TNULL;
            for (;;) {
                TUINT uiChar = *a_wszText;
                if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
                    T2GUIFontDefCharacterData *pData =
                        &pDef->m_pCharactersData[pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter]];
                    if (pData)
                        fWidth += (pData->m_iLeftPadding + pData->m_uiCharWidth + pData->m_iRightPadding +
                                   pDef->m_iLetterSpacing) *
                                  a_fScale;
                }
                if (*a_wszText == '\n') {
                    pBreak = a_wszText;
                    a_wszText++;
                    break;
                }
                if (IS_SPACE(*a_wszText))
                    pBreak = a_wszText;
                a_wszText++;
                if (*a_wszText == 0)
                    break;
                if (!(fWidth < a_fMaxWidth))
                    break;
            }
            if (*a_wszText != 0 && pBreak)
                a_wszText = pBreak;
        }
    } while (*a_wszText != 0);
    return fHeight;
}

void T2GUIFont::DrawTextWrapped(const TWCHAR *a_wszText, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight,
                                TINT a_iColour, TFLOAT a_fScale, TINT a_iAlign, CharCallback a_fnCallback)
{
    if (a_wszText == TNULL || *a_wszText == 0)
        return;
    T2GUIFontDef *pDef = m_pFontDef;
    if (pDef == TNULL)
        return;
    const TWCHAR *pText = a_wszText;
    TFLOAT fLineStep = (pDef->m_uiLineHeight + pDef->m_iLinesMargin) * a_fScale;
    while (*pText != 0) {
        while (*pText != 0 && IS_SPACE(*pText) && *pText != '\n')
            pText++;
        if (*pText == '\n') {
            pText++;
        } else {
            if (*pText == 0)
                return;
            const TWCHAR *pLine = pText;
            TFLOAT fWidth = 0.0f;
            TFLOAT fBreakWidth = fWidth;
            const TWCHAR *pBreak = TNULL;
            pDef = m_pFontDef;
            for (;;) {
                TUINT uiChar = *pText;
                if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
                    T2GUIFontDefCharacterData *pData =
                        &pDef->m_pCharactersData[pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter]];
                    if (pData)
                        fWidth += (pData->m_iLeftPadding + pData->m_uiCharWidth + pData->m_iRightPadding +
                                   pDef->m_iLetterSpacing) *
                                  a_fScale;
                }
                if (*pText == '\n') {
                    pBreak = pText;
                    fBreakWidth = fWidth;
                    pText++;
                    break;
                }
                if (IS_SPACE(*pText)) {
                    pBreak = pText;
                    fBreakWidth = fWidth;
                }
                pText++;
                if (*pText == 0)
                    break;
                if (fWidth >= a_fWidth)
                    break;
            }
            if (*pText == 0)
                fBreakWidth = fWidth;
            else if (pBreak)
                pText = pBreak;
            TFLOAT fPosX;
            switch (a_iAlign) {
            case 0:
                fPosX = a_fX;
                break;
            case 1:
                fPosX = (a_fWidth - fBreakWidth) * 0.5f + a_fX;
                break;
            case 2:
                fPosX = a_fX + (a_fWidth - fBreakWidth);
                break;
            default:
                fPosX = a_fX;
                break;
            }
            DrawTextSingleLine(pLine, pText - pLine, fPosX, a_fY, a_iColour, a_fScale, a_fnCallback);
            a_fY += fLineStep;
        }
    }
}

// Stand-ins for two functions the original linker removed: their
// constants sit after DrawTextWrapped's and after DrawTextSingleLine's.
static TSTRIPPED TFLOAT T2GUIFont_StrippedA(TINT a_iValue, TFLOAT a_fValue)
{
    return (TFLOAT)a_iValue * 0.5f + (a_fValue > 0.0f ? a_fValue : 0.0f);
}

void T2GUIFont::DrawTextSingleLine(const TWCHAR *a_wszText, TINT a_iTextLength, TFLOAT a_fX, TFLOAT a_fY, TINT a_iColour,
                                   TFLOAT a_fScale, CharCallback a_fnCallback)
{
    TFLOAT fOffsetX = 0.0f;
    TFLOAT fOffsetY = 0.0f;
    TUnk7F2AE894 *pRenderer = GetRenderer();
    TFLOAT fX = a_fX;
    pRenderer->SetMaterial(m_pMaterial);
    pRenderer->Unk11(a_iColour);
    TFLOAT fXToUV = 1.0f / pRenderer->GetWidth(m_pMaterial);
    TFLOAT fYToUV = 1.0f / pRenderer->GetHeight(m_pMaterial);
    const TWCHAR *pChar = a_wszText;
    for (TINT i = 0; i < a_iTextLength; i++, pChar++) {
        T2GUIFontDef *pDef = m_pFontDef;
        TUINT uiChar = *pChar;
        if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
            TINT iIndex = pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter];
            if (iIndex >= 0) {
                T2GUIFontDefCharacterData *pData = &pDef->m_pCharactersData[iIndex];
                fX += pData->m_iLeftPadding * a_fScale;
                if (pData->m_uiCharWidth != 0 && pData->m_uiCharHeight != 0) {
                    TFLOAT fU0 = pData->m_uiPosX * fXToUV;
                    TFLOAT fV0 = pData->m_uiPosY * fYToUV;
                    TFLOAT fU1 = (pData->m_uiPosX + pData->m_uiCharWidth + 1) * fXToUV;
                    TFLOAT fV1 = (pData->m_uiPosY + pData->m_uiCharHeight + 1) * fYToUV;
                    TFLOAT fTop = (pDef->m_uiLineHeight - pData->m_uiCharHeight + pData->m_iYOffset) * a_fScale + a_fY;
                    TFLOAT fRight = (pData->m_uiCharWidth + 1) * a_fScale + fX;
                    TFLOAT fBottom = (pData->m_uiCharHeight + 1) * a_fScale + fTop;
                    if (a_fnCallback)
                        a_fnCallback(i, &fOffsetX, &fOffsetY);
                    TVector2 vecMin;
                    TVector2 vecMax;
                    TVector2 vecUV0;
                    TVector2 vecUV1;
                    vecMin.Set(fX + fOffsetX, fTop + fOffsetY);
                    vecUV0.Set(fU0, fV0);
                    vecMax.Set(fRight + fOffsetX, fBottom + fOffsetY);
                    vecUV1.Set(fU1, fV1);
                    pRenderer->RenderRectangle(vecMin, vecMax, vecUV0, vecUV1);
                }
                fX += (pData->m_uiCharWidth + pData->m_iRightPadding + m_pFontDef->m_iLetterSpacing) * a_fScale;
            }
        }
    }
}

static TSTRIPPED TFLOAT T2GUIFont_StrippedB(TINT a_iValue, TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return (TFLOAT)a_iValue - 1.0f;
    return a_fValue;
}

TFLOAT T2GUIFont::GetTextWidth(const TWCHAR *a_wszText, TINT a_iTextLength, TFLOAT a_fScale)
{
    TINT iWidth = 0;
    for (TINT i = 0; i < a_iTextLength; i++, a_wszText++) {
        T2GUIFontDef *pDef = m_pFontDef;
        TUINT uiChar = *a_wszText;
        if (uiChar >= pDef->m_uiMinCharacter && uiChar <= pDef->m_uiMaxCharacter) {
            TINT iIndex = pDef->m_pCharactersMap[uiChar - pDef->m_uiMinCharacter];
            if (iIndex >= 0) {
                T2GUIFontDefCharacterData *pData = &pDef->m_pCharactersData[iIndex];
                iWidth += pData->m_iLeftPadding + pData->m_uiCharWidth + pData->m_iRightPadding + pDef->m_iLetterSpacing;
            }
        }
    }
    return (TFLOAT)iWidth * a_fScale;
}

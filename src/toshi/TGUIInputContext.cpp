// Unit 0x7F26245C-0x7F2631C8 (was game/Unk7F26245C.cpp): Toshi's GUI input
// context, with the font text-layout functions emitted in the same object.

#include <new>

#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGUIInputContext.h"
#include "toshi/TGUIFormattedText.h"
#include "toshi/TGUIFont.h"
#include "toshi/TString16.h"
#include "toshi/TPString16.h"
#include "toshi/TRef.h"
#include "toshi/TStringManager.h"
#include "toshi/TUnk7F26245C.h"

TDEFINE_CLASS_NORUNTIME(TGUIInputContext, TObject, 0x10000, 1);

// ---- Functions of the 0x14-byte listener object (FMOD) ----

TUnk7F26245C::TUnk7F26245C()
{
    m_pUnk00 = TNULL;
    m_pUnk04 = TNULL;
}

TUnk7F26245C::~TUnk7F26245C() {}

TINT TUnk7F26245C::Unk7F2624F8() { return 0; }

TBOOL TUnk7F26245C::Unk7F262500(const TUnk7F26245C &a_rOther)
{
    m_pUnk00 = a_rOther.m_pUnk00;
    m_pUnk04 = a_rOther.m_pUnk04;
    return TTRUE;
}

TINT TUnk7F26245C::Unk7F26251C() { return 0; }

TINT TUnk7F26245C::Unk7F262524() { return 0; }

TUnk7F263134::~TUnk7F263134() {}

// ---- TGUIInputContext ----

void *TGUIInputContext::Unk7F26252C() { return &m_oCommands.m_oRoot.m_pNext; }

TGUIInputContext::TGUIInputContext() : m_aInputMappings(10, 0)
{
    m_pScreen = TNULL;
    m_oCommands.m_oRoot.m_pList = TNULL;
    m_oCommands.m_oRoot.m_pNext = (ContextCommandInfo *)&m_oCommands.m_oRoot;
    m_oCommands.m_oRoot.m_pPrev = (ContextCommandInfo *)&m_oCommands.m_oRoot;
    m_oCommands.m_iCount = 0;
}

TGUIInputContext::~TGUIInputContext()
{
    if (m_aInputMappings.m_pData)
        delete[] m_aInputMappings.m_pData;

    while (!m_oCommands.IsEmpty())
        m_oCommands.DeleteHead();
}

void TGUIInputContext::SetScreen(TGUIScreen *a_pScreen) { m_pScreen = a_pScreen; }

void TGUIInputContext::UpdateStatusDisplay()
{
    TGUIScreen *pScreen = m_pScreen;
    if (!pScreen)
        return;

    TGUIWidget *pWidget = pScreen->m_pFocusedWidget;
    if (!pWidget)
        return;

    TGUIActionMap *pActionMap = TGUIManager::GetSingleton()->m_pActionMap;
    TGUIWidgetInfo *pInfo = (TGUIWidgetInfo *)pWidget->GetWidgetInfo();
    TUINT uiActions = pInfo->m_uiActions;

    TNodeList<ContextCommandInfo>::Iterator it = m_oCommands.Begin();
    TNodeList<ContextCommandInfo>::Iterator itEnd = m_oCommands.End();
    for (; it != itEnd; it++) {
        ContextCommandInfo *pCommand = it;
        TINT iCommandActions = pActionMap->FindMapping(pCommand->m_iCommand);
        if (uiActions & iCommandActions) {
            const TWCHAR *wszLabel = pActionMap->GetActionLabel(iCommandActions);
            SetContextCommand(*pCommand, 0, wszLabel);
        }

        TGUIWidgetAction *pAction = pWidget->m_pActionListHead;
        while ((void *)pAction != (void *)&pWidget->m_pActionListHead) {
            if (pAction->m_iDoodad == pCommand->m_iCommand && pAction->m_bEnabled) {
                SetContextCommand(*pCommand, pAction->m_iCommand, pAction->m_pLabel);
                break;
            }
            pAction = (TGUIWidgetAction *)pAction->m_pNext;
        }
    }
}

inline void TGUIInputContext::FireWidgetAction(TGUIWidget *a_pWidget, TGUIWidgetAction *a_pAction) {}

inline void TGUIInputContext::Unknown_0x1C() {}

// ---- TGUIFont ----

TUINT8 TGUIFont::GetFontHeight() const { return m_poData->m_uiFontHeight; }

TINT TGUIFont::GetSpacing() const { return m_poData->m_iSpacing; }

TINT TGUIFont::GetLineSpacing() const { return m_poData->m_iLineSpacing; }

TGUIFontGlyph *TGUIFont::GetGlyph(TUINT16 a_uiCharacter) const
{
    if (IsCharacterDefined(a_uiCharacter)) {
        TGUIFontData *pData = m_poData;
        return &pData->m_pGlyphs[pData->m_piGlyphIndices[a_uiCharacter - pData->m_uiMinCharacter]];
    }
    return TNULL;
}

void TGUIFont::GetCharacterDimensions(TUINT16 a_uiCharacter, TINT &a_rWidth, TINT &a_rHeight) const
{
    TGUIFontGlyph *pGlyph = GetGlyph(a_uiCharacter);
    if (pGlyph) {
        a_rWidth = (TINT)pGlyph->m_uiWidth + (TINT)pGlyph->m_iKerningLeft + (TINT)pGlyph->m_iKerningRight;
        a_rHeight = (TINT)pGlyph->m_uiHeight;
    }
    else {
        a_rWidth = 0;
        a_rHeight = 0;
    }
}

TBOOL TGUIFont::IsCharacterDefined(TUINT16 a_uiCharacter) const
{
    TGUIFontData *pData = m_poData;
    if (a_uiCharacter < pData->m_uiMinCharacter || a_uiCharacter > pData->m_uiMaxCharacter)
        return TFALSE;
    return pData->m_piGlyphIndices[a_uiCharacter - pData->m_uiMinCharacter] >= 0;
}

void TGUIFont::GetStringDimensions(const TWCHAR *a_wszString, TINT &a_rWidth, TINT &a_rHeight, TINT a_iCount) const
{
    a_rWidth = 0;
    a_rHeight = GetFontHeight();
    if (a_iCount == -1)
        a_iCount = TStringManager::String16Length(a_wszString);

    const TWCHAR *pwszChar = a_wszString;
    TINT iWidth;
    TINT iHeight;
    while (a_iCount > 0) {
        iWidth = 0;
        iHeight = 0;
        GetCharacterDimensions((TUINT16)(TINT16)*pwszChar, iWidth, iHeight);
        pwszChar++;
        a_rWidth += iWidth + GetSpacing();
        a_iCount--;
    }
}

void TGUIFont::BreakString(const TString16 &a_rString, TGUIFormattedText *a_pText, TGUIAlignment a_eAlignment,
                           const TGUIColour &a_rcColour, TINT &a_rWidth, TINT &a_rHeight, TINT a_iMaxWidth,
                           TINT a_iMaxHeight) const
{
    BreakStringEuropean(a_rString, a_pText, a_eAlignment, a_rcColour, a_rWidth, a_rHeight, a_iMaxWidth, a_iMaxHeight);
}

static inline void AddLineSegment(TGUIFormattedText *a_pText, TPString16Pool *a_pPool,
                                  const TString16 &a_rString, TINT a_iFirst, TINT a_iCount,
                                  TINT a_iWidth, TINT a_iHeight, const TGUIColour &a_rcColour,
                                  const TGUIFont *a_pFont, TGUIAlignment a_eAlignment)
{
    TGUIFormattedText::Segment *pSegment = (TGUIFormattedText::Segment *)TMalloc(0x20, TNULL, TNULL, -1);
    TString16 strMid = a_rString.Mid(a_iFirst, a_iCount);
    TPString16 strText = TPString16::Create(a_pPool, strMid);
    pSegment->m_uiWidth = (TUINT16)a_iWidth;
    pSegment->m_uiHeight = (TUINT16)a_iHeight;
    pSegment->m_pNext = pSegment;
    pSegment->m_pPrev = pSegment;
    pSegment->m_pList = TNULL;
    pSegment->m_oColour = a_rcColour;
    pSegment->m_pFont = a_pFont;
    TRef<TPooledString16> oText(strText.m_pPtr);
    pSegment->m_strText.m_pPtr = (TPooledString16View *)(TPooledString16 *)oText;
    pSegment->m_pList = (TNodeList<TGUIFormattedText::Segment> *)a_pText;
    pSegment->m_eAlignment = a_eAlignment;
    a_pText->InsertTail(pSegment);
}

void TGUIFont::BreakStringEuropean(const TString16 &a_rString, TGUIFormattedText *a_pText, TGUIAlignment a_eAlignment,
                                   const TGUIColour &a_rcColour, TINT &a_rWidth, TINT &a_rHeight, TINT a_iMaxWidth,
                                   TINT a_iMaxHeight) const
{
    const TWCHAR *wszString = a_rString.GetString();
    const TINT iLength = a_rString.Length();

    TINT iLineHeight = GetFontHeight();
    TINT iLineStart = 0;
    TINT iLineWidth = 0;
    TINT iMaxWidth = 0;
    TINT iTotalHeight = 0;
    TINT iPos = 0;

    TGUIFontGlyph *pSpaceGlyph = GetGlyph(0x20);
    const TINT iSpaceWidth = pSpaceGlyph->m_uiWidth + GetSpacing() + pSpaceGlyph->m_iKerningLeft + pSpaceGlyph->m_iKerningRight;
    TPString16Pool *pPool = TUnk80196050::GetTPString16Pool();

    if (iLength > 0) {
        do {
            TINT iNumSpaces = 0;
            while (((wszString[iPos] >= 9 && wszString[iPos] <= 0xD) || wszString[iPos] == 0x20) &&
                   wszString[iPos] != 0xA && iPos != iLength) {
                iNumSpaces++;
                iPos++;
            }

            const TINT iWordStart = iPos;
            TINT iWordChars = 0;
            TINT iWordWidth = 0;
            TWCHAR wcChar;
            while (TTRUE) {
                wcChar = wszString[iPos];
                if (((wcChar >= 9 && wcChar <= 0xD) || wcChar == 0x20) || iPos == iLength)
                    break;

                TINT iCharWidth = 0;
                TINT iCharHeight = 0;
                GetCharacterDimensions(wcChar, iCharWidth, iCharHeight);
                iWordChars++;
                iWordWidth += GetSpacing() + iCharWidth;
                iPos++;
            }

            TINT iNewLineWidth = iWordWidth + iLineWidth + iNumSpaces * iSpaceWidth;

            if (iLineWidth > 0 && iNewLineWidth > a_iMaxWidth && a_iMaxWidth >= 0) {
                if (a_pText && a_iMaxWidth != 0) {
                    AddLineSegment(a_pText, pPool, a_rString, iLineStart, iWordStart - iLineStart - iNumSpaces, iLineWidth, iLineHeight,
                                      a_rcColour, this, a_eAlignment);
                }

                iTotalHeight += iLineHeight;
                if (iLineWidth > iMaxWidth)
                    iMaxWidth = iLineWidth;
                iLineHeight = GetFontHeight();
                iLineWidth = iWordWidth;
                iLineStart = iWordStart;
                continue;
            }

            if (wcChar == 0xA) {
                const TINT iEnd = iWordStart + iWordChars;
                iLineWidth += iWordWidth + iNumSpaces * iSpaceWidth;
                if (a_pText) {
                    AddLineSegment(a_pText, pPool, a_rString, iLineStart, iEnd - iLineStart, iLineWidth, iLineHeight,
                                      a_rcColour, this, a_eAlignment);
                }

                iTotalHeight += iLineHeight;
                if (iLineWidth > iMaxWidth)
                    iMaxWidth = iLineWidth;
                iPos++;
                iLineHeight = GetFontHeight();
                iLineWidth = 0;
                iLineStart = iEnd;
            }
            else {
                iLineWidth += iWordWidth + iNumSpaces * iSpaceWidth;
            }
        } while (iPos < iLength);
    }

    if (iLineStart < iPos) {
        if (a_pText) {
            AddLineSegment(a_pText, pPool, a_rString, iLineStart, iPos - iLineStart, iLineWidth, iLineHeight,
                              a_rcColour, this, a_eAlignment);
        }

        iTotalHeight += iLineHeight;
        if (iLineWidth > iMaxWidth)
            iMaxWidth = iLineWidth;
    }

    a_rWidth = iMaxWidth;
    a_rHeight = iTotalHeight;
}

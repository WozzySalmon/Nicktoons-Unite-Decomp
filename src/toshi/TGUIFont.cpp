// Unit 0x7F26245C-0x7F262DB4: Toshi's GUI font text layout (TGUIFont) and the small TUnk7F26245C listener, split from toshi/TGUIInputContext.cpp.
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
#include "toshi/TMath.h"
#include "toshi/TUnk7F26245C.h"

// Stand-in for a function the original linker removed (a character's
// printable form): its format strings stay in .rodata after "bad_alloc".
static TSTRIPPED const TCHAR *TGUIFont_StrippedCharFormat(TINT a_iKind)
{
    if (a_iKind == 0)
        return "%c";
    if (a_iKind == 1)
        return "U+%04x";
    return "%x";
}

// The text is assigned in the body: the pointer is cleared first, then set
// and counted if it differs.
inline TGUIFormattedTextSegment::TGUIFormattedTextSegment(TUINT16 a_uiWidth, TUINT16 a_uiHeight,
                                                          const TGUIColour &a_rcColour, const TGUIFont *a_pFont,
                                                          const TPString16 &a_rcText, TGUIAlignment a_eAlignment)
    : m_uiWidth(a_uiWidth), m_uiHeight(a_uiHeight), m_oColour(a_rcColour), m_pFont(a_pFont)
{
    m_strText.m_pPtr = TNULL;
    if (m_strText.m_pPtr != a_rcText.m_pPtr) {
        m_strText.m_pPtr = a_rcText.m_pPtr;
        if (m_strText.m_pPtr)
            m_strText.m_pPtr->m_iRefCount++;
    }
    m_eAlignment = a_eAlignment;
}

// ---- Functions of the 0x14-byte listener object (FMOD) ----

TUnk7F26245C::TUnk7F26245C()
    : m_pUnk00(TNULL), m_pUnk04(TNULL)
{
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

// ---- TGUIInputContext ----

void *TGUIInputContext::Unk7F26252C() { return &m_oCommands.m_oRoot.m_pNext; }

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

void TGUIFont::GetStringDimensions(const TWCHAR *a_wszString, TINT &a_rWidth, TINT &a_rHeight, TINT a_iCount) const
{
    a_rWidth = 0;
    a_rHeight = GetFontHeight();
    if (a_iCount == -1)
        a_iCount = TStringManager::String16Length(a_wszString);

    for (TINT i = 0; i < a_iCount; i++) {
        TINT iChar = a_wszString[i];
        TINT iWidth = 0;
        TINT iHeight = 0;
        GetCharacterDimensions(iChar, iWidth, iHeight);
        a_rWidth += iWidth + GetSpacing();
    }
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

void TGUIFont::BreakString(const TString16 &a_rString, TGUIFormattedText *a_pText, TGUIAlignment a_eAlignment,
                           const TGUIColour &a_rcColour, TINT &a_rWidth, TINT &a_rHeight, TINT a_iMaxWidth,
                           TINT a_iMaxHeight) const
{
    BreakStringEuropean(a_rString, a_pText, a_eAlignment, a_rcColour, a_rWidth, a_rHeight, a_iMaxWidth, a_iMaxHeight);
}

void TGUIFont::BreakStringEuropean(const TString16 &a_rString, TGUIFormattedText *a_pText, TGUIAlignment a_eAlignment,
                                   const TGUIColour &a_rcColour, TINT &a_rWidth, TINT &a_rHeight, TINT a_iMaxWidth,
                                   TINT a_iMaxHeight) const
{
    TINT iLineStart = 0;
    TINT iLineHeight = GetFontHeight();
    TINT iPos = 0;
    TINT iLineWidth = 0;
    TINT iMaxWidth = 0;
    TINT iTotalHeight = 0;

    TGUIFontGlyph *pSpaceGlyph = GetGlyph(' ');
    TUINT8 uiSpaceWidth = pSpaceGlyph->m_uiWidth;
    TINT iSpaceWidth = uiSpaceWidth + GetSpacing() + pSpaceGlyph->m_iKerningLeft + pSpaceGlyph->m_iKerningRight;
    TPString16Pool *pPool = TUnk80196050::GetTPString16Pool();

    if (a_rString.Length() > 0) {
        do {
            // The spaces before the word: iswspace's, the C locale's below
            // 0x100.
            TWCHAR wcChar;
            TINT iNumSpaces = 0;
            while (TTRUE) {
                wcChar = a_rString[iPos];
                TUINT8 uiSpace = (TUINT8)wcChar;
                if (((uiSpace >= 9 && uiSpace <= 0xD) || uiSpace == ' ') && !(wcChar & 0xFF00) &&
                    wcChar != L'\n' && iPos != a_rString.Length()) {
                    iNumSpaces++;
                    iPos++;
                } else
                    break;
            }

            // The word.
            TINT iWordStart = iPos;
            TINT iWordChars = 0;
            TINT iWordWidth = 0;
            TINT iSpacesWidth = iNumSpaces * iSpaceWidth;
            while (TTRUE) {
                wcChar = a_rString[iPos];
                TUINT8 uiChar = (TUINT8)wcChar;
                if ((((uiChar >= 9 && uiChar <= 0xD) || uiChar == ' ') && !(wcChar & 0xFF00)) ||
                    wcChar == L'\n' || iPos == a_rString.Length())
                    break;
                TINT iCharWidth = 0;
                TINT iCharHeight = 0;
                iWordChars++;
                GetCharacterDimensions(wcChar, iCharWidth, iCharHeight);
                iPos++;
                iWordWidth += iCharWidth + GetSpacing();
            }

            if (iLineWidth > 0 && iWordWidth + iLineWidth + iSpacesWidth > a_iMaxWidth && a_iMaxWidth >= 0) {
                // The word starts a new line.
                if (a_pText)
                    a_pText->InsertTail(*new TGUIFormattedText::Segment(
                        (TUINT16)iLineWidth, (TUINT16)iLineHeight, a_rcColour, this,
                        TPString16::Create(pPool, a_rString.Mid(iLineStart, iWordStart - iLineStart - iNumSpaces)),
                        a_eAlignment));
                iTotalHeight += iLineHeight + m_poData->m_iLineSpacing;
                iMaxWidth = TMath::Max(iMaxWidth, iLineWidth);
                iLineStart = iWordStart;
                iLineHeight = GetFontHeight();
                iLineWidth = iWordWidth;
                continue;
            }

            if (wcChar == L'\n') {
                iLineWidth += iSpacesWidth + iWordWidth;
                TINT iEnd = iWordStart + iWordChars;
                if (a_pText)
                    a_pText->InsertTail(*new TGUIFormattedText::Segment(
                        (TUINT16)iLineWidth, (TUINT16)iLineHeight, a_rcColour, this,
                        TPString16::Create(pPool, a_rString.Mid(iLineStart, iEnd - iLineStart)), a_eAlignment));
                iTotalHeight += iLineHeight + m_poData->m_iLineSpacing;
                iMaxWidth = TMath::Max(iLineWidth, iMaxWidth);
                iLineStart = iEnd;
                iPos++;
                iLineHeight = GetFontHeight();
                iLineWidth = 0;
            } else {
                iLineWidth += iSpacesWidth + iWordWidth;
            }
        } while (iPos < a_rString.Length());
    }

    // The last line.
    if (iLineStart < iPos) {
        if (a_pText)
            a_pText->InsertTail(*new TGUIFormattedText::Segment(
                (TUINT16)iLineWidth, (TUINT16)iLineHeight, a_rcColour, this,
                TPString16::Create(pPool, a_rString.Mid(iLineStart, iPos - iLineStart)), a_eAlignment));
        iTotalHeight += iLineHeight;
        iMaxWidth = TMath::Max(iLineWidth, iMaxWidth);
    }

    a_rWidth = iMaxWidth;
    a_rHeight = iTotalHeight;
}

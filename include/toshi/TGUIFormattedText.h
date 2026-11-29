#ifndef TOSHI_TGUIFORMATTEDTEXT_H
#define TOSHI_TGUIFORMATTEDTEXT_H

#include "toshi/TGUIAlignment.h"
#include "toshi/TGUIColour.h"
#include "toshi/Defines.h"
#include "toshi/TNodeList.h"

class TGUIFont;

// Minimal views of Toshi's pooled wide string (toshi/TPString16.h). That
// header defines an inline Create(TPString16Pool *, TINT) with a L"%d"
// literal: including it puts the literal in every unit's .rodata, which this
// unit's .rodata does not have (see AApplication.cpp's TPooledString16).
struct TString16View {
    TWCHAR *m_pBuffer; // 0x0
    TUINT8 m_aUnk[0x8];
};

struct TPooledString16View {
    TUINT8 m_aUnk[0x8];        // reference count and allocator
    TString16View m_oString;   // 0x8
};

extern const TString16View g_sEmptyString16 __asm__("_10TPString16.ms_sEmpty");

class TPooledString16Ptr {
public:
    const TWCHAR *GetString() const
    {
        const TString16View *pString = m_pPtr ? &m_pPtr->m_oString : &g_sEmptyString16;
        return pString->m_pBuffer;
    }

    TPooledString16View *m_pPtr;
};

// A text broken into lines: one segment per line, with its size, colour,
// font, pooled wide string and alignment. The layout and the use of the
// segments are as in OpenBarnyard's TGUIFormattedText.h.
class TGUIFormattedTextSegment : public TNodeList<TGUIFormattedTextSegment>::TNode {
public:
    TUINT16 m_uiWidth;          // 0xC
    TUINT16 m_uiHeight;         // 0xE
    TGUIColour m_oColour;       // 0x10
    const TGUIFont *m_pFont;    // 0x14
    TPooledString16Ptr m_strText; // 0x18
    TGUIAlignment m_eAlignment; // 0x1C
};

class TGUIFormattedText : public TNodeList<TGUIFormattedTextSegment> {
public:
    typedef TGUIFormattedTextSegment Segment;
};

#endif

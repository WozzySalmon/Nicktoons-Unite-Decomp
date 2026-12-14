#ifndef TOSHI_TGUIFORMATTEDTEXT_H
#define TOSHI_TGUIFORMATTEDTEXT_H

#include "toshi/TGUIAlignment.h"
#include "toshi/TGUIColour.h"
#include "toshi/Defines.h"
#include "toshi/TNodeList.h"
#include "toshi/TPooledString16.h"

class TGUIFont;
class TPString16;

// TPString16::ms_sEmpty, declared here without toshi/TPString16.h.
extern const TString16 g_sEmptyString16 __asm__("_10TPString16.ms_sEmpty");

class TPooledString16Ptr {
public:
    const TWCHAR *GetString() const
    {
        const TString16 *pString = m_pPtr ? &m_pPtr->m_oString : &g_sEmptyString16;
        return pString->m_pBuffer;
    }

    void Release()
    {
        if (m_pPtr) {
            if (m_pPtr->DecRefCount() == 0)
                m_pPtr->Delete();
            m_pPtr = TNULL;
        }
    }

    TPooledString16 *m_pPtr;
};

// A text broken into lines: one segment per line, with its size, colour,
// font, pooled wide string and alignment. The layout and the use of the
// segments are as in OpenBarnyard's TGUIFormattedText.h.
class TGUIFormattedTextSegment : public TNodeList<TGUIFormattedTextSegment>::TNode {
public:
    // OpenBarnyard's; the text is a pooled string here. Defined inline in
    // src/toshi/TGUIFont.cpp, its only user.
    TGUIFormattedTextSegment(TUINT16 a_uiWidth, TUINT16 a_uiHeight, const TGUIColour &a_rcColour,
                             const TGUIFont *a_pFont, const TPString16 &a_rcText, TGUIAlignment a_eAlignment);

    TUINT16 m_uiWidth;          // 0xC
    TUINT16 m_uiHeight;         // 0xE
    TGUIColour m_oColour;       // 0x10
    const TGUIFont *m_pFont;    // 0x14
    TPooledString16Ptr m_strText; // 0x18
    TGUIAlignment m_eAlignment; // 0x1C

    ~TGUIFormattedTextSegment() { m_strText.Release(); }
};

class TGUIFormattedText : public TNodeList<TGUIFormattedTextSegment> {
public:
    typedef TGUIFormattedTextSegment Segment;

    TGUIFormattedText(TBOOL a_bTemporaryString = TFALSE)
        : m_bTemporaryString(a_bTemporaryString)
    {
    }

    ~TGUIFormattedText() {}

    TBOOL m_bTemporaryString; // 0x10

    void Unk7F280BB4(TINT a_iFlag);
};

#endif

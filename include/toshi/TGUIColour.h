#ifndef TOSHI_TGUICOLOUR_H
#define TOSHI_TGUICOLOUR_H

#include "toshi/Defines.h"

// The GUI's packed 32-bit colour (four bytes), as in OpenBarnyard's
// TGUIColour.h. DrawFormattedText passes a reference to it to DrawLabel,
// so only the layout is needed here.
class TGUIColour {
public:
    // OpenBarnyard's default colour: opaque white.
    TGUIColour()
        : m_uiAlpha(255), m_uiRed(255), m_uiGreen(255), m_uiBlue(255)
    {
    }
    // OpenBarnyard's TGUIColour(red, green, blue, alpha).
    TGUIColour(TUINT8 a_uiRed, TUINT8 a_uiGreen, TUINT8 a_uiBlue, TUINT8 a_uiAlpha)
        : m_uiAlpha(a_uiAlpha), m_uiRed(a_uiRed), m_uiGreen(a_uiGreen), m_uiBlue(a_uiBlue)
    {
    }

    // The tag of a packed colour's order (OpenBarnyard's TGUIColour.h).
    enum FormatARGB {
        ARGB
    };

    // OpenBarnyard's: the bytes are copied red, green, blue, then alpha.
    TGUIColour(const TGUIColour &a_rcOther)
        : m_uiAlpha(a_rcOther.m_uiAlpha), m_uiRed(a_rcOther.m_uiRed), m_uiGreen(a_rcOther.m_uiGreen), m_uiBlue(a_rcOther.m_uiBlue)
    {
    }
    TGUIColour &operator=(const TGUIColour &a_rcOther)
    {
        m_uiRed = a_rcOther.m_uiRed;
        m_uiGreen = a_rcOther.m_uiGreen;
        m_uiBlue = a_rcOther.m_uiBlue;
        m_uiAlpha = a_rcOther.m_uiAlpha;
        return *this;
    }
    // Modulates by a_rcOther (OpenBarnyard's; the game has no copy of it).
    TGUIColour &operator*=(const TGUIColour &a_rcOther)
    {
        m_uiAlpha = TUINT8((m_uiAlpha * a_rcOther.m_uiAlpha) >> 8);
        m_uiRed = TUINT8((m_uiRed * a_rcOther.m_uiRed) >> 8);
        m_uiGreen = TUINT8((m_uiGreen * a_rcOther.m_uiGreen) >> 8);
        m_uiBlue = TUINT8((m_uiBlue * a_rcOther.m_uiBlue) >> 8);
        return *this;
    }
    // A colour packed as 0xAARRGGBB.
    TGUIColour(TUINT a_uiColour, FormatARGB)
        : m_uiAlpha(a_uiColour >> 24), m_uiRed(a_uiColour >> 16), m_uiGreen(a_uiColour >> 8), m_uiBlue(a_uiColour)
    {
    }

    // The 4 bytes as they are in memory (OpenBarnyard's GetPacked).
    TUINT32 GetPacked() const { return *reinterpret_cast<const TUINT32 *>(this); }
    TBOOL operator==(const TGUIColour &a_rcOther) const { return GetPacked() == a_rcOther.GetPacked(); }
    TBOOL operator!=(const TGUIColour &a_rcOther) const { return GetPacked() != a_rcOther.GetPacked(); }

    TUINT GetARGB() const { return (m_uiAlpha << 24) | (m_uiRed << 16) | (m_uiGreen << 8) | m_uiBlue; }
    TUINT8 GetAlpha() const { return m_uiAlpha; }
    TUINT8 GetRed() const { return m_uiRed; }
    TUINT8 GetGreen() const { return m_uiGreen; }
    TUINT8 GetBlue() const { return m_uiBlue; }

    // OpenBarnyard's Get: the four bytes as 0 to 1 floats. The scale is
    // written in each line (not as a local const): the original pools the
    // int-to-float constant before 1/255 (ABarHudElement::UpdateFadeOut).
    void Get(TFLOAT &a_rfAlpha, TFLOAT &a_rfRed, TFLOAT &a_rfGreen, TFLOAT &a_rfBlue) const
    {
        a_rfAlpha = (TUINT)m_uiAlpha * (1.0f / 255.0f);
        a_rfRed = (TUINT)m_uiRed * (1.0f / 255.0f);
        a_rfGreen = (TUINT)m_uiGreen * (1.0f / 255.0f);
        a_rfBlue = (TUINT)m_uiBlue * (1.0f / 255.0f);
    }

    TUINT8 m_uiAlpha; // 0x0
    TUINT8 m_uiRed;   // 0x1
    TUINT8 m_uiGreen; // 0x2
    TUINT8 m_uiBlue;  // 0x3
};

#endif

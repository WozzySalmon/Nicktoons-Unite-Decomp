#ifndef TOSHI_TGUIRectangle_H
#define TOSHI_TGUIRectangle_H

#include "toshi/Defines.h"

// An integer rectangle of the GUI (0x10 bytes), as in OpenBarnyard's
// TGUIRectangle.h. The clip stack holds 32 of them.
class TGUIRectangle {
public:
    TGUIRectangle() : m_iX(0), m_iY(0), m_iWidth(0), m_iHeight(0) {}
    TGUIRectangle(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight)
        : m_iX(a_iX), m_iY(a_iY), m_iWidth(a_iWidth), m_iHeight(a_iHeight)
    {
    }

    TGUIRectangle &operator=(const TGUIRectangle &a_rcOther)
    {
        m_iX = a_rcOther.m_iX;
        m_iY = a_rcOther.m_iY;
        m_iWidth = a_rcOther.m_iWidth;
        m_iHeight = a_rcOther.m_iHeight;
        return *this;
    }

    void Set(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight)
    {
        m_iX = a_iX;
        m_iY = a_iY;
        m_iWidth = a_iWidth;
        m_iHeight = a_iHeight;
    }

    TINT GetRight() const { return m_iX + m_iWidth; }
    TINT GetBottom() const { return m_iY + m_iHeight; }

    TINT m_iX;      // 0x0
    TINT m_iY;      // 0x4
    TINT m_iWidth;  // 0x8
    TINT m_iHeight; // 0xC
};

#endif

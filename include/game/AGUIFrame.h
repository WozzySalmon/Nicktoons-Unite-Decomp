#ifndef GAME_AGUIFRAME_H
#define GAME_AGUIFRAME_H

#include "game/T2GUIElement.h"
#include "toshi/T2Array.h"

// A picture GUI element (0xB4 bytes: new AGUIFrame::AGUIFrame). A glow made of two
// pictures (0x90 and 0x94) and eight icons (0x50), with a child element
// (0x9C) that holds the position. The code is in game/AGUIMessagePrompt.cpp.
class T2GUIPolygon;
class T2GUITextureSection;

// The look of a AGUIFrame (its constructor's a_ppNames): the texture
// section names of the frame's four edges and four corners, the cells of
// its 3x3 grid they go in (each icon's anchor), and the offsets of the
// vertical side pieces (0x40), the horizontal ones (0x44) and the glow's
// border (0x48).
struct AGUIFrameStyle {
    const TCHAR *m_apszNames[8];  // 0x00
    TINT m_aiCells[8];            // 0x20
    TFLOAT m_fInsetX;              // 0x40
    TFLOAT m_fInsetY;              // 0x44
    TFLOAT m_fBorder;             // 0x48
};

class AGUIFrame : public T2GUIElement {
public:
    AGUIFrame(TINT a_iIconColour, TINT a_iGlowColour, TINT a_iBorderShift, TINT a_iFillsParent,
                 const TCHAR **a_ppNames);
    virtual ~AGUIFrame();
    virtual void Render();

    // Set the picture's two colours (0xRRGGBBAA).
    void SetColourA(TUINT32 a_uiColour);
    void SetColourB(TUINT32 a_uiColour);
    void GetMinimumSize(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    // Place icon a_iIcon: a side piece (AGUIFrame::PlaceHorizontalPiece horizontal, AGUIFrame::PlaceVerticalPiece
    // vertical) between the pieces a_iIconB and a_iIconC.
    void PlaceHorizontalPiece(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk, TFLOAT a_fPos);
    void PlaceVerticalPiece(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk, TFLOAT a_fPos);
    // Place corner icon a_iIcon: flips its quad on x and y, then swaps its
    // texture coordinates left/right and top/bottom.
    void PlaceCorner(TINT a_iIcon, TINT a_iFlipX, TINT a_iFlipY, TINT a_iSwapU, TINT a_iSwapV, TINT a_iShift);
    void HideText();
    // Set the alpha of the glow's two pictures.
    void SetGlowAlpha(TFLOAT a_fAlpha);
    void SetTextAlpha(TFLOAT a_fAlpha);
    // Shows or hides every part of the picture.
    void SetShown(TINT a_iShown);

    TUINT8 m_aUnk4C[0x4];
    T2Array<T2GUIPolygon *, 8> m_apIcon;  // 0x50
    T2Array<T2GUITextureSection *, 8> m_apEntry; // 0x70
    T2GUIPolygon *m_pGlow;      // 0x90: the glow
    T2GUIPolygon *m_pBackground;      // 0x94
    TINT m_iBorderShift;               // 0x98
    T2GUIElement *m_pContent; // 0x9C: this picture's children
    TINT m_iFillsParent;
    // The callers pass the style as its name table (g_apszFrameStyle).
    const AGUIFrameStyle *GetStyle() const TSTRIPPED;

    const TCHAR **m_ppStyle;     // 0xA4: the style
    TFLOAT m_fBorderScale;           // 0xA8
    TINT m_iShown;
    TINT m_iKeepsWidth;
};

inline const AGUIFrameStyle *AGUIFrame::GetStyle() const
{
    return reinterpret_cast<const AGUIFrameStyle *>(m_ppStyle);
}

#endif

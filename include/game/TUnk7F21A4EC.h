#ifndef GAME_TUNK7F21A4EC_H
#define GAME_TUNK7F21A4EC_H

#include "game/T2GUIElement.h"
#include "toshi/T2Array.h"

// A picture GUI element (0xB4 bytes: new fn_7F21A4EC). A glow made of two
// pictures (0x90 and 0x94) and eight icons (0x50), with a child element
// (0x9C) that holds the position. The code is in game/Unk7F21863C.cpp.
class T2GUIPolygon;
class T2GUITextureSection;

// The look of a TUnk7F21A4EC (its constructor's a_ppNames): the texture
// section names of the frame's four edges and four corners, the cells of
// its 3x3 grid they go in (each icon's anchor), and the offsets of the
// vertical side pieces (0x40), the horizontal ones (0x44) and the glow's
// border (0x48).
struct TUnk7F21A4ECStyle {
    const TCHAR *m_apszNames[8];  // 0x00
    TINT m_aiCells[8];            // 0x20
    TFLOAT m_fUnk40;              // 0x40
    TFLOAT m_fUnk44;              // 0x44
    TFLOAT m_fBorder;             // 0x48
};

class TUnk7F21A4EC : public T2GUIElement {
public:
    TUnk7F21A4EC(TINT a_iIconColour, TINT a_iGlowColour, TINT a_iUnk98, TINT a_iUnkA0,
                 const TCHAR **a_ppNames) __asm__("fn_7F21A4EC");
    virtual ~TUnk7F21A4EC();
    virtual void Render();

    // Set the picture's two colours (0xRRGGBBAA).
    void SetColourA(TUINT32 a_uiColour);
    void SetColourB(TUINT32 a_uiColour);
    void GetMinimumSize(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    // Place icon a_iIcon: a side piece (fn_7F21A918 horizontal, fn_7F21AAD4
    // vertical) between the pieces a_iIconB and a_iIconC.
    void PlaceHorizontalPiece(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk, TFLOAT a_fPos) __asm__("fn_7F21A918");
    void PlaceVerticalPiece(TINT a_iIcon, TINT a_iIconB, TINT a_iIconC, TINT a_iFlip, TINT a_iUnk, TFLOAT a_fPos) __asm__("fn_7F21AAD4");
    // Place corner icon a_iIcon: flips its quad on x and y, then swaps its
    // texture coordinates left/right and top/bottom.
    void PlaceCorner(TINT a_iIcon, TINT a_iFlipX, TINT a_iFlipY, TINT a_iSwapU, TINT a_iSwapV, TINT a_iShift) __asm__("fn_7F21ACAC");
    void HideText();
    // Set the alpha of the glow's two pictures.
    void SetGlowAlpha(TFLOAT a_fAlpha);
    void SetTextAlpha(TFLOAT a_fAlpha);
    // Shows or hides every part of the picture.
    void SetShown(TINT a_iShown);

    TUINT8 m_aUnk4C[0x4];
    T2Array<T2GUIPolygon *, 8> m_apIcon;  // 0x50
    T2Array<T2GUITextureSection *, 8> m_apEntry; // 0x70
    T2GUIPolygon *m_pUnk90;      // 0x90: the glow
    T2GUIPolygon *m_pUnk94;      // 0x94
    TINT m_iUnk98;               // 0x98
    T2GUIElement *m_pUnk9C; // 0x9C: this picture's children
    TINT m_iUnkA0;
    // The callers pass the style as its name table (lbl_800A5004).
    const TUnk7F21A4ECStyle *GetStyle() const TSTRIPPED;

    const TCHAR **m_ppUnkA4;     // 0xA4: the style
    TFLOAT m_fUnkA8;           // 0xA8
    TINT m_iUnkAC;
    TINT m_iUnkB0;
};

inline const TUnk7F21A4ECStyle *TUnk7F21A4EC::GetStyle() const
{
    return reinterpret_cast<const TUnk7F21A4ECStyle *>(m_ppUnkA4);
}

#endif

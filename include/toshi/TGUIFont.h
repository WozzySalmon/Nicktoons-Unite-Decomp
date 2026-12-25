#ifndef TOSHI_TGUIFONT_H
#define TOSHI_TGUIFONT_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TGUIAlignment.h"

class TString16;
class TGUIFormattedText;
class TGUIColour;

// A glyph of the game's bitmap font. The game has no TGUIFont class
// registration (its [font] definitions are skipped), but OpenBarnyard's
// Toshi/TGUI/TGUIFont.h and TGUIFontGlyph.h give the operations: the width,
// height and kerning of each character are used to lay out formatted text.
// The offsets are those read by GetCharacterDimensions in this unit.
struct TGUIFontGlyph {
    TUINT16 m_uiUnk00;     // 0x0
    TUINT16 m_uiX;         // 0x2: where the glyph is in the font's texture
    TUINT16 m_uiY;         // 0x4
    TUINT8 m_uiWidth;      // 0x6
    TUINT8 m_uiHeight;     // 0x7
    TINT8 m_iKerningLeft;  // 0x8
    TINT8 m_iKerningRight; // 0x9
    TINT8 m_iBaseline;     // 0xA
    TUINT8 m_uiUnk0B;      // 0xB

    // OpenBarnyard's getters (DrawLabel reads the width before it asks the
    // font for the spacing).
    TUINT16 GetX() const { return m_uiX; }
    TUINT16 GetY() const { return m_uiY; }
    TUINT8 GetWidth() const { return m_uiWidth; }
    TUINT8 GetHeight() const { return m_uiHeight; }
    TINT8 GetKerningLeft() const { return m_iKerningLeft; }
    TINT8 GetKerningRight() const { return m_iKerningRight; }
    TINT8 GetBaseline() const { return m_iBaseline; }
};

// The font data reached through TGUIFont::m_poData: the characters are
// indexed directly (there is no TNodeList of glyphs as in OpenBarnyard).
struct TGUIFontData {
    TUINT8 m_aUnk00[8];                // 0x0
    TINT8 m_iSpacing;                  // 0x8
    TINT8 m_iLineSpacing;              // 0x9
    TUINT8 m_uiFontHeight;             // 0xA
    TUINT8 m_aUnk0B;                   // 0xB
    TUINT16 m_uiMaxCharacter;          // 0xC
    TUINT16 m_uiMinCharacter;          // 0xE
    TUINT8 m_aUnk10[4];                // 0x10
    TINT *m_piGlyphIndices;            // 0x14
    TGUIFontGlyph *m_pGlyphs;          // 0x18
};

// A font of the GUI. The functions are the ones of OpenBarnyard's TGUIFont
// (GetStringDimensions, GetCharacterDimensions, GetGlyph, BreakString), with
// their addresses here. GetLineSpacing is the signed byte at 0x9 of the data,
// which TGUIDisplayContext::DrawFormattedText adds to each line's height.
//
// The object is 0x14 bytes: the vtable pointer comes after the data, at 0x10.
// The font manager makes one from a T2GUIFont (T2GUIFontManager::FindGUIFont),
// whose first two members are the same.
class TGUIFont {
public:
    TGUIFont();
    virtual ~TGUIFont();
    // Three virtual functions that only return 0 (OpenBarnyard's font has
    // Deserialise, Serialise and others here; which these are isn't known).
    virtual TINT Unk7F2624F8();
    virtual TINT Unk7F26251C();
    virtual TINT Unk7F262524();
    TBOOL CopyFrom(const TGUIFont &a_rOther);

    // The pooled name at 0xC. The function is the one in
    // toshi/TGUIInputContext.cpp (a TGUIInputContext member at that
    // address returns the same offset), so it has that label.
    const TPString8 &GetName() const __asm__("Unk7F26252C__16TGUIInputContext");
    TUINT8 GetFontHeight() const;
    TINT GetSpacing() const;
    TINT GetLineSpacing() const;

    TGUIFontGlyph *GetGlyph(TUINT16 a_uiCharacter) const;
    TBOOL IsCharacterDefined(TUINT16 a_uiCharacter) const;
    void GetCharacterDimensions(TUINT16 a_uiCharacter, TINT &a_rWidth, TINT &a_rHeight) const;
    void GetStringDimensions(const TWCHAR *a_wszString, TINT &a_rWidth, TINT &a_rHeight,
                             TINT a_iCount = -1) const;

    void BreakString(const TString16 &a_rString, TGUIFormattedText *a_pText, TGUIAlignment a_eAlignment,
                     const TGUIColour &a_rcColour, TINT &a_rWidth, TINT &a_rHeight, TINT a_iMaxWidth,
                     TINT a_iMaxHeight) const;
    void BreakStringEuropean(const TString16 &a_rString, TGUIFormattedText *a_pText, TGUIAlignment a_eAlignment,
                             const TGUIColour &a_rcColour, TINT &a_rWidth, TINT &a_rHeight, TINT a_iMaxWidth,
                             TINT a_iMaxHeight) const;

    TGUIFontData *m_poData; // 0x0
    // The material of the font's texture: DrawLabel sets it on the sprite
    // shader and asks the GUI texture factory for its size.
    void *m_pMaterial;      // 0x4
    void *m_pUnk08;         // 0x8
    TPString8 m_strName;    // 0xC
};

#endif

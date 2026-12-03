#ifndef TOSHI_TGUIELEMENT_H
#define TOSHI_TGUIELEMENT_H

#include "toshi/TObject.h"
#include "toshi/TGUIAlignment.h"
#include "toshi/TGUIColour.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"

class PProperties;
class PPropertyValue;
class TGUIFormattedText;
class TGUIDisplayContext;
class TGUIFont;
class TGUIRectangle;
class TGUITextureSection;

// A part of a TGUIComponent (OpenBarnyard's TGUI/TGUIElement.h): a texture
// section, a label or a solid area, with colour, alignment and fill.
class TGUIElement {
public:
    enum ElementType {
        ElementType_Undefined = 0,
        ElementType_Texture = 1,
        ElementType_Label = 2,
        ElementType_Solid = 3,
        ElementType_NUMOF = 4
    };

    enum Fill {
        Fill_None = 0,
        Fill_Repeat = 1,
        Fill_Stretch = 2,
        Fill_NUMOF = 3
    };

    // From OpenBarnyard's TGUI/TGUIElement.cpp; the code is in
    // game/Unk7F27ADA4.cpp, which has no decompiled source yet. The
    // destructor is declared without a name label: ProDG drops calls to
    // destructors that carry one.
    TGUIElement() __asm__("fn_7F27ADA4");
    ~TGUIElement();
    // The GUI's objects are allocated and freed with TGUINew and TGUIDelete;
    // the destructor's deleting form calls the second (defined in
    // game/Unk7F27ADA4.cpp, where it is inlined).
    static void operator delete(void *a_pMemory);

    TGUIElement &operator=(const TGUIElement &a_rcOther) __asm__("fn_7F27AE30");

    // The element's properties: the colour, the alignments and the fills,
    // then one of the texture, label and solid blocks (OpenBarnyard's
    // Deserialise). Its old name here was GetParameter.
    TBOOL Deserialise(const PProperties *a_pProperties) __asm__("fn_7F27AFB8");
    TBOOL GetParameter(PProperties *a_pProperties) __asm__("fn_7F27AFB8");
    TBOOL DeserialiseTexture(const PProperties *a_pProperties) __asm__("fn_7F27B4E0");
    TBOOL DeserialiseLabel(const PProperties *a_pProperties) __asm__("fn_7F27B620");
    TBOOL DeserialiseSolid(const PProperties *a_pProperties) __asm__("fn_7F27B794");
    TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F27B79C");

    // The game has no strings to set here: its pooled strings are
    // TPString8Static objects of this unit (empty in the original).
    static void InitialiseStatic() __asm__("fn_7F27AE28");
    static void DeinitialiseStatic() __asm__("fn_7F27AE2C");

    // Sets the type, clearing the texture section or the font when it
    // becomes a texture or a label (OpenBarnyard's ChangeType).
    void ChangeType(ElementType a_eType) __asm__("fn_7F27AF58");
    // Copies a_rcOther (OpenBarnyard's Assign).
    void Assign(const TGUIElement &a_rcOther) __asm__("fn_7F27AE60");
    // Sets the label (the address of the label pointer, as in OpenBarnyard's
    // note on Nicktoons) and returns the element.
    TGUIElement &SetLabel(const TWCHAR *a_wszLabel) __asm__("fn_7F27AF10");
    void PaintTextureSection(TGUIDisplayContext *a_pDisplayContext, const TGUITextureSection *a_pTextureSection,
                             const TGUIRectangle *a_pRect, const TGUIColour &a_rcColour) const __asm__("fn_7F27C218");

    const TClass *GetType() const __asm__("fn_7F27AF84");
    void SetParameter(TINT a_iIndex) __asm__("fn_7F27AF4C");

    // The original's callers leave the formatted text in the register after
    // the five declared arguments (fn_7F27BBD0); the value is in r9.
    void FormatText(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight,
                    TINT a_iMaxWidth, TINT a_iMaxHeight, TGUIFormattedText *a_pText) const
        __asm__("fn_7F27BBD0");

    void GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight) const __asm__("fn_7F27BA9C");
    void Paint(TGUIDisplayContext *a_pDisplayContext, const PPropertyValue *a_pParameters, const TGUIRectangle *a_pRect) const __asm__("fn_7F27BCC4");
    void Paint(TGUIDisplayContext *a_pDisplayContext, const PPropertyValue *a_pParameters, const TGUIRectangle *a_pRect,
               const TGUIRectangle *a_pOffset, const TGUIColour &a_rcColour) const __asm__("fn_7F27BEE4");

    // The names of the properties and of the enumerations' values.
    static TPString8Static str_type;
    static TPString8Static str_texture;
    static TPString8Static str_label;
    static TPString8Static str_solid;
    static TPString8Static str_name;
    static TPString8Static str_font;
    static TPString8Static str_colour;
    static TPString8Static str_alignx;
    static TPString8Static str_aligny;
    static TPString8Static str_fillx;
    static TPString8Static str_filly;
    static const TCHAR *const ms_csaAlignXNameStr[TGUIAlignment_NUMOF];
    static const TCHAR *const ms_csaAlignYNameStr[TGUIAlignment_NUMOF];
    static const TCHAR *const ms_csaFillNameStr[Fill_NUMOF];
    static const TCHAR *const ms_csaElementTypeNameStr[ElementType_NUMOF];
    static TPString8StaticArray<TGUIAlignment_NUMOF> ms_saAlignXName;
    static TPString8StaticArray<TGUIAlignment_NUMOF> ms_saAlignYName;
    static TPString8StaticArray<Fill_NUMOF> ms_saFillName;
    static TPString8StaticArray<ElementType_NUMOF> ms_saElementTypeName;

    ElementType GetElementType() const { return m_eType; }
    TINT GetParameterID() const { return m_iParameter; }

    ElementType m_eType;              // 0x00
    TINT m_iParameter;                // 0x04
    TGUIAlignment m_eAlignX;          // 0x08
    Fill m_eFillX;                    // 0x0C
    TGUIAlignment m_eAlignY;          // 0x10
    Fill m_eFillY;                    // 0x14
    TGUIColour m_oColour;             // 0x18
    union {
        const TGUITextureSection *m_pTextureSection; // 0x1C
        TGUIFont *m_pFont;                           // 0x1C
    };
    const TWCHAR *m_wszLabel;         // 0x20
};

#endif

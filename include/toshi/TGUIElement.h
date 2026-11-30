#ifndef TOSHI_TGUIELEMENT_H
#define TOSHI_TGUIELEMENT_H

#include "toshi/TObject.h"
#include "toshi/TGUIAlignment.h"
#include "toshi/TGUIColour.h"
#include "toshi/TPString8.h"

class PProperties;
class PPropertyValue;
class TGUIFont;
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

    TGUIElement &operator=(const TGUIElement &a_rcOther) __asm__("fn_7F27AE30");

    TBOOL GetParameter(PProperties *a_pProperties) __asm__("fn_7F27AFB8");
    TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F27B79C");

    const TClass *GetType() const __asm__("fn_7F27AF84");
    void SetParameter(TINT a_iIndex) __asm__("fn_7F27AF4C");

    ElementType GetElementType() const { return m_eType; }
    TINT GetParameterID() const { return m_iParameter; }

    ElementType m_eType;              // 0x00
    TINT m_iParameter;                // 0x04
    TGUIAlignment m_eAlignX;          // 0x08
    Fill m_eFillX;                    // 0x0C
    TGUIAlignment m_eAlignY;          // 0x10
    Fill m_eFillY;                    // 0x14
    TGUIColour m_oColour;             // 0x18
    const TGUITextureSection *m_pTextureSection; // 0x1C
    const TWCHAR *m_wszLabel;         // 0x20
};

#endif

// Unit 0x7F27ADA4-0x7F27C82C: TGUIElement, as in OpenBarnyard
// (Toshi/Source/TGUI/TGUIElement.cpp). The class is in
// include/toshi/TGUIElement.h.
#include <new>
#include "toshi/TGUIElement.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIFont.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIMemory.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TString8.h"
#include "toshi/TString16.h"

const TCHAR *TGUIElement::ms_csaAlignXNameStr[TGUIAlignment_NUMOF] = {"center", "left", "right"};

const TCHAR *TGUIElement::ms_csaAlignYNameStr[TGUIAlignment_NUMOF] = {"center", "top", "bottom"};

const TCHAR *TGUIElement::ms_csaFillNameStr[Fill_NUMOF] = {"none", "repeat", "stretch"};

const TCHAR *TGUIElement::ms_csaElementTypeNameStr[ElementType_NUMOF] = {"undefined", "texture", "label",
                                                                              "solid"};

TPString8Static TGUIElement::str_type("type");

TPString8Static TGUIElement::str_texture("texture");

TPString8Static TGUIElement::str_label("label");

TPString8Static TGUIElement::str_solid("solid");

TPString8Static TGUIElement::str_name("name");

TPString8Static TGUIElement::str_font("font");

TPString8Static TGUIElement::str_colour("colour");

TPString8Static TGUIElement::str_alignx("alignx");

TPString8Static TGUIElement::str_aligny("aligny");

TPString8Static TGUIElement::str_fillx("fillx");

TPString8Static TGUIElement::str_filly("filly");

TPString8StaticArray<TGUIAlignment_NUMOF> TGUIElement::ms_saAlignXName(TGUIElement::ms_csaAlignXNameStr);

TPString8StaticArray<TGUIAlignment_NUMOF> TGUIElement::ms_saAlignYName(TGUIElement::ms_csaAlignYNameStr);

TPString8StaticArray<TGUIElement::Fill_NUMOF> TGUIElement::ms_saFillName(TGUIElement::ms_csaFillNameStr);

TPString8StaticArray<TGUIElement::ElementType_NUMOF> TGUIElement::ms_saElementTypeName(
    TGUIElement::ms_csaElementTypeNameStr);

// Inlined into the destructor: the GUI's objects are freed by TGUIDelete.
inline void TGUIElement::operator delete(void *a_pMemory)
{
    TGUIDelete(a_pMemory);
}

// OpenBarnyard's GetTextureSection and GetLabel, inlined where they are used:
// the parameter the element names, if it is defined, or the element's own.
// The label is the address of the label pointer (OpenBarnyard's note on
// Nicktoons). Painting reads the parameters as constants, the size and the
// text formatting don't.
static inline const TGUITextureSection *GetElementTextureSection(const TGUIElement *a_pElement,
                                                                 const PPropertyValue *a_pParameters)
{
    if (a_pElement->m_iParameter > 0 && a_pParameters[a_pElement->m_iParameter - 1].IsDefined())
        return static_cast<const TGUITextureSection *>(a_pParameters[a_pElement->m_iParameter - 1].GetTextureSection());

    return a_pElement->m_pTextureSection;
}

static inline const TWCHAR *GetElementLabel(const TGUIElement *a_pElement, const PPropertyValue *a_pParameters)
{
    if (a_pElement->m_iParameter > 0 && a_pParameters[a_pElement->m_iParameter - 1].IsDefined())
        return a_pParameters[a_pElement->m_iParameter - 1].GetString16();

    return reinterpret_cast<const TWCHAR *>(&a_pElement->m_wszLabel);
}

static inline const TWCHAR *GetElementLabel(const TGUIElement *a_pElement, PPropertyValue *a_pParameters)
{
    if (a_pElement->m_iParameter > 0 && a_pParameters[a_pElement->m_iParameter - 1].IsDefined())
        return a_pParameters[a_pElement->m_iParameter - 1].GetString16();

    return reinterpret_cast<const TWCHAR *>(&a_pElement->m_wszLabel);
}

TGUIElement::TGUIElement()
    : m_eType(ElementType_Undefined)
    , m_iParameter(0)
    , m_eAlignX(TGUIAlignment_Center)
    , m_eFillX(Fill_Repeat)
    , m_eAlignY(TGUIAlignment_Center)
    , m_eFillY(Fill_Repeat)
    , m_oColour()
{
}

TGUIElement::~TGUIElement()
{
    ChangeType(ElementType_Undefined);
}

void TGUIElement::InitialiseStatic()
{
}

void TGUIElement::DeinitialiseStatic()
{
}

TGUIElement &TGUIElement::operator=(const TGUIElement &a_rcOther)
{
    Assign(a_rcOther);
    return *this;
}

void TGUIElement::Assign(const TGUIElement &a_rcOther)
{
    ChangeType(a_rcOther.m_eType);

    m_iParameter = a_rcOther.m_iParameter;
    m_oColour = a_rcOther.m_oColour;
    m_eAlignX = a_rcOther.m_eAlignX;
    m_eAlignY = a_rcOther.m_eAlignY;
    m_eFillX = a_rcOther.m_eFillX;
    m_eFillY = a_rcOther.m_eFillY;

    switch (m_eType) {
    case ElementType_Undefined:
        break;
    case ElementType_Texture:
        m_pTextureSection = a_rcOther.m_pTextureSection;
        break;
    case ElementType_Label:
        SetLabel(reinterpret_cast<const TWCHAR *>(&a_rcOther.m_wszLabel));
        m_pFont = a_rcOther.m_pFont;
        break;
    }
}

TGUIElement &TGUIElement::SetLabel(const TWCHAR *a_wszLabel)
{
    ChangeType(ElementType_Label);
    m_wszLabel = a_wszLabel;
    return *this;
}

void TGUIElement::SetParameter(TINT a_iIndex)
{
    m_iParameter = a_iIndex + 1;
}

void TGUIElement::ChangeType(ElementType a_eType)
{
    if (a_eType == m_eType)
        return;

    switch (a_eType) {
    case ElementType_Texture:
        m_pTextureSection = TNULL;
        break;
    case ElementType_Label:
        m_pTextureSection = TNULL;
        break;
    }

    m_eType = a_eType;
}

const TClass *TGUIElement::GetType() const
{
    switch (m_eType) {
    case ElementType_Texture:
        return &TGUITextureSection::ms_oClass;
    case ElementType_Label:
        return PPropertyValue::TYPE_STRING16;
    default:
        return PPropertyValue::TYPE_UNDEF;
    }
}

TBOOL TGUIElement::Deserialise(const PProperties *a_pProperties)
{
    const PPropertyValue *pValue = a_pProperties->GetProperty(str_colour.m_oString);

    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_UINT32))
            TGUIManager::Error("TGUIElement: Property 'colour' has incorrect type");
        else
            m_oColour = TGUIColour(pValue->GetUINT32(), TGUIColour::ARGB);
    }

    pValue = a_pProperties->GetProperty(str_alignx.m_oString);

    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error("TGUIElement: Property 'alignx' has incorrect type");
        }
        else {
            TINT i = 0;

            for (; i < TGUIAlignment_NUMOF; i++) {
                if (pValue->GetTPString8() == ms_saAlignXName.m_aStrings[i].m_oString) {
                    m_eAlignX = TGUIAlignment(i);
                    break;
                }
            }

            if (i == TGUIAlignment_NUMOF)
                TGUIManager::Error("TGUIElement: Property 'alignx' has illegal value");
        }
    }

    pValue = a_pProperties->GetProperty(str_aligny.m_oString);

    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error("TGUIElement: Property 'aligny' has incorrect type");
        }
        else {
            TINT i = 0;

            for (; i < TGUIAlignment_NUMOF; i++) {
                if (pValue->GetTPString8() == ms_saAlignYName.m_aStrings[i].m_oString) {
                    m_eAlignY = TGUIAlignment(i);
                    break;
                }
            }

            if (i == TGUIAlignment_NUMOF)
                TGUIManager::Error("TGUIElement: Property 'aligny' has illegal value");
        }
    }

    pValue = a_pProperties->GetProperty(str_fillx.m_oString);

    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error("TGUIElement: Property 'fillx' has incorrect type");
        }
        else {
            TINT i = 0;

            for (; i < Fill_NUMOF; i++) {
                if (pValue->GetTPString8() == ms_saFillName.m_aStrings[i].m_oString) {
                    m_eFillX = Fill(i);
                    break;
                }
            }

            if (i == Fill_NUMOF)
                TGUIManager::Error("TGUIElement: Property 'fillx' has illegal value");
        }
    }

    pValue = a_pProperties->GetProperty(str_filly.m_oString);

    if (pValue) {
        if (!pValue->IsType(PPropertyValue::TYPE_TPSTRING8)) {
            TGUIManager::Error("TGUIElement: Property 'filly' has incorrect type");
        }
        else {
            TINT i = 0;

            for (; i < Fill_NUMOF; i++) {
                if (pValue->GetTPString8() == ms_saFillName.m_aStrings[i].m_oString) {
                    m_eFillY = Fill(i);
                    break;
                }
            }

            if (i == Fill_NUMOF)
                TGUIManager::Error("TGUIElement: Property 'filly' has illegal value");
        }
    }

    // The type block; an empty one keeps the defaults.
    pValue = a_pProperties->GetRequiredProperty(str_texture.m_oString, PPropertyValue::TYPE_PROPS);

    if (pValue) {
        ChangeType(ElementType_Texture);

        if (pValue->GetProperties()->GetProperties().IsEmpty())
            return TTRUE;

        return DeserialiseTexture(pValue->GetProperties());
    }

    pValue = a_pProperties->GetRequiredProperty(str_label.m_oString, PPropertyValue::TYPE_PROPS);

    if (pValue) {
        ChangeType(ElementType_Label);

        if (pValue->GetProperties()->GetProperties().IsEmpty())
            return TTRUE;

        return DeserialiseLabel(pValue->GetProperties());
    }

    pValue = a_pProperties->GetRequiredProperty(str_solid.m_oString, PPropertyValue::TYPE_PROPS);

    if (pValue) {
        ChangeType(ElementType_Solid);

        if (pValue->GetProperties()->GetProperties().IsEmpty())
            return TTRUE;

        return DeserialiseSolid(pValue->GetProperties());
    }

    TGUIManager::Error("TGUIElement: Invalid element type!");
    return TFALSE;
}

TBOOL TGUIElement::DeserialiseTexture(const PProperties *a_pProperties)
{
    const PPropertyValue *pName = a_pProperties->GetProperty(str_name.m_oString);

    if (!pName) {
        TGUIManager::Error("TGUIElement(Texture): Property 'name' not specified");
        return TFALSE;
    }

    if (!pName->IsType(PPropertyValue::TYPE_TPSTRING8)) {
        TGUIManager::Error("TGUIElement(Texture): Property 'name' has incorrect type");
        return TFALSE;
    }

    TGUITextureSection *pTextureSection = TGUIManager::GetSingleton()->FindTextureSection(pName->GetTPString8());

    if (!pTextureSection) {
        TGUIManager::Error(TString8("TGUIElement(Texture): Couldn't find texture section '") + pName->GetTPString8() + "'");
        return TFALSE;
    }

    m_pTextureSection = pTextureSection;
    return TTRUE;
}

TBOOL TGUIElement::DeserialiseLabel(const PProperties *a_pProperties)
{
    const PPropertyValue *pFont = a_pProperties->GetProperty(str_font.m_oString);

    if (!pFont) {
        TGUIManager::Error("TGUIElement(Label): Property 'font' not specified");
    }
    else if (!pFont->IsType(PPropertyValue::TYPE_TPSTRING8)) {
        TGUIManager::Error("TGUIElement(Label): Property 'font' has incorrect type");
    }
    else {
        TGUIFont *pFoundFont = TGUIManager::GetSingleton()->FindFont(pFont->GetTPString8());

        if (!pFoundFont) {
            TString8 strError;
            TGUIManager::Error(
                strError.Format("TGUIElement(Label): Couldn't find font '%s'", pFont->GetTPString8().GetString()));
        }

        m_pFont = pFoundFont;
    }

    const PPropertyValue *pLabel = a_pProperties->GetProperty(str_label.m_oString);

    if (pLabel) {
        if (!pLabel->IsType(PPropertyValue::TYPE_STRING16))
            TGUIManager::Error("TGUIElement(Label): Property 'label' has incorrect type");

        m_wszLabel = pLabel->GetString16();
    }

    return TTRUE;
}

TBOOL TGUIElement::DeserialiseSolid(const PProperties *a_pProperties)
{
    return TTRUE;
}

TBOOL TGUIElement::Serialise(PProperties *a_pProperties)
{
    if (m_oColour != TGUIColour())
        a_pProperties->AddProperty(str_colour.m_oString, PPropertyValue(TUINT32(m_oColour.GetARGB())));

    if (m_eAlignX != TGUIAlignment_Center)
        a_pProperties->AddProperty(str_alignx.m_oString, PPropertyValue(ms_saAlignXName.m_aStrings[m_eAlignX].m_oString));

    if (m_eAlignY != TGUIAlignment_Center)
        a_pProperties->AddProperty(str_aligny.m_oString, PPropertyValue(ms_saAlignYName.m_aStrings[m_eAlignY].m_oString));

    if (m_eFillX != Fill_Repeat)
        a_pProperties->AddProperty(str_fillx.m_oString, PPropertyValue(ms_saFillName.m_aStrings[m_eFillX].m_oString));

    if (m_eFillY != Fill_Repeat)
        a_pProperties->AddProperty(str_filly.m_oString, PPropertyValue(ms_saFillName.m_aStrings[m_eFillY].m_oString));

    // The type block.
    PProperties *pTypeProperties = new PProperties();
    a_pProperties->AddProperty(ms_saElementTypeName.m_aStrings[m_eType].m_oString, PPropertyValue(pTypeProperties));

    switch (m_eType) {
    case ElementType_Texture:
        if (m_iParameter == 0 && m_pTextureSection)
            pTypeProperties->AddProperty(str_name.m_oString, PPropertyValue(m_pTextureSection->GetName()));
        break;
    case ElementType_Label:
        if (m_pFont)
            pTypeProperties->AddProperty(str_font.m_oString, PPropertyValue(m_pFont->GetName()));

        if (m_iParameter == 0)
            pTypeProperties->AddProperty(str_label.m_oString,
                                         PPropertyValue(reinterpret_cast<TWCHAR *>(&m_wszLabel), TFALSE));
        break;
    }

    return TTRUE;
}

void TGUIElement::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight) const
{
    switch (m_eType) {
    case ElementType_Texture: {
        const TGUITextureSection *pTextureSection = GetElementTextureSection(this, a_pParameters);

        if (!pTextureSection) {
            a_rWidth = 0;
            a_rHeight = 0;
        }
        else {
            a_rWidth = pTextureSection->GetWidth();
            a_rHeight = pTextureSection->GetHeight();
        }
        break;
    }
    case ElementType_Label:
        if (m_pFont) {
            const TWCHAR *wszLabel = GetElementLabel(this, a_pParameters);
            m_pFont->GetStringDimensions(wszLabel, a_rWidth, a_rHeight);
        }
        else {
            a_rWidth = 0;
            a_rHeight = 0;
        }
        break;
    case ElementType_Undefined:
        a_rWidth = 0;
        a_rHeight = 0;
        break;
    }
}

void TGUIElement::FormatText(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT a_iMaxWidth,
                             TINT a_iMaxHeight, TGUIFormattedText *a_pText) const
{
    if (m_eType != ElementType_Label)
        return;

    const TWCHAR *wszLabel = GetElementLabel(this, a_pParameters);

    if (m_pFont) {
        m_pFont->BreakString(TString16(wszLabel), a_pText, m_eAlignX, m_oColour, a_rWidth, a_rHeight, a_iMaxWidth,
                             a_iMaxHeight);

        if (a_pText)
            a_pText->m_bTemporaryString = TFALSE;
    }
}

void TGUIElement::Paint(TGUIDisplayContext *a_pDisplayContext, const PPropertyValue *a_pParameters,
                        const TGUIRectangle *a_pRect) const
{
    switch (m_eType) {
    case ElementType_Texture: {
        const TGUITextureSection *pTextureSection = GetElementTextureSection(this, a_pParameters);

        if (pTextureSection)
            PaintTextureSection(a_pDisplayContext, pTextureSection, a_pRect, m_oColour);
        break;
    }
    case ElementType_Label: {
        TGUIRectangle oRect = *a_pRect;
        const TWCHAR *wszLabel = GetElementLabel(this, a_pParameters);

        if (m_pFont) {
            m_pFont->GetStringDimensions(wszLabel, oRect.m_iWidth, oRect.m_iHeight);

            if (m_eAlignX == TGUIAlignment_Right)
                oRect.m_iX = a_pRect->m_iX + a_pRect->m_iWidth - oRect.m_iWidth;
            else if (m_eAlignX == TGUIAlignment_Left)
                oRect.m_iX = a_pRect->m_iX;
            else
                oRect.m_iX = a_pRect->m_iX + (a_pRect->m_iWidth - oRect.m_iWidth) / 2;

            if (m_eAlignY == TGUIAlignment_Bottom)
                oRect.m_iY = a_pRect->m_iY + a_pRect->m_iHeight - oRect.m_iHeight;
            else if (m_eAlignY == TGUIAlignment_Top)
                oRect.m_iY = a_pRect->m_iY;
            else
                oRect.m_iY = a_pRect->m_iY + (a_pRect->m_iHeight - oRect.m_iHeight) / 2;

            a_pDisplayContext->DrawLabel(&oRect, m_pFont, m_oColour, wszLabel);
        }
        break;
    }
    }
}

void TGUIElement::Paint(TGUIDisplayContext *a_pDisplayContext, const PPropertyValue *a_pParameters,
                        const TGUIRectangle *a_pRect, const TGUIRectangle *a_pOffset,
                        const TGUIColour &a_rcColour) const
{
    switch (m_eType) {
    case ElementType_Texture: {
        const TGUITextureSection *pTextureSection = GetElementTextureSection(this, a_pParameters);

        if (pTextureSection) {
            TGUIRectangle oRect(a_pRect->m_iX + a_pOffset->m_iX, a_pRect->m_iY + a_pOffset->m_iY,
                                a_pRect->m_iWidth + a_pOffset->m_iWidth, a_pRect->m_iHeight + a_pOffset->m_iHeight);

            // Modulates the colour of the element.
            TGUIColour oColour(m_oColour);
            oColour *= a_rcColour;

            PaintTextureSection(a_pDisplayContext, pTextureSection, &oRect, oColour);
        }
        break;
    }
    case ElementType_Label: {
        TGUIRectangle oRect = *a_pRect;
        const TWCHAR *wszLabel = GetElementLabel(this, a_pParameters);

        if (m_pFont) {
            m_pFont->GetStringDimensions(wszLabel, oRect.m_iWidth, oRect.m_iHeight);

            if (m_eAlignX == TGUIAlignment_Right)
                oRect.m_iX = a_pRect->m_iX + a_pRect->m_iWidth - oRect.m_iWidth;
            else if (m_eAlignX == TGUIAlignment_Left)
                oRect.m_iX = a_pRect->m_iX;
            else
                oRect.m_iX = a_pRect->m_iX + (a_pRect->m_iWidth - oRect.m_iWidth) / 2;

            if (m_eAlignY == TGUIAlignment_Bottom)
                oRect.m_iY = a_pRect->m_iY + a_pRect->m_iHeight - oRect.m_iHeight;
            else if (m_eAlignY == TGUIAlignment_Top)
                oRect.m_iY = a_pRect->m_iY;
            else
                oRect.m_iY = a_pRect->m_iY + (a_pRect->m_iHeight - oRect.m_iHeight) / 2;

            // Modulates the colour of the element.
            TGUIColour oColour(m_oColour);
            oColour *= a_rcColour;

            a_pDisplayContext->DrawLabel(&oRect, m_pFont, oColour, wszLabel, a_pOffset);
        }
        break;
    }
    }
}

// Fill none: the size of the texture section, placed by the alignment;
// repeat: the section is repeated from the alignment; stretch: the section is
// stretched (the alignment is TGUIAlignment_NUMOF).
void TGUIElement::PaintTextureSection(TGUIDisplayContext *a_pDisplayContext,
                                      const TGUITextureSection *a_pTextureSection, const TGUIRectangle *a_pRect,
                                      const TGUIColour &a_rcColour) const
{
    TGUIRectangle oRect = *a_pRect;

    // Rotated by 90 or 270 degrees, the width and the height are swapped.
    TINT iWidth;
    TINT iHeight;

    if (a_pTextureSection->GetRotation() == 0 || a_pTextureSection->GetRotation() == 2) {
        iWidth = a_pTextureSection->GetWidth();
        iHeight = a_pTextureSection->GetHeight();
    }
    else {
        iHeight = a_pTextureSection->GetWidth();
        iWidth = a_pTextureSection->GetHeight();
    }

    TGUIAlignment eAlignX;
    TGUIAlignment eAlignY;

    if (m_eFillX == Fill_None) {
        eAlignX = TGUIAlignment_Left;
        oRect.m_iWidth = iWidth;

        if (m_eAlignX == TGUIAlignment_Right)
            oRect.m_iX = a_pRect->m_iX + a_pRect->m_iWidth - iWidth;
        else if (m_eAlignX == TGUIAlignment_Left)
            oRect.m_iX = a_pRect->m_iX;
        else
            oRect.m_iX = a_pRect->m_iX + (a_pRect->m_iWidth - iWidth) / 2;
    }
    else {
        eAlignX = (m_eFillX == Fill_Repeat) ? m_eAlignX : TGUIAlignment_NUMOF;
    }

    if (m_eFillY == Fill_None) {
        eAlignY = TGUIAlignment_Left;
        oRect.m_iHeight = iHeight;

        if (m_eAlignY == TGUIAlignment_Bottom)
            oRect.m_iY = a_pRect->m_iY + a_pRect->m_iHeight - iHeight;
        else if (m_eAlignY == TGUIAlignment_Top)
            oRect.m_iY = a_pRect->m_iY;
        else
            oRect.m_iY = a_pRect->m_iY + (a_pRect->m_iHeight - iHeight) / 2;
    }
    else {
        eAlignY = (m_eFillY == Fill_Repeat) ? m_eAlignY : TGUIAlignment_NUMOF;
    }

    a_pDisplayContext->Imp_DrawTextureSection(a_pTextureSection, a_rcColour, oRect.GetX(), oRect.GetY(), oRect.GetWidth(),
                                              oRect.GetHeight(), eAlignX, eAlignY);
}

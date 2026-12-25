// Unit 0x7F27E5B4-0x7F27ECA8 (was game/TGUIIconComponent.cpp):
// TGUIIconComponent, as in OpenBarnyard (Toshi/Source/TGUI/TGUIIconComponent.cpp).

#include <new>
#include "toshi/TGUIIconComponent.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIManager.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"

TClass *TGUIIconComponent::GetClass() const { return &ms_oClass; }

TObject *TGUIIconComponent::CreateTObject() { return new TGUIIconComponent(); }

TObject *TGUIIconComponent::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) TGUIIconComponent(); }

const TGUIComponentInfo *TGUIIconComponent::GetComponentInfo() const { return &ms_component_info; }

TGUIIconComponent::TGUIIconComponent() {}

TGUIIconComponent::TGUIIconComponent(const TGUIIconComponent &a_rcOther)
    : TGUIComponent(a_rcOther)
{
    CopyElements(m_aElements, a_rcOther.m_aElements, Element_NUMOF);
}

TGUIIconComponent::~TGUIIconComponent() {}

void TGUIIconComponent::InitialiseClass()
{
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "icon"));
    ms_component_info.SetComponentName(TPString8::Create(TStringPools::GetTPString8Pool(), "TGUIIconComponent"));
    ms_component_info.SetComponentLabel(TPString8::Create(TStringPools::GetTPString8Pool(), "1x1 Icon"));
    TGUIManager::AddComponentClass(&ms_component_info);
}

void TGUIIconComponent::DeinitialiseClass()
{
    ms_component_info.Clear();
}

TGUIComponent *TGUIIconComponent::Clone() const
{
    return new TGUIIconComponent(*this);
}

TBOOL TGUIIconComponent::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight,
                                          TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const
{
    m_aElements[Element_Icon].GetPreferredSize(a_pParameters, a_rWidth, a_rHeight);
    a_rWidth += m_iMarginLeft + m_iMarginRight;
    a_rHeight += m_iMarginTop + m_iMarginBottom;
    return TTRUE;
}

void TGUIIconComponent::Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters,
                              const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const
{
    if (a_rcRect.m_iWidth <= 0 || a_rcRect.m_iHeight <= 0)
        return;

    TGUIRectangle oRect(a_rcRect);
    oRect.m_iX += m_iMarginLeft;
    oRect.m_iY += m_iMarginTop;
    oRect.m_iWidth -= m_iMarginLeft + m_iMarginRight;
    oRect.m_iHeight -= m_iMarginTop + m_iMarginBottom;

    if (m_apFunctions[Function_Alpha] || m_apFunctions[Function_Size]) {
        TGUIRectangle oOffset(0, 0, 0, 0);
        TGUIColour oColour;

        if (m_apFunctions[Function_Alpha]) {
            // Through a byte local: the clamped value is read back as its low byte.
            TUINT8 uiAlpha = ComputeAlphaFunction(a_pDisplayContext->m_fTime);
            oColour.m_uiAlpha = uiAlpha;
        }

        if (m_apFunctions[Function_Size])
            ComputeSizeFunction(a_pDisplayContext->m_fTime, oOffset);

        m_aElements[Element_Icon].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
    }
    else {
        m_aElements[Element_Icon].Paint(a_pDisplayContext, a_pParameters, &oRect);
    }
}

TClass TGUIIconComponent::ms_oClass("TGUIIconComponent", &TGUIComponent::ms_oClass, TGUIIconComponent::CreateTObject,
                                    TGUIIconComponent::CreateTObjectInPlace, TGUIIconComponent::InitialiseClass,
                                    TGUIIconComponent::DeinitialiseClass, 0x10000, sizeof(TGUIIconComponent), 4);
TGUIComponentInfo TGUIIconComponent::ms_component_info;

// Inline: the original emits it after the static initialiser.
inline TGUIElement *TGUIIconComponent::GetElements() { return m_aElements; }

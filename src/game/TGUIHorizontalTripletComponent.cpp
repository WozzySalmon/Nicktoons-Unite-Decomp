// Unit 0x7F27DB0C-0x7F27E5B4 (was game/TGUIHorizontalTripletComponent.cpp): the "1x3
// Horizontal Stretch" GUI component (OpenBarnyard's
// TGUI/TGUIHorizontalTripletComponent.cpp), in
// include/game/TGUIHorizontalTripletComponent.h.

#include <new>

#include "game/TGUIHorizontalTripletComponent.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIStyle.h"
#include "toshi/TClass.h"
#include "toshi/TStringManager.h"


TClass *TGUIHorizontalTripletComponent::GetClass() const
{
    return &ms_oClass;
}

TObject *TGUIHorizontalTripletComponent::CreateTObject()
{
    return new TGUIHorizontalTripletComponent();
}

TObject *TGUIHorizontalTripletComponent::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) TGUIHorizontalTripletComponent();
}

const TGUIComponentInfo *TGUIHorizontalTripletComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

TGUIHorizontalTripletComponent::TGUIHorizontalTripletComponent()
{
}

TGUIHorizontalTripletComponent::TGUIHorizontalTripletComponent(const TGUIHorizontalTripletComponent &a_rcOther)
    : TGUIComponent(a_rcOther)
{
    CopyElements(m_aElements, a_rcOther.m_aElements, Element_NUMOF);
}

TGUIHorizontalTripletComponent::~TGUIHorizontalTripletComponent()
{
}

void TGUIHorizontalTripletComponent::InitialiseClass()
{
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "left"));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "middle"));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "right"));
    ms_component_info.SetComponentName(TPString8::Create(TStringPools::GetTPString8Pool(), "TGUIHorizontalTripletComponent"));
    ms_component_info.SetComponentLabel(TPString8::Create(TStringPools::GetTPString8Pool(), "1x3 Horizontal Stretch"));
    TGUIManager::AddComponentClass(&ms_component_info);
}

void TGUIHorizontalTripletComponent::DeinitialiseClass()
{
    ms_component_info.Clear();
}

TGUIHorizontalTripletComponent *TGUIHorizontalTripletComponent::Clone() const
{
    return new TGUIHorizontalTripletComponent(*this);
}

TBOOL TGUIHorizontalTripletComponent::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth,
                                                       TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const
{
    TINT iHeight = 0;
    TINT iLeftWidth = 0;
    TINT iMiddleWidth = 0;
    TINT iRightWidth = 0;
    CalculateDimensions(a_pParameters, iHeight, iLeftWidth, iMiddleWidth, iRightWidth);

    a_rWidth = iLeftWidth + iMiddleWidth + iRightWidth + m_iMarginLeft + m_iMarginRight;
    a_rHeight = iHeight + m_iMarginTop + m_iMarginBottom;
    return TTRUE;
}

void TGUIHorizontalTripletComponent::Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters,
                                           const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const
{
    TINT iHeight = 0;
    TINT iLeftWidth = 0;
    TINT iMiddleWidth = 0;
    TINT iRightWidth = 0;
    CalculateDimensions(a_pParameters, iHeight, iLeftWidth, iMiddleWidth, iRightWidth);

    // The side elements shrink proportionally when they do not fit.
    TINT iAvailable = a_rcRect.m_iWidth - m_iMarginLeft - m_iMarginRight;
    if (iLeftWidth + iRightWidth > iAvailable) {
        TFLOAT fScale = TFLOAT(iAvailable) / TFLOAT(iLeftWidth + iRightWidth);
        iLeftWidth = TINT(TFLOAT(iLeftWidth) * fScale);
        iRightWidth = iAvailable - iLeftWidth;
    }

    TINT iLeftX = a_rcRect.m_iX + m_iMarginLeft;
    TINT iMiddleX = iLeftX + iLeftWidth;
    TINT iRightX = a_rcRect.m_iX + a_rcRect.m_iWidth - iRightWidth - m_iMarginRight;
    TINT iY = a_rcRect.m_iY + m_iMarginTop;
    iMiddleWidth = a_rcRect.m_iWidth - iLeftWidth - iRightWidth - m_iMarginLeft - m_iMarginRight;
    iHeight = a_rcRect.m_iHeight - m_iMarginTop - m_iMarginBottom;

    if (m_apFunctions[Function_Alpha] || m_apFunctions[Function_Size]) {
        TGUIRectangle oOffset(0, 0, 0, 0);
        TGUIColour oColour;

        if (m_apFunctions[Function_Alpha]) {
            // Through a byte local: the clamped value is read back as its low byte.
            TUINT8 uiAlpha = ComputeAlphaFunction(a_pDisplayContext->m_fTime);
            oColour.m_uiAlpha = uiAlpha;
        }
        if (m_apFunctions[Function_Size]) {
            ComputeSizeFunction(a_pDisplayContext->m_fTime, oOffset);
        }

        iLeftX -= oOffset.GetWidth();
        iRightX += oOffset.GetWidth();

        TGUIRectangle oRect;

        if (iLeftWidth >= 0) {
            oRect.Set(iLeftX, iY, iLeftWidth, iHeight);
            m_aElements[Element_Left].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        }
        if (iMiddleWidth >= 0) {
            oRect.Set(iMiddleX, iY, iMiddleWidth, iHeight);
            m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        }
        if (iRightWidth >= 0) {
            oRect.Set(iRightX, iY, iRightWidth, iHeight);
            m_aElements[Element_Right].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        }
    } else {
        TGUIRectangle oRect;
        if (iLeftWidth > 0) {
            oRect.Set(iLeftX, iY, iLeftWidth, iHeight);
            m_aElements[Element_Left].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iMiddleWidth > 0) {
            oRect.Set(iMiddleX, iY, iMiddleWidth, iHeight);
            m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iRightWidth > 0) {
            oRect.Set(iRightX, iY, iRightWidth, iHeight);
            m_aElements[Element_Right].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
    }
}

void TGUIHorizontalTripletComponent::CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rHeight,
                                                         TINT &a_rLeftWidth, TINT &a_rMiddleWidth,
                                                         TINT &a_rRightWidth) const
{
    Dimensions aDimensions[Element_NUMOF];

    for (TINT i = 0; i < Element_NUMOF; i++) {
        m_aElements[i].GetPreferredSize(a_pParameters, aDimensions[i].m_iWidth, aDimensions[i].m_iHeight);
    }

    a_rHeight = TMath::Max(aDimensions[Element_Left].m_iHeight,
                           TMath::Max(aDimensions[Element_Right].m_iHeight, aDimensions[Element_Middle].m_iHeight));
    a_rLeftWidth = aDimensions[Element_Left].m_iWidth;
    a_rMiddleWidth = aDimensions[Element_Middle].m_iWidth;
    a_rRightWidth = aDimensions[Element_Right].m_iWidth;
}

TClass TGUIHorizontalTripletComponent::ms_oClass(
    "TGUIHorizontalTripletComponent", &TGUIComponent::ms_oClass,
    TGUIHorizontalTripletComponent::CreateTObject, TGUIHorizontalTripletComponent::CreateTObjectInPlace,
    TGUIHorizontalTripletComponent::InitialiseClass, TGUIHorizontalTripletComponent::DeinitialiseClass,
    0x10000, sizeof(TGUIHorizontalTripletComponent), 4);

TGUIComponentInfo TGUIHorizontalTripletComponent::ms_component_info;

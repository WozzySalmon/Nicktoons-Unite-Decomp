// Unit 0x7F280CDC-0x7F2817AC (was game/Unk7F280CDC.cpp):
// TGUIVerticalTripletComponent (include/game/TGUIVerticalTripletComponent.h).

#include <new>

#include "game/TGUIVerticalTripletComponent.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIManager.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"

inline void *TGUIVerticalTripletComponent::operator new(TUINT a_uiSize)
{
    return Unk7F265318(a_uiSize);
}

inline void *TGUIVerticalTripletComponent::operator new(TUINT, void *a_pPlace)
{
    return a_pPlace;
}

TClass *TGUIVerticalTripletComponent::GetClass() const
{
    return &ms_oClass;
}

TObject *TGUIVerticalTripletComponent::CreateTObject()
{
    return new TGUIVerticalTripletComponent();
}

TObject *TGUIVerticalTripletComponent::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) TGUIVerticalTripletComponent();
}

const TGUIComponentInfo *TGUIVerticalTripletComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

TGUIVerticalTripletComponent::TGUIVerticalTripletComponent()
{
}

TGUIVerticalTripletComponent::TGUIVerticalTripletComponent(const TGUIVerticalTripletComponent &a_rcOther)
    : TGUIComponent(a_rcOther)
{
    CopyElements(m_aElements, a_rcOther.m_aElements, Element_NUMOF);
}

TGUIVerticalTripletComponent::~TGUIVerticalTripletComponent()
{
}

void TGUIVerticalTripletComponent::InitialiseClass()
{
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "top", TNULL);
        ms_component_info.AddElementName(oName);
    }
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "middle", TNULL);
        ms_component_info.AddElementName(oName);
    }
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "bottom", TNULL);
        ms_component_info.AddElementName(oName);
    }
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIVerticalTripletComponent", TNULL);
        ms_component_info.SetComponentName(oName);
    }
    {
        TPString8 oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "3x1 Vertical Stretch", TNULL);
        ms_component_info.SetComponentLabel(oName);
    }
    TGUIManager::AddComponentClass(&ms_component_info);
}

void TGUIVerticalTripletComponent::DeinitialiseClass()
{
    ms_component_info.Clear();
}

TGUIVerticalTripletComponent *TGUIVerticalTripletComponent::Clone() const
{
    return new TGUIVerticalTripletComponent(*this);
}

TBOOL TGUIVerticalTripletComponent::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const
{
    TINT iWidth = 0;
    TINT iTopHeight = 0;
    TINT iMiddleHeight = 0;
    TINT iBottomHeight = 0;
    CalculateDimensions(a_pParameters, iWidth, iTopHeight, iMiddleHeight, iBottomHeight);

    a_rWidth = iWidth + m_iMarginLeft + m_iMarginRight;
    a_rHeight = iTopHeight + iMiddleHeight + iBottomHeight + m_iMarginTop + m_iMarginBottom;
    return TTRUE;
}

void TGUIVerticalTripletComponent::Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const
{
    TINT iWidth = 0;
    TINT iTopHeight = 0;
    TINT iMiddleHeight = 0;
    TINT iBottomHeight = 0;
    CalculateDimensions(a_pParameters, iWidth, iTopHeight, iMiddleHeight, iBottomHeight);

    TINT iAvailable = a_rcRect.m_iHeight - m_iMarginTop - m_iMarginBottom;
    if (iTopHeight + iBottomHeight > iAvailable) {
        TINT iSides = iTopHeight + iBottomHeight;
        iTopHeight = TINT(TFLOAT(iTopHeight) * (TFLOAT(iAvailable) / TFLOAT(iSides)));
        iBottomHeight = iAvailable - iTopHeight;
    }

    iMiddleHeight = a_rcRect.m_iHeight - iTopHeight - iBottomHeight - m_iMarginTop - m_iMarginBottom;
    iWidth = a_rcRect.m_iWidth - m_iMarginLeft - m_iMarginRight;

    TINT iX = a_rcRect.m_iX + m_iMarginLeft;
    TINT iTopY = a_rcRect.m_iY + m_iMarginTop;
    TINT iMiddleY = iTopY + iTopHeight;
    TINT iBottomY = a_rcRect.m_iY + a_rcRect.m_iHeight - iBottomHeight - m_iMarginBottom;

    if (!m_apFunctions[Function_Alpha] && !m_apFunctions[Function_Size]) {
        if (iTopHeight > 0) {
            TGUIRectangle oRect(iX, iTopY, iWidth, iTopHeight);
            m_aElements[Element_Top].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iMiddleHeight > 0) {
            TGUIRectangle oRect(iX, iMiddleY, iWidth, iMiddleHeight);
            m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iBottomHeight > 0) {
            TGUIRectangle oRect(iX, iBottomY, iWidth, iBottomHeight);
            m_aElements[Element_Bottom].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        return;
    }

    TGUIRectangle oOffset(0, 0, 0, 0);
    TGUIColour oColour;

    if (m_apFunctions[Function_Alpha]) {
        TGUIFunction *pFunction = m_apFunctions[Function_Alpha];
        TINT iAlpha = TINT((pFunction->ComputeNormalised(a_pDisplayContext->m_fTime * pFunction->m_fFrequency + pFunction->m_fPhase) * pFunction->m_fScale + pFunction->m_fOffset) * 255.0f);
        TMath::Unk7F28FCA0(iAlpha, 0, 255);
        oColour = TGUIColour(0xFF, 0xFF, 0xFF, TUINT8(iAlpha));
    }

    if (m_apFunctions[Function_Size]) {
        TGUIFunction *pFunction = m_apFunctions[Function_Size];
        TINT iSize = TINT(pFunction->ComputeNormalised(a_pDisplayContext->m_fTime * pFunction->m_fFrequency + pFunction->m_fPhase) * pFunction->m_fScale + pFunction->m_fOffset);
        oOffset.Set(-iSize / 2, -iSize / 2, iSize, iSize);
    }

    iBottomY += oOffset.m_iHeight;
    iTopY -= oOffset.m_iHeight;

    if (iTopHeight > 0) {
        TGUIRectangle oRect(iX, iTopY, iWidth, iTopHeight);
        m_aElements[Element_Top].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
    }
    if (iMiddleHeight > 0) {
        TGUIRectangle oRect(iX, iMiddleY, iWidth, iMiddleHeight);
        m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
    }
    if (iBottomHeight > 0) {
        TGUIRectangle oRect(iX, iBottomY, iWidth, iBottomHeight);
        m_aElements[Element_Bottom].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
    }
}

void TGUIVerticalTripletComponent::CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rTopHeight, TINT &a_rMiddleHeight, TINT &a_rBottomHeight) const
{
    TINT aSizes[Element_NUMOF][2];

    for (TINT i = 0; i < Element_NUMOF; i++) {
        m_aElements[i].GetPreferredSize(a_pParameters, aSizes[i][0], aSizes[i][1]);
    }

    a_rWidth = TMath::Max(aSizes[Element_Top][0], TMath::Max(aSizes[Element_Bottom][0], aSizes[Element_Middle][0]));
    a_rTopHeight = aSizes[Element_Top][1];
    a_rMiddleHeight = aSizes[Element_Middle][1];
    a_rBottomHeight = aSizes[Element_Bottom][1];
}

TClass TGUIVerticalTripletComponent::ms_oClass("TGUIVerticalTripletComponent", &TGUIComponent::ms_oClass, TGUIVerticalTripletComponent::CreateTObject,
                                               TGUIVerticalTripletComponent::CreateTObjectInPlace, TGUIVerticalTripletComponent::InitialiseClass,
                                               TGUIVerticalTripletComponent::DeinitialiseClass, 0x10000, sizeof(TGUIVerticalTripletComponent), 4);
TGUIComponentInfo TGUIVerticalTripletComponent::ms_component_info;

// Unit 0x7F27F8F4-0x7F2804F8 (was game/Unk7F27F8F4.cpp):
// TGUIStretch5x1Component (include/toshi/TGUIStretch5x1Component.h), as in
// OpenBarnyard's TGUI/TGUIStretch5x1Component.cpp.

#include <new>
#include "toshi/TGUIStretch5x1Component.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"

TClass *TGUIStretch5x1Component::GetClass() const { return &ms_oClass; }

TObject *TGUIStretch5x1Component::CreateTObject() { return new TGUIStretch5x1Component(); }

TObject *TGUIStretch5x1Component::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) TGUIStretch5x1Component(); }

TGUIStretch5x1Component::TGUIStretch5x1Component() {}

TGUIStretch5x1Component::TGUIStretch5x1Component(const TGUIStretch5x1Component &a_rcOther)
    : TGUIComponent(a_rcOther)
{
    CopyElements(m_aElements, a_rcOther.m_aElements, Element_NUMOF);
}

TGUIStretch5x1Component::~TGUIStretch5x1Component() {}

TGUIStretch5x1Component *TGUIStretch5x1Component::Clone() const
{
    return new TGUIStretch5x1Component(*this);
}

void TGUIStretch5x1Component::InitialiseClass()
{
    ms_component_info.AddElementName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "top"));
    ms_component_info.AddElementName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "upper"));
    ms_component_info.AddElementName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "middle"));
    ms_component_info.AddElementName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "lower"));
    ms_component_info.AddElementName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "bottom"));
    ms_component_info.SetComponentName(TPString8::Create(TUnk80196050::GetTPString8Pool(), "TGUIStretch5x1Component"));
    ms_component_info.SetComponentLabel(TPString8::Create(TUnk80196050::GetTPString8Pool(), "5x1 Vertical Stretch"));
    TGUIManager::AddComponentClass(&ms_component_info);
}

void TGUIStretch5x1Component::DeinitialiseClass()
{
    ms_component_info.Clear();
}

const TGUIComponentInfo *TGUIStretch5x1Component::GetComponentInfo() const
{
    return &ms_component_info;
}

TBOOL TGUIStretch5x1Component::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight,
                                                TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const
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

void TGUIStretch5x1Component::CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rWidth,
                                                  TINT &a_rTopHeight, TINT &a_rMiddleHeight,
                                                  TINT &a_rBottomHeight) const
{
    TINT aSizes[Element_NUMOF][2];

    for (TINT i = 0; i < Element_NUMOF; i++) {
        m_aElements[i].GetPreferredSize(a_pParameters, aSizes[i][0], aSizes[i][1]);
    }

    a_rWidth = TMath::Max(aSizes[Element_Top][0],
                          TMath::Max(aSizes[Element_Bottom][0], aSizes[Element_Middle][0]));
    a_rTopHeight = aSizes[Element_Top][1];
    a_rMiddleHeight = aSizes[Element_Middle][1];
    a_rBottomHeight = aSizes[Element_Bottom][1];
}

void TGUIStretch5x1Component::Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters,
                                    const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const
{
    TINT iWidth = 0;
    TINT iTopHeight = 0;
    TINT iMiddleHeight = 0;
    TINT iBottomHeight = 0;

    CalculateDimensions(a_pParameters, iWidth, iTopHeight, iMiddleHeight, iBottomHeight);

    // The top and bottom elements shrink proportionally if they don't fit.
    TINT iAvailable = a_rcRect.m_iHeight - m_iMarginTop - m_iMarginBottom;
    if (iTopHeight + iBottomHeight > iAvailable) {
        TINT iSides = iTopHeight + iBottomHeight;
        TFLOAT fRatio = TFLOAT(iAvailable) / TFLOAT(iSides);
        iTopHeight = TINT(TFLOAT(iTopHeight) * fRatio);
        iBottomHeight = iAvailable - iTopHeight;
    }

    TINT iSpace = a_rcRect.m_iHeight - iTopHeight - iMiddleHeight - iBottomHeight - m_iMarginTop - m_iMarginBottom;
    TINT iUpperHeight = iSpace / 2;
    TINT iLowerHeight = iSpace - iUpperHeight;

    TINT iTopY = a_rcRect.m_iY + m_iMarginTop;
    TINT iUpperY = iTopY + iTopHeight;
    TINT iMiddleY = iUpperY + iUpperHeight;
    TINT iLowerY = iMiddleY + iMiddleHeight;
    TINT iBottomY = a_rcRect.m_iY + a_rcRect.m_iHeight - iBottomHeight - m_iMarginBottom;
    TINT iX = a_rcRect.m_iX + m_iMarginLeft;
    iWidth = a_rcRect.m_iWidth - m_iMarginLeft - m_iMarginRight;

    if (!m_apFunctions[Function_Alpha] && !m_apFunctions[Function_Size]) {
        if (iTopHeight > 0) {
            TGUIRectangle oRect(iX, iTopY, iWidth, iTopHeight);
            m_aElements[Element_Top].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iUpperHeight > 0) {
            TGUIRectangle oRect(iX, iUpperY, iWidth, iUpperHeight);
            m_aElements[Element_Upper].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iMiddleHeight > 0) {
            TGUIRectangle oRect(iX, iMiddleY, iWidth, iMiddleHeight);
            m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iLowerHeight > 0) {
            TGUIRectangle oRect(iX, iLowerY, iWidth, iLowerHeight);
            m_aElements[Element_Lower].Paint(a_pDisplayContext, a_pParameters, &oRect);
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
        TINT iAlpha = TUINT8(TINT(m_apFunctions[Function_Alpha]->Compute(a_pDisplayContext->m_fTime) * 255.0f));
        TMath::Unk7F28FCA0(iAlpha, 0, 255);
        oColour.m_uiAlpha = TUINT8(iAlpha);
    }

    if (m_apFunctions[Function_Size]) {
        TINT iSize = TINT(m_apFunctions[Function_Size]->Compute(a_pDisplayContext->m_fTime));
        oOffset.Set(-iSize / 2, -iSize / 2, iSize, iSize);
    }

    iTopY -= oOffset.m_iHeight;
    iBottomY += oOffset.m_iHeight;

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

TClass TGUIStretch5x1Component::ms_oClass("TGUIStretch5x1Component", &TGUIComponent::ms_oClass,
                                          TGUIStretch5x1Component::CreateTObject,
                                          TGUIStretch5x1Component::CreateTObjectInPlace,
                                          TGUIStretch5x1Component::InitialiseClass,
                                          TGUIStretch5x1Component::DeinitialiseClass, 0x10000,
                                          sizeof(TGUIStretch5x1Component), 4);

TGUIComponentInfo TGUIStretch5x1Component::ms_component_info;

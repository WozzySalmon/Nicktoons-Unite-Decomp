// Unit 0x7F27C82C-0x7F27DB0C (was game/TGUIFrameComponent.cpp): TGUIFrameComponent
// (include/toshi/TGUIFrameComponent.h), the "3x3 Frame" GUI component.
#include <new>

#include "toshi/TGUIFrameComponent.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIStyle.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"

TClass TGUIFrameComponent::ms_oClass("TGUIFrameComponent", &TGUIComponent::ms_oClass, TGUIFrameComponent::CreateTObject, TGUIFrameComponent::CreateTObjectInPlace,
                                       TGUIFrameComponent::InitialiseClass, TGUIFrameComponent::DeinitialiseClass, 0x10000,
                                       sizeof(TGUIFrameComponent), 4);

TGUIComponentInfo TGUIFrameComponent::ms_component_info;

// ---------------------------------------------------------------------------
// Class registration (OpenBarnyard's TGUI/TGUIFrameComponent.cpp)
// ---------------------------------------------------------------------------

TClass *TGUIFrameComponent::GetClass() const
{
    return &ms_oClass;
}

TObject *TGUIFrameComponent::CreateTObject()
{
    return new TGUIFrameComponent();
}

TObject *TGUIFrameComponent::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) TGUIFrameComponent();
}

const TGUIComponentInfo *TGUIFrameComponent::GetComponentInfo() const
{
    return &ms_component_info;
}

TGUIFrameComponent::TGUIFrameComponent()
{
}

TGUIFrameComponent::TGUIFrameComponent(const TGUIFrameComponent &a_rcOther)
    : TGUIComponent(a_rcOther)
{
    CopyElements(m_aElements, a_rcOther.m_aElements, Element_NUMOF);
}

TGUIFrameComponent::~TGUIFrameComponent()
{
}

void TGUIFrameComponent::InitialiseClass()
{
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "topleft", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "topright", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "bottomleft", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "bottomright", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "top", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "bottom", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "left", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "right", 0));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "middle", 0));
    ms_component_info.SetComponentName(TPString8::Create(TStringPools::GetTPString8Pool(), "TGUIFrameComponent", 0));
    ms_component_info.SetComponentLabel(TPString8::Create(TStringPools::GetTPString8Pool(), "3x3 Frame", 0));

    TGUIManager::AddComponentClass(&ms_component_info);
}

void TGUIFrameComponent::DeinitialiseClass()
{
    ms_component_info.Clear();
}

TGUIFrameComponent *TGUIFrameComponent::Clone() const
{
    return new TGUIFrameComponent(*this);
}

TBOOL TGUIFrameComponent::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const
{
    Cache oCache;
    CalculateDimensions(a_pParameters, &oCache);

    if (m_bOptimise) {
        CalculateOptimisedSize(a_pParameters, a_rWidth, a_rHeight);
        a_rWidth += m_iMarginLeft + m_iMarginRight;
        a_rHeight += m_iMarginTop + m_iMarginBottom;
    }
    else {
        a_rWidth = oCache.m_uiLeftWidth + oCache.m_uiRightWidth + m_iMarginLeft + m_iMarginRight;
        a_rHeight = oCache.m_uiTopHeight + oCache.m_uiBottomHeight + m_iMarginTop + m_iMarginBottom;
    }

    return TTRUE;
}

void TGUIFrameComponent::Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const
{
    Cache *pCache = static_cast<Cache *>(a_pCache->GetData(this));

    if (!pCache) {
        pCache = new Cache();
        CalculateDimensions(a_pParameters, pCache);
        a_pCache->SetData(this, pCache);

        pCache->m_uiMiddleWidth = (TUINT16)TMath::Max(0, a_rcRect.m_iWidth - pCache->m_uiLeftWidth - pCache->m_uiRightWidth - m_iMarginLeft - m_iMarginRight);
        pCache->m_uiMiddleHeight = (TUINT16)TMath::Max(0, a_rcRect.m_iHeight - pCache->m_uiTopHeight - pCache->m_uiBottomHeight - m_iMarginTop - m_iMarginBottom);
    }

    TINT iLeftX = a_rcRect.m_iX + m_iMarginLeft;
    TINT iRightX = a_rcRect.m_iX + a_rcRect.m_iWidth - pCache->m_uiRightWidth - m_iMarginRight;
    TINT iTopY = a_rcRect.m_iY + m_iMarginTop;
    TINT iBottomY = a_rcRect.m_iY + a_rcRect.m_iHeight - pCache->m_uiBottomHeight - m_iMarginBottom;
    TINT iMiddleX = a_rcRect.m_iX + pCache->m_uiLeftWidth + m_iMarginLeft;
    TINT iMiddleY = a_rcRect.m_iY + pCache->m_uiTopHeight + m_iMarginTop;

    TGUIRectangle oRect;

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

        oRect.Set(iLeftX, iTopY, pCache->m_uiLeftWidth, pCache->m_uiTopHeight);
        m_aElements[Element_TopLeft].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iMiddleX, iTopY, pCache->m_uiMiddleWidth, pCache->m_uiTopHeight);
        m_aElements[Element_Top].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iRightX, iTopY, pCache->m_uiRightWidth, pCache->m_uiTopHeight);
        m_aElements[Element_TopRight].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iLeftX, iMiddleY, pCache->m_uiLeftWidth, pCache->m_uiMiddleHeight);
        m_aElements[Element_Left].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iMiddleX, iMiddleY, pCache->m_uiMiddleWidth, pCache->m_uiMiddleHeight);
        m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iRightX, iMiddleY, pCache->m_uiRightWidth, pCache->m_uiMiddleHeight);
        m_aElements[Element_Right].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iLeftX, iBottomY, pCache->m_uiLeftWidth, pCache->m_uiBottomHeight);
        m_aElements[Element_BottomLeft].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iMiddleX, iBottomY, pCache->m_uiMiddleWidth, pCache->m_uiBottomHeight);
        m_aElements[Element_Bottom].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        oRect.Set(iRightX, iBottomY, pCache->m_uiRightWidth, pCache->m_uiBottomHeight);
        m_aElements[Element_BottomRight].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
    } else {
        oRect.Set(iLeftX, iTopY, pCache->m_uiLeftWidth, pCache->m_uiTopHeight);
        m_aElements[Element_TopLeft].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iMiddleX, iTopY, pCache->m_uiMiddleWidth, pCache->m_uiTopHeight);
        m_aElements[Element_Top].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iRightX, iTopY, pCache->m_uiRightWidth, pCache->m_uiTopHeight);
        m_aElements[Element_TopRight].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iLeftX, iMiddleY, pCache->m_uiLeftWidth, pCache->m_uiMiddleHeight);
        m_aElements[Element_Left].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iMiddleX, iMiddleY, pCache->m_uiMiddleWidth, pCache->m_uiMiddleHeight);
        m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iRightX, iMiddleY, pCache->m_uiRightWidth, pCache->m_uiMiddleHeight);
        m_aElements[Element_Right].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iLeftX, iBottomY, pCache->m_uiLeftWidth, pCache->m_uiBottomHeight);
        m_aElements[Element_BottomLeft].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iMiddleX, iBottomY, pCache->m_uiMiddleWidth, pCache->m_uiBottomHeight);
        m_aElements[Element_Bottom].Paint(a_pDisplayContext, a_pParameters, &oRect);
        oRect.Set(iRightX, iBottomY, pCache->m_uiRightWidth, pCache->m_uiBottomHeight);
        m_aElements[Element_BottomRight].Paint(a_pDisplayContext, a_pParameters, &oRect);
    }
}

void TGUIFrameComponent::CalculateOptimisedSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight) const
{
    struct Size {
        TINT m_iWidth;
        TINT m_iHeight;
    } aSizes[Element_NUMOF];

    for (TINT i = 0; i < Element_NUMOF; i++) {
        m_aElements[i].GetPreferredSize(a_pParameters, aSizes[i].m_iWidth, aSizes[i].m_iHeight);
    }

    TINT iNumColumns = 0;

    if (aSizes[Element_Top].m_iWidth > 0) {
        TINT iSpace = TMath::Max(0, a_rWidth - aSizes[Element_TopLeft].m_iWidth - aSizes[Element_TopRight].m_iWidth);
        iNumColumns = (TINT)((TFLOAT)iSpace / (TFLOAT)aSizes[Element_Top].m_iWidth) + 1;
    }

    TINT iNumRows = 0;

    if (aSizes[Element_Left].m_iHeight > 0) {
        TINT iSpace = TMath::Max(0, a_rHeight - aSizes[Element_TopLeft].m_iHeight - aSizes[Element_BottomLeft].m_iHeight);
        iNumRows = (TINT)((TFLOAT)iSpace / (TFLOAT)aSizes[Element_Left].m_iHeight) + 1;
    }

    // Both sums are taken before either store: the row height read for the
    // second stays in a register past the store through a_rWidth.
    TINT iWidth = aSizes[Element_TopLeft].m_iWidth + aSizes[Element_TopRight].m_iWidth + iNumColumns * aSizes[Element_Top].m_iWidth;
    TINT iHeight = aSizes[Element_TopLeft].m_iHeight + aSizes[Element_BottomLeft].m_iHeight + iNumRows * aSizes[Element_Left].m_iHeight;
    a_rWidth = iWidth;
    a_rHeight = iHeight;
}

void TGUIFrameComponent::CalculateDimensions(PPropertyValue *a_pParameters, Cache *a_pCache) const
{
    Cache &rCache = *a_pCache;
    struct Size {
        TINT m_iWidth;
        TINT m_iHeight;
    } aSizes[Element_NUMOF];

    for (TINT i = 0; i < Element_NUMOF; i++) {
        m_aElements[i].GetPreferredSize(a_pParameters, aSizes[i].m_iWidth, aSizes[i].m_iHeight);
    }

    rCache.m_uiTopHeight = (TUINT16)TMath::Max(aSizes[Element_TopLeft].m_iHeight, TMath::Max(aSizes[Element_TopRight].m_iHeight, aSizes[Element_Top].m_iHeight));
    rCache.m_uiBottomHeight = (TUINT16)TMath::Max(aSizes[Element_BottomLeft].m_iHeight, TMath::Max(aSizes[Element_BottomRight].m_iHeight, aSizes[Element_Bottom].m_iHeight));
    rCache.m_uiLeftWidth = (TUINT16)TMath::Max(aSizes[Element_TopLeft].m_iWidth, TMath::Max(aSizes[Element_BottomLeft].m_iWidth, aSizes[Element_Left].m_iWidth));
    rCache.m_uiRightWidth = (TUINT16)TMath::Max(aSizes[Element_TopRight].m_iWidth, TMath::Max(aSizes[Element_BottomRight].m_iWidth, aSizes[Element_Right].m_iWidth));

    rCache.m_uiMiddleWidth = (TUINT16)TMath::Max(0, TMath::Max(aSizes[Element_Top].m_iWidth, TMath::Max(aSizes[Element_Bottom].m_iWidth, aSizes[Element_Middle].m_iWidth)) - m_iMarginLeft - m_iMarginRight);
    rCache.m_uiMiddleHeight = (TUINT16)TMath::Max(0, TMath::Max(aSizes[Element_Left].m_iWidth, TMath::Max(aSizes[Element_Right].m_iWidth, aSizes[Element_Middle].m_iWidth)) - m_iMarginTop - m_iMarginBottom);
}

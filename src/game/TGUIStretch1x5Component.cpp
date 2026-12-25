// Unit 0x7F27ECA8-0x7F27F8F4 (was game/TGUIStretch1x5Component.cpp):
// TGUIStretch1x5Component (include/toshi/TGUIStretch1x5Component.h), as in
// OpenBarnyard's Toshi/Source/TGUI/TGUIStretch1x5Component.cpp.

#include <new>

#include "toshi/TGUIStretch1x5Component.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TClass.h"

// TGUIStretch1x5Component's class registration.
TClass *TGUIStretch1x5Component::GetClass() const
{
    return &ms_oClass;
}

TObject *TGUIStretch1x5Component::CreateTObject()
{
    return new TGUIStretch1x5Component();
}

TObject *TGUIStretch1x5Component::CreateTObjectInPlace(void *a_pPtr)
{
    return new (a_pPtr) TGUIStretch1x5Component();
}

const TGUIComponentInfo *TGUIStretch1x5Component::GetComponentInfo() const
{
    return &ms_component_info;
}

TGUIStretch1x5Component::TGUIStretch1x5Component()
{
}

TGUIStretch1x5Component::TGUIStretch1x5Component(const TGUIStretch1x5Component &a_rcOther)
    : TGUIComponent(a_rcOther)
{
    CopyElements(m_aElements, a_rcOther.m_aElements, Element_NUMOF);
}

TGUIStretch1x5Component::~TGUIStretch1x5Component()
{
}

void TGUIStretch1x5Component::InitialiseClass()
{
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "left"));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "leftish"));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "middle"));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "rightish"));
    ms_component_info.AddElementName(TPString8::Create(TStringPools::GetTPString8Pool(), "right"));
    ms_component_info.SetComponentName(TPString8::Create(TStringPools::GetTPString8Pool(), "TGUIStretch1x5Component"));
    ms_component_info.SetComponentLabel(TPString8::Create(TStringPools::GetTPString8Pool(), "1x5 Horizontal Stretch"));

    TGUIManager::AddComponentClass(&ms_component_info);
}

void TGUIStretch1x5Component::DeinitialiseClass()
{
    ms_component_info.Clear();
}

TGUIStretch1x5Component *TGUIStretch1x5Component::Clone() const
{
    return new TGUIStretch1x5Component(*this);
}

TBOOL TGUIStretch1x5Component::GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const
{
    TINT iHeight = 0;
    TINT iLeftWidth = 0;
    TINT iMiddleWidth = 0;
    TINT iRightWidth = 0;
    CalculateDimensions(a_pParameters, iHeight, iLeftWidth, iMiddleWidth, iRightWidth);

    a_rWidth = iLeftWidth + iMiddleWidth + iRightWidth + m_iMarginLeft + m_iMarginBottom;
    a_rHeight = iHeight + m_iMarginTop + m_iMarginRight;

    return TTRUE;
}

void TGUIStretch1x5Component::Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const
{
    TINT iHeight = 0;
    TINT iLeftWidth = 0;
    TINT iMiddleWidth = 0;
    TINT iRightWidth = 0;
    CalculateDimensions(a_pParameters, iHeight, iLeftWidth, iMiddleWidth, iRightWidth);

    TINT iAvailable = a_rcRect.m_iWidth - m_iMarginLeft - m_iMarginRight;

    if (iLeftWidth + iRightWidth > iAvailable) {
        TFLOAT fScale = TFLOAT(iAvailable) / TFLOAT(iLeftWidth + iRightWidth);
        iLeftWidth = TINT(TFLOAT(iLeftWidth) * fScale);
        iRightWidth = iAvailable - iLeftWidth;
    }

    TINT iSpace = a_rcRect.m_iWidth - iLeftWidth - iMiddleWidth - iRightWidth - m_iMarginLeft - m_iMarginRight;
    TINT iLeftishWidth = iSpace / 2;
    TINT iRightishWidth = iSpace - iLeftishWidth;

    TINT iY = a_rcRect.m_iY + m_iMarginTop;
    iHeight = a_rcRect.m_iHeight - m_iMarginTop - m_iMarginBottom;
    TINT iLeftX = a_rcRect.m_iX + m_iMarginLeft;
    TINT iLeftishX = iLeftX + iLeftWidth;
    TINT iMiddleX = iLeftishX + iLeftishWidth;
    TINT iRightishX = iMiddleX + iMiddleWidth;
    TINT iRightX = a_rcRect.m_iX + a_rcRect.m_iWidth - iRightWidth - m_iMarginRight;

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

        // The original moves the sides by the offset's height here, not its width.
        iLeftX -= oOffset.GetHeight();
        iRightX += oOffset.GetHeight();

        TGUIRectangle oRect;

        if (iLeftWidth >= 0) {
            oRect.Set(iLeftX, iY, iLeftWidth, iHeight);
            m_aElements[Element_Left].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        }
        if (iLeftishWidth >= 0) {
            oRect.Set(iLeftishX, iY, iLeftishWidth, iHeight);
            m_aElements[Element_Leftish].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        }
        if (iMiddleWidth >= 0) {
            oRect.Set(iMiddleX, iY, iMiddleWidth, iHeight);
            m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
        }
        if (iRightishWidth >= 0) {
            oRect.Set(iRightishX, iY, iRightishWidth, iHeight);
            m_aElements[Element_Rightish].Paint(a_pDisplayContext, a_pParameters, &oRect, &oOffset, oColour);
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
        if (iLeftishWidth > 0) {
            oRect.Set(iLeftishX, iY, iLeftishWidth, iHeight);
            m_aElements[Element_Leftish].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iMiddleWidth > 0) {
            oRect.Set(iMiddleX, iY, iMiddleWidth, iHeight);
            m_aElements[Element_Middle].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iRightishWidth > 0) {
            oRect.Set(iRightishX, iY, iRightishWidth, iHeight);
            m_aElements[Element_Rightish].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
        if (iRightWidth > 0) {
            oRect.Set(iRightX, iY, iRightWidth, iHeight);
            m_aElements[Element_Right].Paint(a_pDisplayContext, a_pParameters, &oRect);
        }
    }
}

void TGUIStretch1x5Component::CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rHeight, TINT &a_rLeftWidth, TINT &a_rMiddleWidth, TINT &a_rRightWidth) const
{
    TINT i;
    TINT aSizes[Element_NUMOF][2];

    for (i = 0; i < Element_NUMOF; i++)
        m_aElements[i].GetPreferredSize(a_pParameters, aSizes[i][0], aSizes[i][1]);

    a_rHeight = TMath::Max(aSizes[Element_Left][1], TMath::Max(aSizes[Element_Right][1], aSizes[Element_Middle][1]));
    a_rLeftWidth = aSizes[Element_Left][0];
    a_rMiddleWidth = aSizes[Element_Middle][0];
    a_rRightWidth = aSizes[Element_Right][0];
}

TClass TGUIStretch1x5Component::ms_oClass("TGUIStretch1x5Component", &TGUIComponent::ms_oClass, TGUIStretch1x5Component::CreateTObject,
                                          TGUIStretch1x5Component::CreateTObjectInPlace, TGUIStretch1x5Component::InitialiseClass,
                                          TGUIStretch1x5Component::DeinitialiseClass, 0x10000, sizeof(TGUIStretch1x5Component), 4);
TGUIComponentInfo TGUIStretch1x5Component::ms_component_info;

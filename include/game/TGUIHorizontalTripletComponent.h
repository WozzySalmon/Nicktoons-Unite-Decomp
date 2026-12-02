#ifndef GAME_TGUIHORIZONTALTRIPLETCOMPONENT_H
#define GAME_TGUIHORIZONTALTRIPLETCOMPONENT_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"

// The "1x3 Horizontal Stretch" component (OpenBarnyard's
// TGUI/TGUIHorizontalTripletComponent.h): the left and the right element keep
// their widths (shrinking proportionally when the rectangle is too narrow)
// and the middle element fills the rest. The code is in
// src/game/TGUIHorizontalTripletComponent.cpp.
class TGUIHorizontalTripletComponent : public TGUIComponent {
    TDECLARE_CLASS();

public:
    enum Element {
        Element_Left,
        Element_Middle,
        Element_Right,
        Element_NUMOF
    };

    // The GUI objects are allocated with TGUINew/TGUIDelete in
    // OpenBarnyard's TGUIMemory (toshi/TGUIMemory.h).
    static TSTRIPPED void *operator new(TUINT a_uiSize);
    // Placement forms for CreateTObjectInPlace (the class operator new hides
    // the global one); the original linker dropped them as unused.
    static void *operator new(TUINT a_uiSize, void *a_pPlace) TSTRIPPED;
    static TSTRIPPED void operator delete(void *a_pMem);

    TGUIHorizontalTripletComponent();
    TGUIHorizontalTripletComponent(const TGUIHorizontalTripletComponent &a_rcOther);
    virtual ~TGUIHorizontalTripletComponent();

    virtual TGUIHorizontalTripletComponent *Clone() const;
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight,
                                   TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const;
    virtual const TGUIComponentInfo *GetComponentInfo() const;
    virtual TGUIElement *GetElements();
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters,
                       const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const;

    // OpenBarnyard notes that these two are inlined into Paint in Nicktoons.
    TSTRIPPED TINT ComputeAlphaFunction(TFLOAT a_fTime) const;
    TSTRIPPED void ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const;

    static TGUIComponentInfo ms_component_info;

protected:
    // The height (of the tallest element) and the preferred widths.
    void CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rHeight, TINT &a_rLeftWidth,
                             TINT &a_rMiddleWidth, TINT &a_rRightWidth) const;

private:
    // The preferred width and height of one element, interleaved in
    // CalculateDimensions' stack frame.
    struct Dimensions {
        TINT m_iWidth;
        TINT m_iHeight;
    };

    TGUIElement m_aElements[Element_NUMOF]; // 0x20
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIHorizontalTripletComponent::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUIHorizontalTripletComponent::operator delete(void *a_pMem)
{
    TGUIDelete(a_pMem);
}

inline void *TGUIHorizontalTripletComponent::operator new(TUINT, void *a_pPlace)
{
    return a_pPlace;
}

inline TINT TGUIHorizontalTripletComponent::ComputeAlphaFunction(TFLOAT a_fTime) const
{
    TINT iAlpha = (TUINT8)(TINT)(m_apFunctions[Function_Alpha]->Compute(a_fTime) * 255.0f);
    TMath::Clip(iAlpha, 0, 255);
    return iAlpha;
}

inline void TGUIHorizontalTripletComponent::ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const
{
    TINT iSize = (TINT)m_apFunctions[Function_Size]->Compute(a_fTime);
    a_rOffset.m_iX = -iSize / 2;
    a_rOffset.m_iY = -iSize / 2;
    a_rOffset.m_iWidth = iSize;
    a_rOffset.m_iHeight = iSize;
}

// Inline: the original emits it after the static initialiser.
inline TGUIElement *TGUIHorizontalTripletComponent::GetElements() { return m_aElements; }

#endif

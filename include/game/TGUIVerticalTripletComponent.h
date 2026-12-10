#ifndef GAME_TGUIVERTICALTRIPLETCOMPONENT_H
#define GAME_TGUIVERTICALTRIPLETCOMPONENT_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"

// The "3x1 Vertical Stretch" component (OpenBarnyard's
// TGUI/TGUIVerticalTripletComponent.h): three elements stacked vertically;
// the top and the bottom keep their heights (shrinking proportionally when
// there is not enough room) and the middle fills the rest.
class TGUIVerticalTripletComponent : public TGUIComponent {
    TDECLARE_CLASS();

public:
    enum Element {
        Element_Top,
        Element_Middle,
        Element_Bottom,
        Element_NUMOF
    };

    // The game allocates components from TGUI's own pile (TGUINew).
    static TSTRIPPED void *operator new(TUINT a_uiSize);
    virtual ~TGUIVerticalTripletComponent();

    static void *operator new(TUINT a_uiSize, void *a_pPlace) TSTRIPPED;
    TSTRIPPED void operator delete(void *a_pThis);

    TGUIVerticalTripletComponent();
    TGUIVerticalTripletComponent(const TGUIVerticalTripletComponent &a_rcOther);

    virtual TGUIVerticalTripletComponent *Clone() const;
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const;
    virtual const TGUIComponentInfo *GetComponentInfo() const;
    virtual TGUIElement *GetElements() { return m_aElements; }
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const;

    // A virtual slot in this game (OpenBarnyard notes it as non-virtual in
    // JPOG). Slot 13.
    virtual void CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rTopHeight, TINT &a_rMiddleHeight, TINT &a_rBottomHeight) const;

    static TGUIComponentInfo ms_component_info;

private:
    // Inline helpers for the animated path of Paint.
    TSTRIPPED TINT ComputeAlphaFunction(TFLOAT a_fTime) const;
    TSTRIPPED void ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const;

    TGUIElement m_aElements[Element_NUMOF]; // 0x20
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIVerticalTripletComponent::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUIVerticalTripletComponent::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

inline TINT TGUIVerticalTripletComponent::ComputeAlphaFunction(TFLOAT a_fTime) const
{
    TINT iAlpha = (TUINT8)(TINT)(m_apFunctions[Function_Alpha]->Compute(a_fTime) * 255.0f);
    TMath::Clip(iAlpha, 0, 255);
    return iAlpha;
}

inline void TGUIVerticalTripletComponent::ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const
{
    TINT iSize = (TINT)m_apFunctions[Function_Size]->Compute(a_fTime);
    a_rOffset.m_iX = -iSize / 2;
    a_rOffset.m_iY = -iSize / 2;
    a_rOffset.m_iWidth = iSize;
    a_rOffset.m_iHeight = iSize;
}

#endif

#ifndef TOSHI_TGUISTRETCH1X5COMPONENT_H
#define TOSHI_TGUISTRETCH1X5COMPONENT_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"

// A component that stretches five elements across a rectangle, with the
// middle element keeping its width (OpenBarnyard's
// TGUI/TGUIStretch1x5Component.h). The code is in
// src/game/TGUIStretch1x5Component.cpp.
class TGUIStretch1x5Component : public TGUIComponent {
    TDECLARE_CLASS();

    // The components allocate from Toshi's pile and free through its
    // pile-aware function, as TGUIWindow's operator delete does.
    static TSTRIPPED void *operator new(TUINT a_uiSize);
    static TSTRIPPED void *operator new(TUINT a_uiSize, void *a_pPlace);
    TSTRIPPED void operator delete(void *a_pThis);

public:
    enum Element {
        Element_Left,
        Element_Leftish,
        Element_Middle,
        Element_Rightish,
        Element_Right,
        Element_NUMOF
    };

    TGUIStretch1x5Component();
    TGUIStretch1x5Component(const TGUIStretch1x5Component &a_rcOther);
    virtual ~TGUIStretch1x5Component();

    virtual TGUIStretch1x5Component *Clone() const;
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const;
    virtual const TGUIComponentInfo *GetComponentInfo() const;
    virtual TGUIElement *GetElements() { return m_aElements; }
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const;

    // TGUIComponent's helpers are inline in this game (OpenBarnyard's
    // TGUIComponent.cpp). TSTRIPPED keeps GCC from writing extra copies
    // after this unit's vtable.
    TSTRIPPED TINT ComputeAlphaFunction(TFLOAT a_fTime) const;
    TSTRIPPED void ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const;

protected:
    void CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rHeight, TINT &a_rLeftWidth, TINT &a_rMiddleWidth, TINT &a_rRightWidth) const;

public:
    static TGUIComponentInfo ms_component_info;

    TGUIElement m_aElements[Element_NUMOF]; // 0x20
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIStretch1x5Component::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUIStretch1x5Component::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

inline void *TGUIStretch1x5Component::operator new(TUINT, void *a_pPlace)
{
    return a_pPlace;
}

inline void TGUIStretch1x5Component::ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const
{
    TINT iSize = TINT(m_apFunctions[Function_Size]->Compute(a_fTime));

    a_rOffset.m_iX = -iSize / 2;
    a_rOffset.m_iY = -iSize / 2;
    a_rOffset.m_iWidth = iSize;
    a_rOffset.m_iHeight = iSize;
}

inline TINT TGUIStretch1x5Component::ComputeAlphaFunction(TFLOAT a_fTime) const
{
    TINT iAlpha = TUINT8(TINT(m_apFunctions[Function_Alpha]->Compute(a_fTime) * 255.0f));
    TMath::Clip(iAlpha, 0, 255);

    return iAlpha;
}

#endif
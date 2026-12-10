#ifndef TOSHI_TGUISTRETCH5X1COMPONENT_H
#define TOSHI_TGUISTRETCH5X1COMPONENT_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"

class TGUIDisplayContext;
class TGUIRectangle;
class PPropertyValue;

// The "5x1 Vertical Stretch" component (OpenBarnyard's
// TGUI/TGUIStretch5x1Component.h): five elements, of which the upper and
// lower ones fill the space around the middle element. The code is in
// src/toshi/TGUIStretch5x1Component.cpp.
class TGUIStretch5x1Component : public TGUIComponent {
    TDECLARE_CLASS();

public:
    enum Element {
        Element_Top,
        Element_Upper,
        Element_Middle,
        Element_Lower,
        Element_Bottom,
        Element_NUMOF
    };

    TGUIStretch5x1Component();
    TGUIStretch5x1Component(const TGUIStretch5x1Component &a_rcOther);
    virtual ~TGUIStretch5x1Component();

    TSTRIPPED void operator delete(void *a_pThis);
    static TSTRIPPED void *operator new(unsigned int a_uiSize);
    // Placement form for CreateTObjectInPlace (the class operator new hides
    // the global one); the original linker dropped it as unused.
    static void *operator new(unsigned int a_uiSize, void *a_pPlace) TSTRIPPED;

    virtual TGUIStretch5x1Component *Clone() const;
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight,
                                   TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const;
    virtual const TGUIComponentInfo *GetComponentInfo() const;
    virtual TGUIElement *GetElements() { return m_aElements; }
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters,
                       const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const;

protected:
    virtual void CalculateDimensions(PPropertyValue *a_pParameters, TINT &a_rWidth,
                                     TINT &a_rTopHeight, TINT &a_rMiddleHeight,
                                     TINT &a_rBottomHeight) const;

public:
    static TGUIComponentInfo ms_component_info;

private:
    // Inline helpers for the animated path of Paint.
    TSTRIPPED TINT ComputeAlphaFunction(TFLOAT a_fTime) const;
    TSTRIPPED void ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const;

    TGUIElement m_aElements[Element_NUMOF]; // 0x20, five elements of 0x24 bytes
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIStretch5x1Component::operator new(unsigned int a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUIStretch5x1Component::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

inline void *TGUIStretch5x1Component::operator new(unsigned int, void *a_pPlace) { return a_pPlace; }


inline TINT TGUIStretch5x1Component::ComputeAlphaFunction(TFLOAT a_fTime) const
{
    TINT iAlpha = (TUINT8)(TINT)(m_apFunctions[Function_Alpha]->Compute(a_fTime) * 255.0f);
    TMath::Clip(iAlpha, 0, 255);
    return iAlpha;
}

inline void TGUIStretch5x1Component::ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const
{
    TINT iSize = (TINT)m_apFunctions[Function_Size]->Compute(a_fTime);
    a_rOffset.m_iX = -iSize / 2;
    a_rOffset.m_iY = -iSize / 2;
    a_rOffset.m_iWidth = iSize;
    a_rOffset.m_iHeight = iSize;
}

#endif

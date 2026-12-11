#ifndef TOSHI_TGUIFRAMECOMPONENT_H
#define TOSHI_TGUIFRAMECOMPONENT_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentFunctions.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TMath.h"

class TGUIDisplayContext;
class PPropertyValue;
class TGUIComponentCache;
class TGUIRectangle;

// The "3x3 Frame" component (OpenBarnyard's Toshi/Source/TGUI/
// TGUIFrameComponent.h): four corners, four edges and a middle. The code
// is in src/game/TGUIFrameComponent.cpp.
class TGUIFrameComponent : public TGUIComponent {
    TDECLARE_CLASS();

public:
    enum Element {
        Element_TopLeft,
        Element_TopRight,
        Element_BottomLeft,
        Element_BottomRight,
        Element_Top,
        Element_Bottom,
        Element_Left,
        Element_Right,
        Element_Middle,
        Element_NUMOF
    };

    // Row and column sizes kept in the component's cache (OpenBarnyard's
    // TGUIFrameComponent::Cache).
    struct Cache {
        TUINT16 m_uiTopHeight;    // 0x0
        TUINT16 m_uiBottomHeight; // 0x2
        TUINT16 m_uiLeftWidth;    // 0x4
        TUINT16 m_uiRightWidth;   // 0x6
        TUINT16 m_uiMiddleWidth;  // 0x8
        TUINT16 m_uiMiddleHeight; // 0xA
    };

    TGUIFrameComponent();
    TGUIFrameComponent(const TGUIFrameComponent &a_rcOther);
    virtual ~TGUIFrameComponent();

    virtual TGUIFrameComponent *Clone() const;
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const;
    virtual const TGUIComponentInfo *GetComponentInfo() const;
    virtual TGUIElement *GetElements();
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const;
    virtual void DestroyCache(void *a_pData) const;

    // TGUIComponent's helpers are inline in this game (OpenBarnyard's
    // TGUIComponent.cpp). TSTRIPPED keeps GCC from writing extra copies
    // after this unit's vtable.

    static TSTRIPPED void *operator new(TUINT a_uiSize);
    static TSTRIPPED void *operator new(TUINT a_uiSize, void *a_pPlace);
    static TSTRIPPED void operator delete(void *a_pThis);

    static TGUIComponentInfo ms_component_info;

protected:
    void CalculateDimensions(PPropertyValue *a_pParameters, Cache *a_pCache) const;
    void CalculateOptimisedSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight) const;

    TGUIElement m_aElements[Element_NUMOF]; // 0x20
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIFrameComponent::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUIFrameComponent::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

inline void *TGUIFrameComponent::operator new(TUINT, void *a_pPlace)
{
    return a_pPlace;
}

inline TGUIElement *TGUIFrameComponent::GetElements()
{
    return m_aElements;
}

inline void TGUIFrameComponent::DestroyCache(void *a_pData) const
{
    TFree(a_pData);
}

#endif

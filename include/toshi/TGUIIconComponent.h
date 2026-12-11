#ifndef GAME_TGUIICONCOMPONENT_H
#define GAME_TGUIICONCOMPONENT_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentFunctions.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIFunction.h"
#include "toshi/TMath.h"

// A one-element GUI component ("1x1 Icon"), as in OpenBarnyard's
// TGUI/TGUIIconComponent.h. The element is at 0x20; the class owns no data
// beyond it. The code is in src/game/TGUIIconComponent.cpp.
class TGUIIconComponent : public TGUIComponent {
    TDECLARE_CLASS();

public:
    enum Element {
        Element_Icon,
        Element_NUMOF
    };

    // The GUI objects are allocated with TGUINew/TGUIDelete in
    // OpenBarnyard's TGUIMemory (toshi/TGUIMemory.h).
    static TSTRIPPED void *operator new(TUINT a_uiSize);
    // Placement forms for CreateTObjectInPlace (the class operator new hides
    // the global one); the original linker dropped them as unused.
    static void *operator new(TUINT a_uiSize, void *a_pPlace) TSTRIPPED;
    static TSTRIPPED void operator delete(void *a_pMem);
    static void operator delete(void *a_pMem, void *a_pPlace) TSTRIPPED;

    TGUIIconComponent();
    TGUIIconComponent(const TGUIIconComponent &a_rcOther);
    virtual ~TGUIIconComponent();

    virtual TGUIComponent *Clone() const;
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const;
    virtual const TGUIComponentInfo *GetComponentInfo() const;
    virtual TGUIElement *GetElements();
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const;

    static TGUIComponentInfo ms_component_info;

    TGUIElement m_aElements[Element_NUMOF]; // 0x20
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIIconComponent::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUIIconComponent::operator delete(void *a_pMem)
{
    TGUIDelete(a_pMem);
}

inline void *TGUIIconComponent::operator new(TUINT, void *a_pPlace) { return a_pPlace; }
inline void TGUIIconComponent::operator delete(void *, void *) {}

#endif

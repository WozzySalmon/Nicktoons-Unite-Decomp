#ifndef GAME_TGUIVERTICALTRIPLETCOMPONENT_H
#define GAME_TGUIVERTICALTRIPLETCOMPONENT_H

#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIElement.h"

void *Unk7F265318(TUINT a_uiSize) __asm__("fn_7F265318");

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

    // The game allocates components from TGUI's own pile (fn_7F265318).
    // Inline (defined in the unit); the original linker dropped the
    // out-of-line copies as unused: TSTRIPPED.
    static void *operator new(TUINT a_uiSize) TSTRIPPED;
    virtual ~TGUIVerticalTripletComponent();

    static void *operator new(TUINT a_uiSize, void *a_pPlace) TSTRIPPED;
    void operator delete(void *a_pThis) __asm__("fn_7F265368");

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
    TGUIElement m_aElements[Element_NUMOF]; // 0x20
};

#endif

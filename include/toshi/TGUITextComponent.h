#ifndef TOSHI_TGUITEXTCOMPONENT_H
#define TOSHI_TGUITEXTCOMPONENT_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIComponentCache.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIElement.h"
#include "toshi/TGUIFormattedText.h"
#include "toshi/TGUIDisplayContext.h"

// This game's component-info object is 0x2C bytes (the base is 0x28); the
// extra word is not read by this unit.
class TGUITextComponentInfo : public TGUIComponentInfo {
public:
    TINT m_iUnk28;
};

// The "Multiline Text" component (OpenBarnyard's TGUI/TGUITextComponent.h):
// its one label element is broken into lines that fit the rectangle and kept
// in the display cache as a TGUIFormattedText.
class TGUITextComponent : public TGUIComponent {
    TDECLARE_CLASS();

public:
    enum Element {
        Element_Text,
        Element_NUMOF
    };

    TGUITextComponent();
    TGUITextComponent(const TGUITextComponent &a_rcOther);
    virtual ~TGUITextComponent();

    virtual TGUITextComponent *Clone() const;
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight,
                                   TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const;
    virtual const TGUIComponentInfo *GetComponentInfo() const;
    virtual TGUIElement *GetElements();
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters,
                       const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const;
    virtual void DestroyCache(void *a_pData) const;

    TGUIFormattedText *BuildCache(PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect) const;

    static TGUITextComponentInfo ms_oComponentInfo;

    static TSTRIPPED void *operator new(TUINT a_uiSize);
    static TSTRIPPED void *operator new(TUINT a_uiSize, void *a_pPlace);
    TSTRIPPED void operator delete(void *a_pThis);

    TGUIElement m_aElements[Element_NUMOF]; // 0x20
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUITextComponent::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUITextComponent::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

inline void *TGUITextComponent::operator new(TUINT, void *a_pPlace)
{
    return a_pPlace;
}

#endif

#ifndef TOSHI_TGUICOMPONENT_H
#define TOSHI_TGUICOMPONENT_H

#include "toshi/TNodeList.h"
#include "toshi/TObject.h"
#include "toshi/TGUIMemory.h"
#include "toshi/TPString8Static.h"

class PProperties;
class PPropertyValue;
class TGUIComponentCache;
class TGUIComponentInfo;
class TGUIDisplayContext;
class TGUIElement;
class TGUIFunction;
class TGUIRectangle;
class TGUIStyle;
class TGUITextureSection;

// A layer of a widget state's look (OpenBarnyard's TGUI/TGUIComponent.h): a
// set of elements laid out in the widget's rectangle, with margins and
// optional functions that animate alpha and size.
class TGUIComponent : public TObject, public TNodeList<TGUIComponent>::TNode {
    TDECLARE_CLASS();

public:
    enum Function {
        Function_Alpha,
        Function_Size,
        Function_NUMOF
    };

    TGUIComponent();
    TGUIComponent(const TGUIComponent &a_rcOther);
    virtual ~TGUIComponent();

    virtual TGUIComponent *Clone() const = 0;
    virtual TBOOL Deserialise(const PProperties *a_pProperties, TGUIStyle *a_pStyle);
    virtual TBOOL Serialise(PProperties *a_pProperties, TGUIStyle *a_pStyle);
    virtual TBOOL GetPreferredSize(PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) const = 0;
    virtual const TGUIComponentInfo *GetComponentInfo() const = 0;
    virtual TGUIElement *GetElements() = 0;
    virtual void Paint(TGUIDisplayContext *a_pDisplayContext, PPropertyValue *a_pParameters, const TGUIRectangle &a_rcRect, TGUIComponentCache *a_pCache) const = 0;
    virtual void NotifyElementsChanged();
    virtual void DestroyCache(void *a_pData) const;

    // The GUI's objects are allocated and freed with TGUINew and TGUIDelete
    // (as in the derived components); the deleting destructor calls the
    // second after the base destructor.
    static TSTRIPPED void *operator new(TUINT a_uiSize);
    static TSTRIPPED void *operator new(TUINT a_uiSize, void *a_pPlace);
    TSTRIPPED void operator delete(void *a_pThis);

    void CopyElements(TGUIElement *a_pDestination, const TGUIElement *a_pSource, TINT a_iCount);

    static TPString8StaticArray<Function_NUMOF> ms_saFunctionName;
    static const TCHAR *const ms_csaFunctionNameStr[Function_NUMOF];

    static TPString8Static str_states;
    static TPString8Static str_state;
    static TPString8Static str_element;
    static TPString8Static str_param;
    static TPString8Static str_type;
    static TPString8Static str_marginleft;
    static TPString8Static str_marginright;
    static TPString8Static str_margintop;
    static TPString8Static str_marginbottom;
    static TPString8Static str_function;

    // OpenBarnyard's TGUIComponent helpers, inline here (defined in
    // toshi/TGUIComponentFunctions.h): the original inlines them into the
    // components' Paint functions and has no out-of-line copy (an inline
    // member of each component class would be emitted with its vtable, and
    // its 255.0f would follow the vtable in .rodata).
    TINT ComputeAlphaFunction(TFLOAT a_fTime) const;
    void ComputeSizeFunction(TFLOAT a_fTime, TGUIRectangle &a_rOffset) const;

protected:
    TINT8 m_iMarginLeft;                   // 0x10
    TINT8 m_iMarginRight;                  // 0x11
    TINT8 m_iMarginTop;                    // 0x12
    TINT8 m_iMarginBottom;                 // 0x13
    TBOOL m_bOptimise;                 // 0x14
    TGUIFunction *m_apFunctions[Function_NUMOF]; // 0x18
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIComponent::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void *TGUIComponent::operator new(TUINT, void *a_pPlace)
{
    return a_pPlace;
}

inline void TGUIComponent::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

#endif

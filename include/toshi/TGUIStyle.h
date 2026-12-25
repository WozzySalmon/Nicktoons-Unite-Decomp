#ifndef TOSHI_TGUISTYLE_H
#define TOSHI_TGUISTYLE_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIDeserialisable.h"
#include "toshi/TGUIComponent.h"
#include "toshi/TGUIPropertySpec.h"
#include "toshi/TNodeList.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPString8Static.h"

class PPropertyValue;
class TGUIStyle;
class TGUIWidget;
struct TGUIWidgetInfo;
class TGUIDisplayContext;
class TGUITextureSection;
class TGUIFont;
class TGUIStateRule;

// A style parameter ("[param]" blocks): a property the widgets of the style
// give to their elements. The names and layout are OpenBarnyard's
// TGUI/TGUIStyleParameterInfo.h (its Nicktoons notes); the spec is made here
// by the inline constructor, as in that game.
class TGUIStyleParameterInfo
{
public:
    typedef void (TGUIDeserialisable::*t_Setter)(const PPropertyValue &, TGUIStyleParameterInfo *);
    typedef PPropertyValue (TGUIDeserialisable::*t_Getter)(TGUIStyleParameterInfo *) const;
    typedef TBOOL (TGUIDeserialisable::*t_Validator)(const PPropertyValue &, TGUIStyleParameterInfo *);

    TGUIStyleParameterInfo();
    TGUIStyleParameterInfo &operator=(const TGUIStyleParameterInfo &a_rOther);

    const TPString8 &GetName() const TSTRIPPED;
    const TClass *GetType() const TSTRIPPED;
    TINT GetIndex() const TSTRIPPED;
    class TGUIStyleParameterSpec *GetSpec() const TSTRIPPED;
    // Set the parameter's name or type and its spec's (made-up names).
    TSTRIPPED void SetName(const TPString8 &a_rcName);
    TSTRIPPED void SetType(const TClass *a_pType);

    // The pooled string every style-parameter spec uses as its category.
    static TPString8 ms_oStyleParams __asm__("_22TGUIStyleParameterInfo.ms_oStyleParams");

    TPString8 m_strName;              // 0x0
    const TClass *m_pType;            // 0x4
    TINT m_iIndex;                    // 0x8
    class TGUIStyleParameterSpec *m_pSpec; // 0xC

    // ProDG places the vptr after the data members of a class whose virtuals
    // are declared here (the parameter info's vptr is at 0x10).
    virtual ~TGUIStyleParameterInfo();
};

// Inline accessors, declared TSTRIPPED: callers inline them and the
// out-of-line copies (emitted with the vtable) go to the stripped section.
inline const TPString8 &TGUIStyleParameterInfo::GetName() const
{
    return m_strName;
}

inline const TClass *TGUIStyleParameterInfo::GetType() const
{
    return m_pType;
}

inline TINT TGUIStyleParameterInfo::GetIndex() const
{
    return m_iIndex;
}

inline class TGUIStyleParameterSpec *TGUIStyleParameterInfo::GetSpec() const
{
    return m_pSpec;
}

// OpenBarnyard's TGUIStyleParameterSpec (its name is noted as unknown there,
// but the class and its functions are the same in this game). Only
// TGUIStyle.cpp uses it: its virtual functions are inline definitions at the
// end of that file, where the original emits them after the static
// initialiser.
class TGUIStyleParameterSpec : public TGUIPropertySpec
{
public:
    TGUIStyleParameterSpec(const TPString8 &a_rName, const TClass *a_pType, const TPString8 &a_rcCategory,
                           TBOOL a_bAutoInstall, const TClass *a_pSourceClass, TINT a_iSortHint,
                           TGUIStyleParameterInfo::t_Setter a_fnSet, TGUIStyleParameterInfo::t_Getter a_fnGet);
    TGUIStyleParameterSpec(const TGUIStyleParameterSpec &a_rcOther)
        : TGUIPropertySpec(a_rcOther), m_fnSet(a_rcOther.m_fnSet), m_fnGet(a_rcOther.m_fnGet),
          m_fnValidate(a_rcOther.m_fnValidate), m_pParameter(a_rcOther.m_pParameter) {}
    // Copies the spec and its accessors, not the parameter it belongs to.
    TSTRIPPED TGUIStyleParameterSpec &operator=(const TGUIStyleParameterSpec &a_rcOther);
    virtual ~TGUIStyleParameterSpec();
    virtual TGUIPropertySpec *Clone() const;
    virtual void set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const;
    virtual PPropertyValue get(const TGUIDeserialisable *a_pObject) const;
    virtual TBOOL validate(const TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const;

    TGUIStyleParameterInfo::t_Setter m_fnSet;          // 0x28
    TGUIStyleParameterInfo::t_Getter m_fnGet;          // 0x30
    TGUIStyleParameterInfo::t_Validator m_fnValidate;  // 0x38
    TGUIStyleParameterInfo *m_pParameter;              // 0x40
};

inline TGUIStyleParameterSpec::TGUIStyleParameterSpec(
    const TPString8 &a_rName, const TClass *a_pType, const TPString8 &a_rcCategory,
    TBOOL a_bAutoInstall, const TClass *a_pSourceClass, TINT a_iSortHint,
    TGUIStyleParameterInfo::t_Setter a_fnSet, TGUIStyleParameterInfo::t_Getter a_fnGet)
    : TGUIPropertySpec(a_rName, a_pType, a_rcCategory, a_bAutoInstall, a_pSourceClass, a_iSortHint),
      m_fnSet(a_fnSet), m_fnGet(a_fnGet)
{
}

inline TGUIStyleParameterSpec &TGUIStyleParameterSpec::operator=(const TGUIStyleParameterSpec &a_rcOther)
{
    TGUIPropertySpec::operator=(a_rcOther);
    m_fnSet = a_rcOther.m_fnSet;
    m_fnGet = a_rcOther.m_fnGet;
    m_fnValidate = a_rcOther.m_fnValidate;
    return *this;
}

inline void TGUIStyleParameterInfo::SetName(const TPString8 &a_rcName)
{
    m_strName = a_rcName;
    m_pSpec->SetName(a_rcName);
}

inline void TGUIStyleParameterInfo::SetType(const TClass *a_pType)
{
    m_pType = a_pType;
    m_pSpec->SetType(a_pType);
}

// The rule of a state block: the bits of the widget's state the block needs,
// and the values they must have. OpenBarnyard's TGUIDeserialisable/TGUIStateRule.h.
struct TGUIStateRule {
    TGUIStateRule() : m_uiMask(0), m_uiValue(0) {}
    TGUIStateRule(TUINT a_uiMask, TUINT a_uiValue) : m_uiMask(a_uiMask), m_uiValue(a_uiValue) {}
    // Member by member: FindState compares the copied fields in registers.
    TGUIStateRule(const TGUIStateRule &a_rcOther) : m_uiMask(a_rcOther.m_uiMask), m_uiValue(a_rcOther.m_uiValue) {}

    TBOOL Matches(TUINT a_uiState) const { return (m_uiMask & a_uiState) == m_uiValue; }
    TBOOL operator==(const TGUIStateRule &a_rcOther) const
    {
        return m_uiMask == a_rcOther.m_uiMask && m_uiValue == a_rcOther.m_uiValue;
    }

    TUINT m_uiMask;  // 0x0
    TUINT m_uiValue; // 0x4
};

// OpenBarnyard's TGUIStyleState: the components painted when the widget is in
// a state matching m_oRule. Its destructor is an inline defined at the end of
// TGUIStyle.cpp: ~TGUIStyle calls it out of line, and its copy comes after
// the static initialiser.
class TGUIStyleState : public TNodeList<TGUIStyleState>::TNode
{
public:
    TSTRIPPED TGUIStyleState(const TGUIStateRule &a_rcRule) : m_oRule(a_rcRule) {}
    TGUIStyleState(const TGUIStyleState &a_rcOther);
    ~TGUIStyleState();

    TGUIStyleState *Clone() const;

    void AddComponent(TGUIComponent *a_pComponent) { m_oComponents.InsertTail(a_pComponent); }
    void GetStateRule(TGUIStateRule &a_rOutRule) const { a_rOutRule = m_oRule; }
    const TGUIStateRule &GetStateRule() const { return m_oRule; }
    TNodeList<TGUIComponent> &GetComponents() { return m_oComponents; }
    const TNodeList<TGUIComponent> &GetComponents() const { return m_oComponents; }

    TGUIStateRule m_oRule;                    // 0xC
    TNodeList<TGUIComponent> m_oComponents;   // 0x14
};


// OpenBarnyard's TGUIStyleRootComponent: the margins and the states of one of
// the root components of the widget class.
class TGUIStyleRootComponent
{
public:
    TGUIStyleRootComponent()
    {
        m_oStates.m_oRoot.m_pNext = (TGUIStyleState *)&m_oStates.m_oRoot;
        m_oStates.m_oRoot.m_pPrev = (TGUIStyleState *)&m_oStates.m_oRoot;
        m_oStates.m_oRoot.m_pList = TNULL;
        m_oStates.m_iCount = 0;
        m_iMarginLeft = 0;
        m_iMarginRight = 0;
        m_iMarginTop = 0;
        m_iMarginBottom = 0;
    }
    TSTRIPPED ~TGUIStyleRootComponent() { m_oStates.DeleteAll(); }
    TGUIStyleRootComponent &operator=(const TGUIStyleRootComponent &a_rcOther);

    TGUIStyleState *FindState(const TGUIStateRule &a_rcRule);
    TGUIStyleState *CreateState(const TGUIStateRule &a_rcRule);
    TSTRIPPED TGUIStyleState *GetState(TUINT a_uiState) const {
        for (TNodeList<TGUIStyleState>::Iterator it = m_oStates.Begin(); it != m_oStates.End(); it++) {
            if ((it->m_oRule.m_uiMask & a_uiState) == it->m_oRule.m_uiValue)
                return it;
        }
        return TNULL;
    }

    TNodeList<TGUIStyleState> &GetStates() { return m_oStates; }
    const TNodeList<TGUIStyleState> &GetStates() const { return m_oStates; }

    TINT GetMarginLeft() const { return m_iMarginLeft; }
    TINT GetMarginRight() const { return m_iMarginRight; }
    TINT GetMarginTop() const { return m_iMarginTop; }
    TINT GetMarginBottom() const { return m_iMarginBottom; }
    void SetMarginLeft(TINT a_iMargin) { m_iMarginLeft = a_iMargin; }
    void SetMarginRight(TINT a_iMargin) { m_iMarginRight = a_iMargin; }
    void SetMarginTop(TINT a_iMargin) { m_iMarginTop = a_iMargin; }
    void SetMarginBottom(TINT a_iMargin) { m_iMarginBottom = a_iMargin; }

    TNodeList<TGUIStyleState> m_oStates; // 0x0
    TINT m_iMarginLeft;   // 0x10
    TINT m_iMarginRight;  // 0x14
    TINT m_iMarginTop;    // 0x18
    TINT m_iMarginBottom; // 0x1C
};

class TGUIStyleFixedWidgetProperty : public TNodeList<TGUIStyleFixedWidgetProperty>::TNode
{
public:
    // The key and value are taken by value (SetFixedWidgetProperty copies both
    // into temporaries before the node is built).
    TSTRIPPED TGUIStyleFixedWidgetProperty(TPString8 a_strKey, PPropertyValue a_oValue) : m_oKey(a_strKey), m_oValue(a_oValue) {}
    TSTRIPPED TGUIStyleFixedWidgetProperty(const TGUIStyleFixedWidgetProperty &a_rcOther)
        : m_oKey(a_rcOther.m_oKey), m_oValue(a_rcOther.m_oValue) {}

    TPString8 m_oKey;        // 0xC
    PPropertyValue m_oValue; // 0x10
};

// OpenBarnyard's TGUIStyle, as far as this unit uses it.
class TGUIStyle : public TGUIDeserialisable, public TNodeList<TGUIStyle>::TNode
{
    TDECLARE_CLASS();

public:
    typedef TGUIStyleFixedWidgetProperty FixedWidgetProperty;

    TGUIStyle();
    TGUIStyle(const TGUIStyle &a_rcOther);
    virtual ~TGUIStyle();
    // The GUI allocates its objects from its own pile (TGUINew), as the
    // components do.
    static TSTRIPPED void *operator new(TUINT a_uiSize);
    static TSTRIPPED void *operator new(TUINT a_uiSize, void *a_pPlace);
    TSTRIPPED void operator delete(void *a_pThis);

    virtual TBOOL Deserialise(const PProperties *a_pProperties);
    virtual TBOOL Serialise(PProperties *a_pProperties);

private:
    TBOOL DeserialiseRootComponents(const PProperties *a_pProperties);
    TBOOL DeserialiseStates(const PProperties *a_pProperties, TGUIStyleRootComponent *a_pRootComponent);
    TBOOL DeserialiseComponents(const PProperties *a_pProperties, TNodeList<TGUIComponent> &a_rComponents);
    TBOOL DeserialiseWidgetProps(const PProperties *a_pProperties);
    TBOOL SerialiseRootComponents(PProperties *a_pProperties);
    TBOOL SerialiseStates(PProperties *a_pProperties, TGUIStyleRootComponent *a_pRootComponent);
    TBOOL SerialiseComponents(PProperties *a_pProperties, TNodeList<TGUIComponent> &a_rComponents);
    TBOOL SerialiseWidgetProps(PProperties *a_pProperties);
    void UpdateDependentWidgets();

    TBOOL GetComponentPreferredSize2(TINT a_iRootComponent, PPropertyValue *a_pParameters,
                                     TINT &a_rWidth, TINT &a_rHeight, TINT16 a_iMaxWidth,
                                     TINT16 a_iMaxHeight, TBOOL &a_rbAllKnown);

public:
    virtual PropertySet *GetPropertyInfoSet() const;
    virtual PropertySet *GetPropertyInfoOrderedSet() const;

    virtual TGUIStyle *Clone() const;

    static const TINT MAX_PARAMETERS = 16;

    void Create(const TGUIWidgetInfo *a_pWidgetInfo, const TPString8 &a_rcName);

    TBOOL GetComponentPreferredSize(TINT a_iRootComponent, PPropertyValue *a_pParameters, TINT &a_rWidth, TINT &a_rHeight);
    TBOOL IsCompatibleWith(TGUIStyle *a_pStyle);
    TBOOL IsReferencingTextureSection(const TGUITextureSection *a_pTextureSection) const;
    TBOOL IsReferencingFont(const TGUIFont *a_pFont) const;
    TGUIWidget *CreateWidget();
    TBOOL IsWidgetStyle(const TPString8 &a_rcWidgetName) const;
    TGUIComponent *CreateComponent(TINT a_iRootComponent, const TPString8 &a_rcComponentClass,
                                   const TGUIStateRule &a_roRule);
    TGUIComponent *CreateComponent(const TPString8 &a_rcRootComponent, const TPString8 &a_rcComponentClass,
                                   const TGUIStateRule &a_roRule);
    TGUIStyleState *GetState(const TPString8 &a_rcRootComponent, TUINT a_uiState) const;
    PPropertyValue GetFixedWidgetProperty(const TPString8 &a_rstrName) const;
    void ReleaseFixedWidgetProperty(const TPString8 &a_rstrName);
    TBOOL IsWidgetPropertyFixed(const TPString8 &a_rstrName) const;
    TGUIStyleRootComponent &GetRootComponent(TINT a_iIndex) TSTRIPPED;
    TGUIComponentCache *GetComponentCache(TGUIComponent *a_pComponent) const;
    TINT GetParameterCount() const TSTRIPPED;
    void Paint(TGUIDisplayContext *a_pDisplayContext, TGUIWidget *a_pWidget, TUINT a_uiState, PPropertyValue *a_pParameters, TGUIComponentCache *a_pCaches);
    TBOOL HitTest(TGUIWidget *a_pWidget, TINT a_iX, TINT a_iY, TUINT a_uiState, PPropertyValue *a_pParameters, TGUIComponentCache *a_pCaches);

    TINT DeclareParameter(const TPString8 &a_rstrName, const TClass *a_pType);
    // The component units still use these names for the same functions.
    TINT DeclareParameter(const TPString8 &a_rstrName, const PPropertyValue &a_rValue, TUINT a_uiFlags) TSTRIPPED;
    const TPString8 *GetParameterName(TINT a_iIndex) const TSTRIPPED;
    TINT FindParameter(const TPString8 &a_rstrName) const;
    TBOOL SetParameterCount(TINT a_iCount);
    const TGUIStyleParameterInfo *GetParameterInfo(TINT a_iIndex) const;
    const TGUIStyleParameterInfo *GetParameterInfo(const TPString8 &a_rstrName) const;

    void SetFixedWidgetProperty(const TPString8 &a_rstrName, const PPropertyValue &a_rcValue);
    FixedWidgetProperty *FindFixedWidgetPropertyPair(const TPString8 &a_rstrName) const;
    void ApplyFixedWidgetProperties(TGUIDeserialisable *a_pWidget);

    TGUIStyleState *GetState(TINT a_iRootComponent, TUINT a_uiState) const;
    const TGUIWidgetInfo *GetWidgetInfo() const TSTRIPPED;
    const TPString8 &GetName() const TSTRIPPED;
    void SetName(const TPString8 &a_rcName) TSTRIPPED;
    void GetMargins(TINT &a_rLeft, TINT &a_rRight, TINT &a_rTop, TINT &a_rBottom) const TSTRIPPED;
    TINT GetMarginLeft() const TSTRIPPED;
    TINT GetMarginRight() const TSTRIPPED;
    TINT GetMarginTop() const TSTRIPPED;
    TINT GetMarginBottom() const TSTRIPPED;
    void SetMarginLeft(TINT a_iMargin) TSTRIPPED;
    void SetMarginRight(TINT a_iMargin) TSTRIPPED;
    void SetMarginTop(TINT a_iMargin) TSTRIPPED;
    void SetMarginBottom(TINT a_iMargin) TSTRIPPED;

    // Functions stripped by the original linker, restored as declarations only.
    void Set_style_parameter(const PPropertyValue &a_rcValue, TGUIStyleParameterInfo *a_pParameter) TSTRIPPED;
    PPropertyValue Get_style_parameter(TGUIStyleParameterInfo *a_pParameter) const;

    void Set_name_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_name_property() const;
    void Set_margintop_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_margintop_property() const;
    void Set_marginbottom_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_marginbottom_property() const;
    void Set_marginleft_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_marginleft_property() const;
    void Set_marginright_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_marginright_property() const;

    static PropertySet *ms_oPropertySet;
    static PropertySet *ms_oPropertySetOrdered;

    static TPString8Static str_type;
    static TPString8Static str_widget;
    static TPString8Static str_name;
    static TPString8Static str_widgetprop;
    static TPString8Static str_component;
    static TPString8Static str_state;
    static TPString8Static str_element;
    static TPString8Static str_param;
    static TPString8Static str_marginleft;
    static TPString8Static str_marginright;
    static TPString8Static str_margintop;
    static TPString8Static str_marginbottom;

    TGUIStyleRootComponent *m_pRootComponents; // 0x10
    const TGUIWidgetInfo *m_pWidgetInfo;       // 0x14
    TPString8 m_strName;                       // 0x18
    TUINT8 m_uiNumParameters;                  // 0x1C
    TGUIStyleParameterInfo *m_pParameters;     // 0x20
    TNodeList<FixedWidgetProperty> m_oFixedWidgetProperties; // 0x24
    TUINT8 m_aUnk34[4];                        // 0x34: the margins start at 0x38
    // The order is the game's, not OpenBarnyard's: InitialiseClass gives
    // "marginright" the setter that writes 0x3E and "marginbottom" the one
    // that writes 0x3A.
    TINT16 m_iMarginTop;                       // 0x38
    TINT16 m_iMarginBottom;                    // 0x3A
    TINT16 m_iMarginLeft;                      // 0x3C
    TINT16 m_iMarginRight;                     // 0x3E
};

// Inline accessors, declared TSTRIPPED: callers inline them and the
// out-of-line copies (emitted with the vtable) go to the stripped section.
inline TGUIStyleRootComponent &TGUIStyle::GetRootComponent(TINT a_iIndex)
{
    return m_pRootComponents[a_iIndex];
}

inline TINT TGUIStyle::GetParameterCount() const
{
    return m_uiNumParameters;
}

inline TINT TGUIStyle::DeclareParameter(const TPString8 &a_rstrName, const PPropertyValue &a_rValue, TUINT a_uiFlags)
{
    (void)a_uiFlags;
    return DeclareParameter(a_rstrName, a_rValue.m_pType);
}

inline const TPString8 *TGUIStyle::GetParameterName(TINT a_iIndex) const
{
    return &GetParameterInfo(a_iIndex)->m_strName;
}

inline const TGUIWidgetInfo *TGUIStyle::GetWidgetInfo() const
{
    return m_pWidgetInfo;
}

inline const TPString8 &TGUIStyle::GetName() const
{
    return m_strName;
}

inline void TGUIStyle::SetName(const TPString8 &a_rcName)
{
    m_strName = a_rcName;
}

inline void TGUIStyle::GetMargins(TINT &a_rLeft, TINT &a_rRight, TINT &a_rTop, TINT &a_rBottom) const
{
    a_rLeft = m_iMarginLeft;
    a_rRight = m_iMarginRight;
    a_rTop = m_iMarginTop;
    a_rBottom = m_iMarginBottom;
}

inline TINT TGUIStyle::GetMarginLeft() const
{
    return m_iMarginLeft;
}

inline TINT TGUIStyle::GetMarginRight() const
{
    return m_iMarginRight;
}

inline TINT TGUIStyle::GetMarginTop() const
{
    return m_iMarginTop;
}

inline TINT TGUIStyle::GetMarginBottom() const
{
    return m_iMarginBottom;
}

inline void TGUIStyle::SetMarginLeft(TINT a_iMargin)
{
    m_iMarginLeft = TINT16(a_iMargin);
}

inline void TGUIStyle::SetMarginRight(TINT a_iMargin)
{
    m_iMarginRight = TINT16(a_iMargin);
}

inline void TGUIStyle::SetMarginTop(TINT a_iMargin)
{
    m_iMarginTop = TINT16(a_iMargin);
}

inline void TGUIStyle::SetMarginBottom(TINT a_iMargin)
{
    m_iMarginBottom = TINT16(a_iMargin);
}

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIStyle::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void *TGUIStyle::operator new(TUINT, void *a_pPlace)
{
    return a_pPlace;
}

inline void TGUIStyle::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

#endif

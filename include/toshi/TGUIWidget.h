#ifndef TOSHI_TGUIWIDGET_H
#define TOSHI_TGUIWIDGET_H

#include "toshi/TGUIDeserialisable.h"
#include "toshi/TDList.h"
#include "toshi/TInputInterface.h"
#include "toshi/TNodeList.h"
#include "toshi/TEvent.h"
#include "toshi/TFreeList.h"
#include "toshi/TGUIMemory.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TSortedArray.h"

// The base of GUI widgets, as in OpenBarnyard (TGUI/TGUIWidget.h). The slots
// below are the ones the game's input context calls; they are listed here so
// that overrides don't create new slots and shift the vtable.
class TGUIWidget;
struct TGUIWidgetInfo;
class TGUIStyleParameterInfo;
class TGUIStyle;
class TGUIComponentCache;
class TGUILayoutManager;
class TGUIWindow;
class TGUIScreen;
class TGUIDisplayContext;
class TGUITextureSection;
class PPropertyValue;

struct TGUIStateVarInfo {
    TPString8 m_strName; // 0x0
    TUINT m_uiMask;      // 0x4

    TGUIStateVarInfo() {}
    TGUIStateVarInfo(const TPString8 &a_rName, TUINT a_uiMask) : m_strName(a_rName), m_uiMask(a_uiMask) {}
    ~TGUIStateVarInfo() {}

    // Orders the state variables by their bits (OpenBarnyard's
    // TGUIStateVarInfo::Comparator).
    struct Comparator {
        TINT operator()(const TGUIStateVarInfo &a_rcA, const TGUIStateVarInfo &a_rcB) const
        {
            return TINT(a_rcA.m_uiMask - a_rcB.m_uiMask);
        }
    };
};

// Thrown by the input emitter of a widget (OpenBarnyard's TGUIEvents.h).
struct TGUIWidgetInputEvent {
    TInputInterface::InputEvent *m_pEvent; // 0x0
    TBOOL m_bHandled;                      // 0x4
};

// Thrown by the paint emitter of a widget after its style is painted.
struct TGUIWidgetPaintEvent {
    TGUIDisplayContext *m_pDisplayContext; // 0x0
};

// An action of a widget (OpenBarnyard's TGUIWidgetAction): a doodad (button)
// that fires the action with a label and a command. The widget's list of
// them is at 0x58; each one is a node of 0x24 bytes from a free list that
// the static initialiser of the widget creates.
class TGUIWidgetAction : public TDList<TGUIWidgetAction>::TNode {
public:
    // The list is g_oPooledStringList in the game (AApplication grows it).
    TDECLARE_FREELIST_ALLOCATOR(TGUIWidgetAction) __asm__("g_oPooledStringList");

    TGUIWidgetAction(TINT a_iDoodad, const TWCHAR *a_wszLabel, TINT a_iCommand, TBOOL a_bEnabled)
        : m_oEmitter(this), m_iDoodad(a_iDoodad), m_pLabel(a_wszLabel), m_iCommand(a_iCommand), m_bEnabled(a_bEnabled)
    {
    }

    TINT GetDoodadID() const { return m_iDoodad; }
    const TWCHAR *GetLabel() const { return m_pLabel; }
    void SetLabel(const TWCHAR *a_wszLabel) { m_pLabel = a_wszLabel; }
    TBOOL IsEnabled() const { return m_bEnabled; }
    void Throw(TGUIWidget *a_pWidget) { m_oEmitter.Throw(a_pWidget); }

    TEmitter<TGUIWidgetAction, TGUIWidget *> m_oEmitter; // 0x8
    TINT m_iDoodad;       // 0x14
    const TWCHAR *m_pLabel; // 0x18
    TINT m_iCommand;      // 0x1C
    TBOOL m_bEnabled;     // 0x20
};

class TGUIWidget : public TGUIDeserialisable, public TNodeList<TGUIWidget>::TNode {
    TDECLARE_CLASS();

public:
    enum State {
        State_Enabled = 1,
        State_Focused = 2,
        State_Visible = 4,
        State_Rollover = 8,
        State_Selected = 0x10
    };

    enum SizeMode { SizeMode_Fixed = 0, SizeMode_Preferred = 1, SizeMode_Free = 2, SizeMode_NUMOF = 3 };
    enum PlaceMode { PlaceMode_Fixed = 0, PlaceMode_Managed = 1, PlaceMode_NUMOF = 2 };

    enum NeighbourDirection {
        NeighbourDirection_North = 0,
        NeighbourDirection_East = 1,
        NeighbourDirection_South = 2,
        NeighbourDirection_West = 3,
        NeighbourDirection_Previous = 4,
        NeighbourDirection_Next = 5,
        NeighbourDirection_NUMOF = 6
    };

    struct StateSlaveInfo : public TDList<StateSlaveInfo>::TNode {
        TGUIWidget *m_pSlave; // 0x8
        TUINT m_uiMask;       // 0xC
    };

    typedef TBOOL (*t_RecurseCallback)(TGUIWidget *a_pWidget, void *a_pUserData);
    typedef void (*t_WalkCallback)(TGUIWidget *a_pWidget);

    TGUIWidget();
    TGUIWidget(const TGUIWidget &a_rOther);
    virtual ~TGUIWidget();
    // From the GUI's pile (toshi/TGUIMemory.h); inlined, defined below.
    TSTRIPPED void operator delete(void *a_pThis);

    virtual TBOOL Deserialise(const PProperties *a_pProperties);
    virtual TINT GetPropertyCount() const;
    virtual const TGUIPropertySpec *FindPropertyInfo(const TPString8 &a_rName) const;
    virtual const TGUIPropertySpec *GetPropertyInfo(TINT a_iIndex) const;
    virtual TBOOL ValidatePropertyInfo(const TGUIPropertySpec *a_pSpec) const;
    virtual TBOOL Serialise(PProperties *a_pProperties);
    virtual PropertySet *GetPropertyInfoSet() const;
    // Main had this as Tick(TFLOAT); the original's slot 11 is
    // TGUIWindow::GetPropertyInfoOrderedSet, a no-argument getter
    // (TGUIWindow::ms_oPropertySetOrdered), so that signature belongs to another class.
    // TGUIWindow's vtable proves this one.
    virtual PropertySet *GetPropertyInfoOrderedSet() const;
    virtual void *GetWidgetInfo(); // slot 12

    // Slots 13-43, from OpenBarnyard's TGUIWidget.h.
    virtual void ResetParameters();
    virtual TGUIWidget *Clone() const = 0; // slot 14, pure in this game
    // Sets the unknown flag at 0x90 of the widget and its descendants.
    virtual void Unknown_0x40() __asm__("fn_7F271FAC");
    virtual TBOOL ManagesChildren() const;
    virtual TBOOL AllowsChildren() const;
    virtual TBOOL AcceptsFocus() const;
    // The original's code reads the widget argument in all four slots
    // (TGUIWidget::AllowsFocus, TGUIWidget::NotifyDescendantAddition, TGUIWidget::NotifyDescendantRemoval and TGUIWidget::NotifyDescendantRemoved).
    virtual TGUIWidget *AllowsFocus(TGUIWidget *a_pWidget);
    virtual void NotifyDescendantAddition(TGUIWidget *a_pWidget);
    virtual void NotifyDescendantRemoval(TGUIWidget *a_pWidget);
    virtual void NotifyDescendantRemoved(TGUIWidget *a_pWidget, TGUIWidget *a_pOldParent);
    virtual void NotifyFocusLost(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus);
    virtual void NotifyFocusGained(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus);
    virtual void NotifySlaveStateChanged(TGUIWidget *a_pMaster, TUINT a_uiChangedMask);
    virtual TBOOL OnButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL OnButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL OnButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL OnButtonHit(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL OnAxisMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL OnPointerMove(TINT a_iX, TINT a_iY);
    virtual TBOOL OnPointerEnter();
    virtual TBOOL OnPointerExit();
    virtual TBOOL OnPaint(TGUIDisplayContext *a_pDisplayContext);
    virtual void Pack();
    // OpenBarnyard's parameters (ADialogHudElement passes -1, -1).
    virtual void Layout(TINT16 a_iMaxWidth, TINT16 a_iMaxHeight) = 0; // slot 36, pure in this game
    virtual TBOOL DeserialiseState(const PProperties *a_pProperties);
    virtual TBOOL DeserialiseParameters(const PProperties *a_pProperties);
    virtual TBOOL DeserialiseChildren(const PProperties *a_pProperties);
    virtual TBOOL SerialiseState(PProperties *a_pProperties);
    virtual TBOOL SerialiseParameters(PProperties *a_pProperties);
    virtual TBOOL SerialiseChildren(PProperties *a_pProperties);
    virtual void NotifyParentChange(TGUIWidget *a_pParent);

    // Style and parameters.
    void SetStyle(TGUIStyle *a_pStyle);
    void InitParameters(TINT a_iFirst, TINT a_iLast);
    void SetParameter(TINT a_iIndex, const TWCHAR *a_wszString);
    void SetParameter(TINT a_iIndex, TGUITextureSection *a_pTextureSection);
    void SetParameter(TINT a_iIndex, const PPropertyValue &a_rcValue);
    PPropertyValue GetParameter(TINT a_iIndex) const;
    void InvalidateComponentCache(TBOOL a_bRecurse);
    // Updates a widget after one of the style's parameters or fixed
    // properties changed (TGUIWidget::NotifyStyleChanged).
    void NotifyStyleChanged();

    // Children.
    void AddWidget(TGUIWidget *a_pWidget, TBOOL a_bAtHead);
    void AddWidgetPrivate(TGUIWidget *a_pWidget);
    void RemoveWidget(TGUIWidget *a_pWidget);
    void RemoveAllWidgets();
    void DeleteAllWidgets();
    TGUIWidget *FindNamedChild(const TPString8 &a_rName) const;
    TBOOL IsAncestorOf(const TGUIWidget *a_pWidget) const;
    TBOOL IsDescendantOf(const TGUIWidget *a_pWidget) const;
    TGUIWindow *GetWindow();
    TGUIScreen *GetScreen();
    void Unknown_0x40Children() __asm__("fn_7F274BD0");
    // Calls the callbacks on the widget and its descendants; the real
    // functions are plain ones (r3 the widget, r4 the user data).
    void RecurseTree(t_RecurseCallback a_fnPre, t_RecurseCallback a_fnPost, t_RecurseCallback a_fnFilter,
                     void *a_pUserData);
    void RecurseTree2(t_RecurseCallback a_fnPre, t_RecurseCallback a_fnPost, t_RecurseCallback a_fnFilter,
                      void *a_pUserData);
    static TGUIWidget *FindCommonAncestor(TGUIWidget *a_pWidget1, TGUIWidget *a_pWidget2);
    static void WalkUpDownTree(TGUIWidget *a_pFrom, TGUIWidget *a_pTo, t_WalkCallback a_fnUp,
                               t_WalkCallback a_fnDown);

    // Layout.
    void SetLayoutManager(TGUILayoutManager *a_pLayoutManager);
    void PackChildren();
    void SetPosition(TINT a_iX, TINT a_iY);
    void SetSize(TINT a_iWidth, TINT a_iHeight);
    void TransformDeviceToWidget(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY) const;

    // State, focus, actions.
    void SetState(TUINT a_uiMask, TUINT a_uiValue);
    TBOOL CanFocus();
    void RequestFocus();
    void RemoveFocus();
    void AddStateSlave(TGUIWidget *a_pSlave, TUINT a_uiMask);
    TGUIWidgetAction *AddAction(TINT a_iDoodad, const TWCHAR *a_wszLabel, TINT a_iCommand);

    // Painting and hit tests.
    TGUIWidget *Paint(TGUIDisplayContext *a_pDisplayContext, TGUIWidget *a_pFrom);
    TBOOL HitTest(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY);
    TGUIWidget *HitTestDeepest(TINT a_iX, TINT a_iY, TINT &a_rX, TINT &a_rY, TUINT a_uiStateMask,
                               TUINT a_uiStateValue);

    // Properties.
    void Set_name_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_name_property() const;
    void Set_xpos_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_xpos_property() const;
    void Set_ypos_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_ypos_property() const;
    void Set_width_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_width_property() const;
    void Set_height_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_height_property() const;
    void Set_sizemode_horiz_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_sizemode_horiz_property() const;
    void Set_sizemode_vert_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_sizemode_vert_property() const;
    void Set_placemode_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_placemode_property() const;
    void Set_animsync_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_animsync_property() const;
    void Set_alpha_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_alpha_property() const;
    void Set_state_property(const PPropertyValue &a_rcValue, TUINT a_uiMask);
    PPropertyValue Get_state_property(TUINT a_uiMask) const;
    // The setters/getters behind a style parameter's property spec
    // (TGUIWidget::Set_style_parameter and TGUIWidget::Get_style_parameter).
    void Set_style_parameter(const PPropertyValue &a_rcValue, TGUIStyleParameterInfo *a_pParameter);
    PPropertyValue Get_style_parameter(TGUIStyleParameterInfo *a_pParameter) const;
    static TBOOL serialise_stateslaves_callback(TGUIWidget *a_pWidget, void *a_pUserData)
        __asm__("serialise_stateslaves_callback__10TGUIWidgetPv");
    static void DeclareStateVar(const TClass *a_pClass, const TCHAR *a_szName, TUINT a_uiMask,
                                const TPString8 &a_rcCategory, TINT &a_rSortHint, TGUIWidgetInfo *a_pWidgetInfo,
                                PropertySet *a_pPropertySet, PropertySet *a_pOrderedSet);
    static NeighbourDirection GetDirectionEnum(const TPString8 &a_rName);
    static TPString8 *GetDirectionName(NeighbourDirection a_eDirection);

    // Inline in the original; its linker dropped the copies.
    void SetName(const TPString8 &a_rName) TSTRIPPED;
    const TPString8 &GetName() const TSTRIPPED;
    TBOOL IsState(TUINT a_uiMask) const TSTRIPPED;
    TBOOL IsEnabled() const TSTRIPPED;
    TBOOL IsVisible() const TSTRIPPED;
    TDList<StateSlaveInfo> &GetStateSlaveList() TSTRIPPED;
    const TDList<StateSlaveInfo> &GetStateSlaveList() const TSTRIPPED;

    static PropertySet *ms_oPropertySet __asm__("_10TGUIWidget.ms_oPropertySet");
    static PropertySet *ms_oPropertySetOrdered __asm__("_10TGUIWidget.ms_oPropertySetOrdered");
    // OpenBarnyard's name tables. The pointers aren't const (the original
    // keeps the tables in .data and .sdata), and the sizes are left out here
    // so that the code reaches the .sdata ones with lis/addi, not r13.
    static const TCHAR *ms_csaSizeModeNameStr[];
    static const TCHAR *ms_csaPlaceModeNameStr[];
    static const TCHAR *ms_csaOrientationNameStr[];
    static const TCHAR *ms_csaPlacementNameStr[];
    static TGUIWidgetInfo ms_oWidgetInfo __asm__("_10TGUIWidget.ms_oWidgetInfo");
    static TINT ms_iNumInstances __asm__("_10TGUIWidget.ms_iNumInstances");
    static TPString8 *ms_apDirectionNames[NeighbourDirection_NUMOF] __asm__("_10TGUIWidget.ms_apDirectionNames");

    TEmitter<TGUIWidget, TGUIWidgetInputEvent> m_oInputEmitter; // 0x10
    TEmitter<TGUIWidget, TGUIWidgetPaintEvent> m_oPaintEmitter; // 0x1C
    TGUIStyle *m_pStyle;                    // 0x28
    TUINT8 m_uiNumParameters;               // 0x2C
    PPropertyValue *m_pParameters;          // 0x30: one per parameter of the style
    TGUIComponentCache *m_pComponentCaches; // 0x34: one per root component
    TGUILayoutManager *m_pLayoutManager;    // 0x38
    TGUIWidget *m_pParent;                  // 0x3C
    TNodeList<TGUIWidget> m_oChildren;      // 0x40
    TDList<StateSlaveInfo> m_oStateSlaves;  // 0x50
    TDList<TGUIWidgetAction> m_oActions;    // 0x58
    TPString8 m_strName;                    // 0x60
    TINT16 m_iXPos;                         // 0x64
    TINT16 m_iYPos;                         // 0x66
    TFLOAT m_fUnk68;                        // 0x68
    TINT16 m_iWidth;                        // 0x6C
    TINT16 m_iHeight;                       // 0x6E
    SizeMode m_eSizeModeHoriz;              // 0x70
    SizeMode m_eSizeModeVert;               // 0x74
    PlaceMode m_ePlaceMode;                 // 0x78
    TFLOAT m_fAnimSync;                     // 0x7C
    TFLOAT m_fAlpha;                        // 0x80
    TBOOL m_bValidated;                     // 0x84: cleared when the size changes
    TINT m_iUnk88;                          // 0x88: never initialised
    TBOOL m_bLayoutValid;                   // 0x8C
    TBOOL m_bUnk90;                         // 0x90
    TUINT m_uiState;                        // 0x94
};

// A widget's description, as in OpenBarnyard (TGUIWidgetInfo.h). The fields
// main had at 0x0..0x40 are the same ones; the array and state-variable
// helpers are inline here (their functions live in other units).
struct TGUIWidgetInfo : public TNodeList<TGUIWidgetInfo>::TNode {
    typedef TGUIDeserialisable::PropertySet PropertySet;

    TGUIWidgetInfo();
    ~TGUIWidgetInfo();
    void Clear();
    void SetWidgetName(const TPString8 &a_rName);
    void SetWidgetLabel(const TPString8 &a_rLabel);
    void SetProperties(PropertySet *a_pSet, PropertySet *a_pOrderedSet);
    void SetConcrete(TBOOL a_bConcrete);
    void AddStateVars(const TArray<TGUIStateVarInfo> &a_rStateVars);
    // Inlined into AddStateVars and TGUIWidget::DeclareStateVar: inserts the
    // variable after the ones with the same bit.
    void AddStateVar(const TGUIStateVarInfo &a_rVar);
    const TGUIStateVarInfo *GetStateVarInfo(const TPString8 &a_rName) const;
    // OpenBarnyard's; the original linker dropped it, its strings remain.
    TPString8 GetStateExpression(TUINT a_uiMask, TUINT a_uiValue) const TSTRIPPED;

    void AddComponentName(const TPString8 &a_rName) { m_aComponentNames.Push(a_rName); }
    // Gives back the component name array's unused capacity (the name is made
    // up; OpenBarnyard notes the shrink in TGUIScreen::InitialiseClass). As a
    // member, the info's address stays in a register for the calls around it.
    void ShrinkComponentNames() { m_aComponentNames.Resize(m_aComponentNames.Size()); }
    TINT GetComponentCount() const { return m_aComponentNames.Size(); }
    const TPString8 &GetComponentName(TINT a_iIndex) const { return m_aComponentNames[a_iIndex]; }
        const TPString8 &GetWidgetName() const { return m_strWidgetName; }
    PropertySet *GetProperties() const { return m_pProperties; }
    const TGUIPropertySpec *GetPropertyInfo(const TPString8 &a_rName) const;
    TINT GetStateVarCount() const { return m_aStateVars.Size(); }
    // OpenBarnyard's: through it the caller adds 0x28 to the info's address
    // instead of folding it into the symbol (TGUIScreen::InitialiseClass).
    TArray<TGUIStateVarInfo> &GetStateVarSet() { return m_aStateVars; }
    const TArray<TGUIStateVarInfo> &GetStateVarSet() const { return m_aStateVars; }
    const TGUIStateVarInfo *GetStateVarInfo(TINT a_iIndex) const { return &m_aStateVars[a_iIndex]; }

    TPString8 m_strWidgetName;              // 0xC
    TPString8 m_strWidgetLabel;             // 0x10
    const TClass *m_pClass;                 // 0x14
    TArray<TPString8> m_aComponentNames;    // 0x18
    TSortedArray<TGUIStateVarInfo, TGUIStateVarInfo::Comparator> m_aStateVars; // 0x28
    PropertySet *m_pProperties;             // 0x38
    PropertySet *m_pOrderedProperties;      // 0x3C
    TUINT m_uiActions;                      // 0x40
    TBOOL m_bConcrete;                      // 0x44
    // Not set by the constructor; the static infos take 0x4C bytes of .bss.
    // OpenBarnyard notes JPOG's m_iInstanceCount here.
    TINT m_iUnk48;                          // 0x48
};

inline const TPString8 &TGUIWidget::GetName() const { return m_strName; }
inline void TGUIWidget::SetName(const TPString8 &a_rName) { m_strName = a_rName; }
inline TBOOL TGUIWidget::IsState(TUINT a_uiMask) const { return (m_uiState & a_uiMask) != 0; }
inline TBOOL TGUIWidget::IsEnabled() const { return IsState(State_Enabled); }
inline TBOOL TGUIWidget::IsVisible() const { return IsState(State_Visible); }
inline TDList<TGUIWidget::StateSlaveInfo> &TGUIWidget::GetStateSlaveList() { return m_oStateSlaves; }
inline const TDList<TGUIWidget::StateSlaveInfo> &TGUIWidget::GetStateSlaveList() const { return m_oStateSlaves; }

// Virtual functions inline in the original: TGUIWidget's unit emits them
// after its static initialiser.
inline void *TGUIWidget::GetWidgetInfo() { return &ms_oWidgetInfo; }
inline TBOOL TGUIWidget::ManagesChildren() const { return TFALSE; }
inline TBOOL TGUIWidget::AllowsChildren() const { return TFALSE; }
inline TBOOL TGUIWidget::AcceptsFocus() const { return TFALSE; }
inline void TGUIWidget::Pack() {}

// The property spec of a state variable of a widget class (OpenBarnyard's
// TGUIStateVarSpec): the widget reads and writes the variable's bit with
// member functions that take its mask. Its virtual functions are inline in
// the header; the linker kept the ones of this unit (the vtable is at
// _vt.16TGUIStateVarSpec).
class TGUIStateVarSpec : public TGUIPropertySpec {
public:
    typedef void (TGUIDeserialisable::*t_Setter)(const PPropertyValue &a_rcValue, TUINT a_uiMask);
    typedef PPropertyValue (TGUIDeserialisable::*t_Getter)(TUINT a_uiMask) const;
    typedef TBOOL (TGUIDeserialisable::*t_Validator)(const PPropertyValue &a_rcValue, TUINT a_uiMask);

    TGUIStateVarSpec(const TPString8 &a_rName, const TClass *a_pType, const TPString8 &a_rcCategory,
                     TBOOL a_bAutoInstall, const TClass *a_pSourceClass, TINT a_iSortHint, t_Setter a_fnSet,
                     t_Getter a_fnGet)
        : TGUIPropertySpec(a_rName, a_pType, a_rcCategory, a_bAutoInstall, a_pSourceClass, a_iSortHint),
          m_fnSet(a_fnSet), m_fnGet(a_fnGet)
    {
        // DeclareStateVar sets the mask after the new-expression; the
        // validator is left unset.
    }
    TGUIStateVarSpec(const TGUIStateVarSpec &a_rcOther)
        : TGUIPropertySpec(a_rcOther), m_fnSet(a_rcOther.m_fnSet), m_fnGet(a_rcOther.m_fnGet),
          m_fnValidate(a_rcOther.m_fnValidate), m_uiMask(a_rcOther.m_uiMask)
    {
    }
    virtual ~TGUIStateVarSpec() {}
    virtual TGUIPropertySpec *Clone() const { return new TGUIStateVarSpec(*this); }
    virtual void set(TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const
    {
        (a_pObject->*m_fnSet)(a_rcValue, m_uiMask);
    }
    virtual PPropertyValue get(const TGUIDeserialisable *a_pObject) const
    {
        return (const_cast<TGUIDeserialisable *>(a_pObject)->*m_fnGet)(m_uiMask);
    }
    virtual TBOOL validate(const TGUIDeserialisable *a_pObject, const PPropertyValue &a_rcValue) const
    {
        return (const_cast<TGUIDeserialisable *>(a_pObject)->*m_fnValidate)(a_rcValue, m_uiMask);
    }

    t_Setter m_fnSet;       // 0x28
    t_Getter m_fnGet;       // 0x30
    t_Validator m_fnValidate; // 0x38: never set
    TUINT m_uiMask;         // 0x40
};

// The deleting destructors inline the call (no out-of-line copy is linked).
inline void TGUIWidget::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

#endif

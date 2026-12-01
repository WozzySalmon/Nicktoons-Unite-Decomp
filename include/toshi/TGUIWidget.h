#ifndef TOSHI_TGUIWIDGET_H
#define TOSHI_TGUIWIDGET_H

#include "toshi/TGUIDeserialisable.h"
#include "toshi/TDList.h"
#include "toshi/TInputInterface.h"

// The base of GUI widgets, as in OpenBarnyard (TGUI/TGUIWidget.h). The slots
// below are the ones the game's input context calls; they are listed here so
// that overrides don't create new slots and shift the vtable.
struct TGUIWidgetAction;
struct TGUIWidgetInfo;
class TGUIStyleParameterInfo;

struct TGUIStateVarInfo {
    TPString8 m_strName; // 0x0
    TUINT m_uiMask;      // 0x4
};

class TGUIWidget : public TGUIDeserialisable {
public:
    enum State {
        State_Enabled = 1,
        State_Focused = 2,
        State_Visible = 4,
        State_Rollover = 8,
        State_Selected = 0x10
    };

    enum NeighbourDirection {
        NeighbourDirection_North = 0,
        NeighbourDirection_East = 1,
        NeighbourDirection_South = 2,
        NeighbourDirection_West = 3,
        NeighbourDirection_Previous = 4,
        NeighbourDirection_Next = 5,
        NeighbourDirection_NUMOF = 6
    };

    static TClass ms_oClass;


    TGUIWidget() __asm__("fn_7F26E594");
    TGUIWidget(const TGUIWidget &a_rOther) __asm__("fn_7F26E6A8");
    virtual ~TGUIWidget();
    virtual TBOOL Deserialise(const PProperties *a_pProperties) __asm__("fn_7F271FD4");
    virtual TINT GetPropertyCount() const __asm__("fn_7F2737B4");
    virtual const TGUIPropertySpec *FindPropertyInfo(const TPString8 &a_rName) const __asm__("fn_7F2734FC");
    virtual const TGUIPropertySpec *GetPropertyInfo(TINT a_iIndex) const __asm__("fn_7F273838");
    virtual TBOOL ValidatePropertyInfo(const TGUIPropertySpec *a_pSpec) const __asm__("fn_7F27355C");
    virtual TBOOL Serialise(PProperties *a_pProperties) __asm__("fn_7F272A88");
    // Main had this as Unk7F082B5C(TFLOAT); the original's slot 11 is
    // fn_7F276674, a no-argument getter (lbl_80195FB4), so that signature
    // belongs to another class. TGUIWindow's vtable proves this one.
    virtual PropertySet *GetPropertyInfoOrderedSet() const __asm__("fn_7F26D94C");
    virtual void *GetWidgetInfo() = 0;                 // slot 12

    // Slots 13-43, from OpenBarnyard's TGUIWidget.h; the ones this game does
    // not name keep their addresses.
    virtual void ResetParameters() __asm__("fn_7F26EC68");
    virtual TGUIWidget *Clone() const = 0; // slot 14, pure in this game
    virtual void Unk7F271FAC() __asm__("fn_7F271FAC");
    virtual TBOOL ManagesChildren() const __asm__("fn_7F27638C");
    virtual TBOOL AllowsChildren() const __asm__("fn_7F276394");
    virtual TBOOL AcceptsFocus() const __asm__("fn_7F27639C");
    // The original's code reads the widget argument in all four slots
    // (fn_7F273D34, fn_7F273E64, fn_7F273EA4 and fn_7F273EE4).
    virtual TGUIWidget *AllowsFocus(TGUIWidget *a_pWidget) __asm__("fn_7F273D34");
    virtual void NotifyDescendantAddition(TGUIWidget *a_pWidget) __asm__("fn_7F273E64");
    virtual void NotifyDescendantRemoval(TGUIWidget *a_pWidget) __asm__("fn_7F273EA4");
    virtual void NotifyDescendantRemoved(TGUIWidget *a_pWidget, TGUIWidget *a_pOldParent)
        __asm__("fn_7F273EE4");
    virtual void NotifyFocusLost(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus) __asm__("fn_7F273F24");
    virtual void NotifyFocusGained(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus) __asm__("fn_7F273F58");
    virtual void Unk7F27412C() __asm__("fn_7F27412C");
    virtual TBOOL OnButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
        __asm__("fn_7F274130");
    virtual TBOOL OnButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
        __asm__("fn_7F274218");
    virtual TBOOL OnButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
        __asm__("fn_7F27426C");
    virtual void Unk7F2742C0() __asm__("fn_7F2742C0");
    virtual TBOOL OnAxisMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions)
        __asm__("fn_7F274314");
    virtual TBOOL OnPointerMove(TINT a_iX, TINT a_iY) __asm__("fn_7F274368");
    virtual void Unk7F274370() __asm__("fn_7F274370");
    virtual void Unk7F27439C() __asm__("fn_7F27439C");
    virtual void Unk7F274650() __asm__("fn_7F274650");
    virtual void Pack() __asm__("fn_7F2763A4");
    virtual void Layout() = 0; // slot 36, pure in this game
    virtual void Unk7F272474() __asm__("fn_7F272474");
    virtual void Unk7F2725B4() __asm__("fn_7F2725B4");
    virtual void Unk7F2728E0() __asm__("fn_7F2728E0");
    virtual void Unk7F272D28() __asm__("fn_7F272D28");
    virtual void Unk7F272DEC() __asm__("fn_7F272DEC");
    virtual void Unk7F272EE4() __asm__("fn_7F272EE4");
    virtual void NotifyParentChange(TGUIWidget *a_pParent) __asm__("fn_7F2730CC");

    struct StateSlaveInfo : public TDList<StateSlaveInfo>::TNode {
        TGUIWidget *m_pSlave; // 0x8
        TUINT m_uiMask;       // 0xC
    };

    typedef TBOOL (TGUIWidget::*RecurseCallback)(void *a_pUserData);

    TGUIWidget *FindNamedChild(const TPString8 &a_rName) const __asm__("fn_7F273BC4");
    void AddStateSlave(TGUIWidget *a_pSlave, TUINT a_uiMask) __asm__("fn_7F274084");
    void RecurseTree(void *a_pPre, void *a_pPost, RecurseCallback a_fnCallback, void *a_pUserData)
        __asm__("fn_7F274CE4");
    TBOOL CanFocus() __asm__("fn_7F273E0C");
    // Updates a widget after one of the style's parameters or fixed
    // properties changed (fn_7F274ED8).
    void NotifyStyleChanged() __asm__("fn_7F274ED8");
    // The setters/getters behind a style parameter's property spec
    // (fn_7F273988 and fn_7F273A48).
    void Set_style_parameter(const PPropertyValue &a_rcValue, TGUIStyleParameterInfo *a_pParameter) __asm__("fn_7F273988");
    PPropertyValue Get_style_parameter(TGUIStyleParameterInfo *a_pParameter) const __asm__("fn_7F273A48");
    TBOOL serialise_stateslaves_callback(void *a_pUserData);
    static NeighbourDirection GetDirectionEnum(const TPString8 &a_rName) __asm__("fn_7F2754B4");
    static TPString8 *GetDirectionName(NeighbourDirection a_eDirection) __asm__("fn_7F2754A0");

    const TPString8 &GetName() const { return m_strName; }
    TDList<StateSlaveInfo> &GetStateSlaveList() { return m_oStateSlaves; }
    const TDList<StateSlaveInfo> &GetStateSlaveList() const { return m_oStateSlaves; }

    static PropertySet *ms_oPropertySet __asm__("lbl_80195F8C");
    static TGUIWidgetInfo ms_oWidgetInfo __asm__("lbl_8012E28C");

    TUINT8 m_aUnk04[0x38];   // 0x04..0x3B
    TGUIWidget *m_pParent;   // 0x3C
    TUINT8 m_aUnk40[0x10];   // 0x40..0x4F
    TDList<StateSlaveInfo> m_oStateSlaves; // 0x50
    TGUIWidgetAction *m_pActionListHead; // 0x58
    TUINT8 m_aUnk5C[0x4];    // 0x5C..0x5F
    TPString8 m_strName;     // 0x60
    TINT16 m_iUnk64;         // 0x64
    TINT16 m_iUnk66;         // 0x66
    TUINT8 m_aUnk68[0x4];    // 0x68..0x6B
    TINT16 m_iWidth;         // 0x6C
    TINT16 m_iHeight;        // 0x6E
    TUINT8 m_aUnk70[0x1C];   // 0x70..0x8B
    TBOOL m_bLayoutValid;    // 0x8C
    TUINT8 m_aUnk90[0x4];    // 0x90..0x93
    TUINT m_uiState;         // 0x94
};

// A widget's description, as in OpenBarnyard (TGUIWidgetInfo.h). The fields
// main had at 0x0..0x40 are the same ones; the array and state-variable
// helpers are inline here (their functions live in other units).
struct TGUIWidgetInfo {
    typedef TGUIDeserialisable::PropertySet PropertySet;

    TGUIWidgetInfo() __asm__("fn_7F26D954");
    ~TGUIWidgetInfo();
    void Clear() __asm__("fn_7F26E130");
    void SetWidgetName(const TPString8 &a_rName) __asm__("fn_7F26DEEC");
    void SetWidgetLabel(const TPString8 &a_rLabel) __asm__("fn_7F26DF98");
    void SetProperties(PropertySet *a_pSet, PropertySet *a_pOrderedSet) __asm__("fn_7F26DEE0");
    void SetConcrete(TBOOL a_bConcrete) __asm__("fn_7F26E014");
    void AddStateVars(const TArray<TGUIStateVarInfo> &a_rStateVars) __asm__("fn_7F26D9B8");
    const TGUIStateVarInfo *GetStateVarInfo(const TPString8 &a_rName) const __asm__("fn_7F26E3AC");

    void AddComponentName(const TPString8 &a_rName) { m_aComponentNames.Push(a_rName); }
    // TGUIStyle reads the other component-name array, whose count is at
    // 0x1C and whose data pointer is at 0x24.
    TINT GetComponentCount() const { return m_oUnk1C.m_iCount; }
    const TPString8 &GetComponentName(TINT a_iIndex) const { return m_oUnk1C.m_pData[a_iIndex]; }
    TINT GetComponentIndex(const TPString8 &a_rName) const __asm__("fn_7F26E3FC");
    const TPString8 &GetWidgetName() const { return m_strWidgetName; }
    PropertySet *GetProperties() const { return m_pProperties; }
    const TGUIPropertySpec *GetPropertyInfo(const TPString8 &a_rName) const __asm__("fn_7F275084");
    TINT GetStateVarCount() const { return m_aStateVars.Size(); }
    const TGUIStateVarInfo *GetStateVarInfo(TINT a_iIndex) const { return &m_aStateVars[a_iIndex]; }

    TPString8 m_strWidgetName;              // 0x0
    TPString8 m_strWidgetLabel;             // 0x4
    const TClass *m_pClass;                 // 0x8
    TArray<TPString8> m_aComponentNames;    // 0xC: main's member, used by AddComponentName
    struct TUnk7F26D954 {
        TINT m_iCount;                      // 0x1C: count of the array TGUIStyle reads
        TUINT8 m_aUnk20[4];                 // 0x20
        TPString8 *m_pData;                 // 0x24
    } m_oUnk1C;
    TArray<TGUIStateVarInfo> m_aStateVars;  // 0x28
    PropertySet *m_pProperties;             // 0x38
    PropertySet *m_pOrderedProperties;      // 0x3C
    TUINT m_uiActions;                      // 0x40
    TBOOL m_bConcrete;                      // 0x44
};

struct TGUIWidgetAction {
    TGUIWidgetAction *m_pNext;  // 0x0
    TUINT8 m_aUnk04[0x10];      // 0x4
    TINT m_iDoodad;             // 0x14
    const TWCHAR *m_pLabel;     // 0x18
    TINT m_iCommand;            // 0x1C
    TBOOL m_bEnabled;           // 0x20
    TUINT8 m_aUnk24[0x34];      // to the next node
};

#endif

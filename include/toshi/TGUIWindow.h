#ifndef TOSHI_TGUIWINDOW_H
#define TOSHI_TGUIWINDOW_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIWidget.h"
#include "toshi/TSortedArray.h"

class TGUIPropertySpecSimple;
class PPropertyValue;

// A widget that owns the focus navigation of its children, as in
// OpenBarnyard (TGUI/TGUIWindow.h). The class is abstract in this game.
// Its focus map is a sorted TArray of 0xC-byte entries.
class TGUIWindow : public TGUIWidget {
    TDECLARE_CLASS();

public:
    // The widget and direction an entry is sorted by (a name made up here).
    // The original default-constructs it (TNULL, NeighbourDirection_NUMOF)
    // and then copies a filled one in: GetFocusNeighbour's key and the
    // elements of a grown focus map show both steps.
    struct FocusKey {
        FocusKey() : m_pWidget(TNULL), m_eDirection(NeighbourDirection_NUMOF) {}
        FocusKey(TGUIWidget *a_pWidget, NeighbourDirection a_eDirection) : m_pWidget(a_pWidget), m_eDirection(a_eDirection) {}
        TGUIWidget *m_pWidget;          // 0x0
        NeighbourDirection m_eDirection; // 0x4
    };
    struct FocusNeighbour : public FocusKey {
        FocusNeighbour() {}
        FocusNeighbour(const FocusKey &a_rcKey) { FocusKey::operator=(a_rcKey); }
        // DeserialiseFocusMap's entry: the key is copied in, not assigned
        // over the defaults.
        FocusNeighbour(const FocusKey &a_rcKey, TGUIWidget *a_pNeighbour) : FocusKey(a_rcKey), m_pNeighbour(a_pNeighbour) {}
        // The key as one 8-byte block, then the neighbour (the original's
        // copies in TSortedArray::InsertGap and NotifyDescendantRemoval
        // load and store the first two words together).
        FocusNeighbour &operator=(const FocusNeighbour &a_rcOther)
        {
            FocusKey::operator=(a_rcOther);
            m_pNeighbour = a_rcOther.m_pNeighbour;
            return *this;
        }
        TGUIWidget *m_pNeighbour;       // 0x8
        ~FocusNeighbour() {}
    };

    // Orders the focus map by widget, then direction.
    struct FocusNeighbourSort {
        TINT operator()(const FocusNeighbour &a_rcA, const FocusNeighbour &a_rcB) const
        {
            TINT iCompare = (TINT)a_rcA.m_pWidget - (TINT)a_rcB.m_pWidget;
            if (iCompare != 0)
                return iCompare;
            return (TINT)a_rcA.m_eDirection - (TINT)a_rcB.m_eDirection;
        }
    };
    typedef TSortedArray<FocusNeighbour, FocusNeighbourSort> FocusMap;

    typedef void (TGUIWindow::*t_Setter)(const PPropertyValue &);
    typedef PPropertyValue (TGUIWindow::*t_Getter)() const;

    // OpenBarnyard's copy constructor; the original linker dropped it (the
    // class is abstract here), but its strings open the unit's .rodata.
    TSTRIPPED TGUIWindow(const TGUIWindow &a_rcOther);
    virtual ~TGUIWindow();
    TSTRIPPED void operator delete(void *a_pThis);
    virtual TBOOL Deserialise(const PProperties *a_pProperties);
    virtual TBOOL Serialise(PProperties *a_pProperties);

    virtual PropertySet *GetPropertyInfoSet() const;
    virtual PropertySet *GetPropertyInfoOrderedSet() const;

    virtual void ResetParameters();
    virtual void NotifyDescendantRemoval(TGUIWidget *a_pWidget);
    virtual void NotifyFocusLost(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus);
    virtual void NotifyFocusGained(TGUIWidget *a_pNewFocus, TGUIWidget *a_pOldFocus);
    virtual void NotifyParentChange(TGUIWidget *a_pParent);

    // Slot 44 (new in this class).
    virtual TGUIWidget *GetAutoFocus();

    void SetFocusNeighbour(TGUIWidget *a_pWidget, NeighbourDirection a_eDirection, TGUIWidget *a_pNeighbour);
    TGUIWidget *GetFocusNeighbour(TGUIWidget *a_pWidget, NeighbourDirection a_eDirection);
    TGUIWidget *FindFocusNeighbour(TGUIWidget *a_pWidget, NeighbourDirection a_eDirection);

    // Index of the first entry with the widget and the direction, -1 if none.
    // Inlined into GetFocusNeighbour and SetFocusNeighbour in this game.

    TBOOL DeserialiseFocusMap(const PProperties *a_pProperties);
    TBOOL DeserialiseStateSlaves(const PProperties *a_pProperties);
    TBOOL SerialiseFocusMap(PProperties *a_pProperties);

    void Set_default_focus_property(const PPropertyValue &a_rcValue);
    PPropertyValue Get_default_focus_property() const;

    struct SerialiseStateSlavesData {
        TGUIWindow *pWindow;     // 0x0
        PProperties *pProperties; // 0x4
    };

    static PropertySet *ms_oPropertySet;
    static PropertySet *ms_oPropertySetOrdered;
    static TGUIWidgetInfo ms_pWidgetInfo;
    static TPString8Static str_focusmap;
    static TPString8Static str_neighbour;
    static TPString8Static str_default_focus;
    static TPString8Static str_stateslaves;

    // Inline in the original's class (emitted after the static initialiser).
    void *GetWidgetInfo() { return &ms_pWidgetInfo; }
    TBOOL AcceptsFocus() const { return m_pDefaultFocus != TNULL; }

    TGUIWidget *m_pDefaultFocus; // 0x98
    TGUIWidget *m_pLastFocus;    // 0x9C
    FocusMap m_aFocusMap; // 0xA0
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void TGUIWindow::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

#endif

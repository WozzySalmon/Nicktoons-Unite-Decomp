#ifndef TOSHI_TGUIWINDOW_H
#define TOSHI_TGUIWINDOW_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIWidget.h"

class TGUIPropertySpecSimple;
class PPropertyValue;

// A widget that owns the focus navigation of its children, as in
// OpenBarnyard (TGUI/TGUIWindow.h). The class is abstract in this game.
// Its focus map is a sorted TArray of 0xC-byte entries.
class TGUIWindow : public TGUIWidget {
    TDECLARE_CLASS();

public:
    struct FocusNeighbour {
        TGUIWidget *m_pWidget;          // 0x0
        NeighbourDirection m_eDirection; // 0x4
        TGUIWidget *m_pNeighbour;       // 0x8
        ~FocusNeighbour() {}
    };

    typedef void (TGUIWindow::*t_Setter)(const PPropertyValue &);
    typedef PPropertyValue (TGUIWindow::*t_Getter)() const;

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
    TINT FindFocusNeighbourEntry(const FocusNeighbour &a_rcKey) const TSTRIPPED;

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
    TArray<FocusNeighbour> m_aFocusMap; // 0xA0
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void TGUIWindow::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

// Its out-of-line copy was removed by the original linker.
inline TINT TGUIWindow::FindFocusNeighbourEntry(const FocusNeighbour &a_rcKey) const
{
    TINT iLow = 0;
    TINT iHigh = m_aFocusMap.Size() - 1;
    while (iLow <= iHigh) {
        TINT iMiddle = (iLow + iHigh) >> 1;
        const FocusNeighbour &rcEntry = m_aFocusMap[iMiddle];
        TINT iCompare = (TINT)rcEntry.m_pWidget - (TINT)a_rcKey.m_pWidget;
        if (iCompare == 0)
            iCompare = (TINT)rcEntry.m_eDirection - (TINT)a_rcKey.m_eDirection;
        if (iCompare < 0)
            iHigh = iMiddle - 1;
        else if (iCompare > 0)
            iLow = iMiddle + 1;
        else {
            while (iMiddle > iLow && m_aFocusMap[iMiddle - 1].m_pWidget == a_rcKey.m_pWidget &&
                   m_aFocusMap[iMiddle - 1].m_eDirection == a_rcKey.m_eDirection)
                iMiddle--;
            return iMiddle;
        }
    }
    return -1;
}

#endif

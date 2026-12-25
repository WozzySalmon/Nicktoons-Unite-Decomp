#ifndef TOSHI_TGUISCREEN_H
#define TOSHI_TGUISCREEN_H

#include "toshi/TGUIMemory.h"
#include "toshi/TGUIWidget.h"
#include "toshi/TGUIInputManager.h"
#include "toshi/TNodeList.h"
#include "toshi/TEvent.h"
#include "toshi/TArray.h"
#include "toshi/TClass.h"

#include "toshi/TCountedStack.h"

class TGUIInputContext;
class TGUIDisplayContext;
class TGUIAudioContext;
class TGUITextureSection;

// Thrown by the focus change emitter of a screen (OpenBarnyard's
// TGUIEvents.h); declared like TGUIRolloverEvent.
struct TGUIFocusChangeEvent {
    TGUIFocusChangeEvent(TGUIWidget *a_pOldFocus, TGUIWidget *a_pNewFocus)
    {
        pOldFocus = a_pOldFocus;
        pNewFocus = a_pNewFocus;
    }
    TGUIFocusChangeEvent(const TGUIFocusChangeEvent &a_rOther)
        : pOldFocus(a_rOther.pOldFocus), pNewFocus(a_rOther.pNewFocus)
    {
    }

    TGUIWidget *pOldFocus; // 0x0
    TGUIWidget *pNewFocus; // 0x4
};

// Thrown by the rollover emitter of a screen when the widget under the
// pointer changes (OpenBarnyard's TGUIEvents.h). The user-declared copy
// constructor gives the event its stack slot where it is declared, below
// the address-taken locals (TGUIScreen::NotifyDescendantRemoved), and the
// constructor stores the new widget through the event's address.
struct TGUIRolloverEvent {
    TGUIRolloverEvent(TGUIWidget *a_pOldWidget, TGUIWidget *a_pNewWidget)
    {
        pOldWidget = a_pOldWidget;
        pNewWidget = a_pNewWidget;
    }
    TGUIRolloverEvent(const TGUIRolloverEvent &a_rOther)
        : pOldWidget(a_rOther.pOldWidget), pNewWidget(a_rOther.pNewWidget)
    {
    }

    TGUIWidget *pOldWidget; // 0x0
    TGUIWidget *pNewWidget; // 0x4
};

// The root widget of a GUI, as in OpenBarnyard's Toshi/TGUI/TGUIScreen.h:
// it paints the widgets, keeps the focused widget (and the focus grabs),
// moves the focus with the navigation actions and dispatches the input
// events to the input managers, the first of which is the screen itself.
// It is a node of a TNodeList too (the three words after the input
// manager's vtable at +0x98): its constructor stores the screen's own
// address as the node's links.
class TGUIScreen : public TGUIWidget, public TGUIInputManager, public TNodeList<TGUIScreen>::TNode {
    TDECLARE_CLASS();

public:
    enum Action {
        Action_North        = 0x200,
        Action_East         = 0x400,
        Action_South        = 0x800,
        Action_West         = 0x1000,
        Action_Navigate     = Action_North | Action_East | Action_South | Action_West,
        Action_PointerMove  = 0x2000,
        Action_PointerClick = 0x10000
    };

    enum { MAX_INPUT_MANAGERS = 8 };

    TGUIScreen();
    TGUIScreen(const TGUIScreen &a_rcOther);
    virtual ~TGUIScreen();
    // From TGUI's pile (toshi/TGUIMemory.h).
    static TSTRIPPED void *operator new(TUINT a_uiSize);
    TSTRIPPED void operator delete(void *a_pThis);

    virtual TBOOL Deserialise(const PProperties *a_pProperties);
    virtual TBOOL Serialise(PProperties *a_pProperties);
    virtual PropertySet *GetPropertyInfoSet() const;
    virtual PropertySet *GetPropertyInfoOrderedSet() const;
    virtual void *GetWidgetInfo();
    virtual TGUIWidget *Clone() const;

    // TGUIScreen is also the first input manager of its own stack.
    virtual TBOOL DoButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL DoButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL DoButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL DoAxisMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL DoPointerMove(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual void DoRolloverUpdate();

    virtual TGUIWidget *AllowsFocus(TGUIWidget *a_pWidget);
    virtual void NotifyDescendantAddition(TGUIWidget *a_pWidget);
    virtual void NotifyDescendantRemoval(TGUIWidget *a_pWidget);
    virtual void NotifyDescendantRemoved(TGUIWidget *a_pWidget, TGUIWidget *a_pOldParent);
    virtual TBOOL OnButtonPress(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL OnButtonRepeat(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual TBOOL OnButtonRelease(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    virtual void Pack();
    virtual void Layout(TINT16 a_iMaxWidth, TINT16 a_iMaxHeight);

    // TGUIScreen's own functions (OpenBarnyard's names).
    void Paint(TGUIWidget *a_pWidget);
    void ChangeWidgetFocus(TGUIWidget *a_pWidget, TBOOL a_bExact);
    TBOOL MoveFocus(TGUIWidget::NeighbourDirection a_eDirection);
    void ReleasePointer(TGUIWidget *a_pWidget);
    void ReleaseFocus(TGUIWidget *a_pWidget);
    TBOOL NotifyInputEvent(TInputInterface::InputEvent *a_pEvent);
    TBOOL UpdatePointerPosition(TInputInterface::InputEvent *a_pEvent, TUINT a_uiActions);
    void SetInputContext(TGUIInputContext *a_pInputContext);
    TBOOL SetPointerPosition(TINT a_iX, TINT a_iY);
    void SetPointerVisible(TBOOL a_bVisible);
    TBOOL UpdateRollover(TGUIWidget *a_pWidget, TINT a_iX, TINT a_iY);
    void ApplyPointerAccel(TINT &a_rX, TINT &a_rY);
    void NotifyDescendantCantFocus(TGUIWidget *a_pWidget);
    TGUIWidget *HitTestDeepest(TINT a_iX, TINT a_iY, TINT *a_pX, TINT *a_pY,
                            TINT a_iMask1, TINT a_iMask2) __asm__("HitTestDeepest__10TGUIWidgetiiRiT3UiUi");
    void NotifyFocusGained();
    // The same function (a four-byte one) called with the widget.
    void NotifyDescendantCanFocus(TGUIWidget *a_pWidget) __asm__("NotifyFocusGained__10TGUIScreen");

    // Inline, defined in game/AMessageBoxHudElement.cpp: defined here, its
    // int-to-float constant would join TGUIScreen.cpp's .rodata.
    TFLOAT GetWidth() const;

    TEmitter<TGUIScreen, TGUIFocusChangeEvent> m_oFocusChangeEmitter; // 0xA8
    TGenericEmitter m_oRolloverEmitter;      // 0xB4
    TGenericEmitter m_oScreenPaintEmitter;   // 0xC0
    TGUIDisplayContext *m_pDisplayContext;   // 0xCC
    TGUIAudioContext *m_pAudioContext;       // 0xD0
    TGUIInputContext *m_pInputContext;       // 0xD4
    TINT m_iInputManagerTop;                 // 0xD8
    TGUIInputManager *m_apInputManagers[MAX_INPUT_MANAGERS]; // 0xDC
    TGUIWidget *m_pFocusedWindow;            // 0xFC
    TGUIWidget *m_pFocusedWidget;            // 0x100
    TGUIWidget *m_pPointerGrabWidget;        // 0x104
    TArray<TGUIWidget *> m_aFocusGrabs;      // 0x108
    TGUIWidget *m_pWidgetUnderPointer;       // 0x118
    TBOOL m_bRolloverUpdated;                // 0x11C
    TBOOL m_bAllowRolloverUpdate;            // 0x120
    TINT m_iPointerX;                        // 0x124
    TINT m_iPointerY;                        // 0x128
    TFLOAT m_fPointerSpeed;                  // 0x12C
    TINT16 m_iNavigateSound;                 // 0x130
    TINT16 m_iNavigateFailSound;             // 0x132
    TGUITextureSection *m_pPointerImage;     // 0x134
    TINT m_iPointerHotSpotX;                 // 0x138
    TINT m_iPointerHotSpotY;                 // 0x13C
    TBOOL m_bPointerVisible;                 // 0x140
    TGUIWidget *m_pPaintContinuation;        // 0x144
    TINT m_iUnknown;                         // 0x148
    TINT m_iPointerAccelThreshold1;          // 0x14C
    TINT m_iPointerAccelThreshold2;          // 0x150
    TINT m_iPointerAccelMode;                // 0x154

    static PropertySet *ms_oPropertySet;
    static PropertySet *ms_oPropertySetOrdered;
    static TGUIWidgetInfo ms_pWidgetInfo;
};

// The out-of-line copies GCC emits with the vtable were left out by the
// original linker; the calls are inlined.
inline void *TGUIScreen::operator new(TUINT a_uiSize)
{
    return TGUINew(a_uiSize);
}

inline void TGUIScreen::operator delete(void *a_pThis)
{
    TGUIDelete(a_pThis);
}

#endif

#ifndef GAME_AGAMESTATE_H
#define GAME_AGAMESTATE_H

#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TInputInterface.h"

class AMessageBoxHudElement;
class AGUIPicture;

// OpenBarnyard's AGameState::HUDParams with one word less (0x24 bytes). Its
// code is a source file of its own (game/Unk7F034AE8.cpp, which isn't
// decompiled yet) among the GUI files, between AGUIEffectManager's and
// AGUIGameHudChange's, so it is likely a class of its own here: the name is
// its constructor's address. Apply calls a function of the GUI system
// (fn_7F03682C) without using the parameters; Remove does nothing.
class AHUDParams {
public:
    AHUDParams();
    ~AHUDParams();

    void Apply();
    void Remove();
    void SetFlags(TUINT32 a_uiFlags);

    TUINT32 m_uiFlags;     // 0x0
    TUINT32 m_aUnk04[4];   // 0x4
    TUINT32 m_aUnk14[4];   // 0x14
};

// The base of the game states (0x58 bytes), as in OpenBarnyard: a state is
// in its owner's list of child states, and most of its virtual functions
// call the same function of each child. This version also has a timed
// message box (0x38) and a GUI rectangle over the screen (0x54). The own
// virtual functions keep their addresses' names; the names after
// OnUpdate are OpenBarnyard's (the order and what they do agree), the
// others are guesses or Unk. Those emitted after the static initialiser
// are inline, defined after the class in that order. The code is in
// src/game/AGameState.cpp.
class AGameState : public TObject, public T2GenericDList::Node {
    TDECLARE_CLASS();

public:
    AGameState();
    virtual ~AGameState();

    // The functions that return TTRUE once a child returns TTRUE.
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    // The state controller calls it with each input event before the
    // commands (see ProcessCommand).
    virtual void OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pInputEvent);
    // OpenBarnyard's ProcessCommand: the state controller calls it with
    // each command the input event maps to. Each child is called with its
    // own input map pushed.
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL OnDeviceRemoved(void *a_pUnk);
    virtual TBOOL OnDeviceInserted(void *a_pUnk);
    virtual TBOOL Unk9(void *a_pUnk1, void *a_pUnk2);

    // The message box: shown for a time, unless a message with a higher
    // priority is showing.
    virtual TBOOL IsMessageShown();
    virtual void ShowMessage(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iPriority);
    virtual void HideMessage();

    virtual TBOOL UpdatesWhilePaused();
    // Opens the controller-removed state instead while a controller is
    // missing (AreControllersPresent).
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    // Calls the children's OnDeactivate, not their OnSuspend.
    virtual void OnSuspend();
    virtual void OnResume(AGameState *a_pPreviousState);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void Unk21();
    virtual void Unk22();
    virtual TINT CheckForControllerRemoval();
    // Passed to the controller-removed state's constructor.
    virtual TINT PauseOnControllerReinserted();

    // Returns TTRUE (the controllers are there?).
    TBOOL AreControllersPresent();

    void AddChildState(AGameState *a_pChildState);
    // Takes a_pChildState out of its list, removes and deletes it.
    void RemoveChildState(AGameState *a_pChildState);
    // Sets the colour index; the rectangle is shown for index 1 only.
    void SetColourIndex(TINT a_iIndex);
    static void SetColour(TINT a_iIndex, TUINT32 a_uiColour);
    // Callers pass the state, but it isn't used.
    void RemoveSelf();

    AHUDParams m_HUDParams;             // 0xC
    T2DList<AGameState> m_ChildStates;    // 0x30
    AMessageBoxHudElement *m_pMessageBox;          // 0x38
    TFLOAT m_fMessageTime;                // 0x3C
    TINT m_iColourIndex;                  // 0x40
    void *m_pInputMap;                    // 0x44
    AGameState *m_pOwnerState;            // 0x48
    TINT m_iMessagePriority;              // 0x4C: -2000 when none
    TUINT8 m_bStateFlags;                      // 0x50
    AGUIPicture *m_pRectangle;           // 0x54
};

inline void AGameState::OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent) {}
inline TBOOL AGameState::IsMessageShown() { return m_fMessageTime > 0.0f; }
inline TBOOL AGameState::UpdatesWhilePaused() { return TFALSE; }
inline TINT AGameState::CheckForControllerRemoval() { return 0; }
inline TINT AGameState::PauseOnControllerReinserted() { return 0; }

#endif

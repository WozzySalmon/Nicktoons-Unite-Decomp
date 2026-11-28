#ifndef GAME_AGAMESTATE_H
#define GAME_AGAMESTATE_H

#include "toshi/TObject.h"
#include "toshi/T2DList.h"

class TUnk7F215A70;
class TUnk7F038C88;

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
    // OpenBarnyard's HUDParams with one word less (0x24 bytes). Its code is
    // in game/Unk7F034AE8.cpp, which isn't decompiled yet: Apply passes the
    // parameters to the GUI system, Remove does nothing.
    struct HUDParams {
        HUDParams() __asm__("fn_7F034AE8");
        ~HUDParams();

        void Apply() __asm__("fn_7F034B38");
        void Remove() __asm__("fn_7F034B5C");
        void SetFlags(TUINT32 a_uiFlags) __asm__("fn_7F034B60");

        TUINT32 m_uiFlags;     // 0x0
        TUINT32 m_aUnk04[4];   // 0x4
        TUINT32 m_aUnk14[4];   // 0x14
    };

    AGameState();
    virtual ~AGameState();

    // The functions that return TTRUE once a child returns TTRUE.
    virtual TBOOL ProcessInput(const void *a_pInputEvent) __asm__("fn_7F0102FC");
    virtual void Unk4() __asm__("fn_7F011534");
    virtual TBOOL Unk5(void *a_pUnk) __asm__("fn_7F0103CC");
    // Each child is called with its own input map pushed.
    virtual TBOOL Unk6(void *a_pUnk1, void *a_pUnk2) __asm__("fn_7F01049C");
    virtual TBOOL Unk7(void *a_pUnk) __asm__("fn_7F0105A0");
    virtual TBOOL Unk8(void *a_pUnk) __asm__("fn_7F010670");
    virtual TBOOL Unk9(void *a_pUnk1, void *a_pUnk2) __asm__("fn_7F010740");

    // The message box: shown for a time, unless a message with a higher
    // priority is showing.
    virtual TBOOL IsMessageShown() __asm__("fn_7F011538");
    virtual void ShowMessage(void *a_pText, TFLOAT a_fTime, TINT a_iPriority) __asm__("fn_7F0109F4");
    virtual void HideMessage() __asm__("fn_7F010AAC");

    virtual TBOOL Unk13() __asm__("fn_7F011554");
    // Opens the controller-removed state instead while a controller is
    // missing (Unk7F010818).
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F010820");
    virtual void OnInsertion() __asm__("fn_7F010C3C");
    virtual void OnRemoval() __asm__("fn_7F010E0C");
    // Calls the children's OnDeactivate, not their OnSuspend.
    virtual void OnSuspend() __asm__("fn_7F010FE0");
    virtual void OnResume(AGameState *a_pPreviousState) __asm__("fn_7F010F1C");
    virtual void OnActivate() __asm__("fn_7F01120C");
    virtual void OnDeactivate() __asm__("fn_7F0112C0");
    virtual void Unk21() __asm__("fn_7F010AFC");
    virtual void Unk22() __asm__("fn_7F010B9C");
    virtual TINT Unk23() __asm__("fn_7F01155C");
    // Passed to the controller-removed state's constructor.
    virtual TINT Unk24() __asm__("fn_7F011564");

    // Returns TTRUE (the controllers are there?).
    TBOOL Unk7F010818() __asm__("fn_7F010818");

    void AddChildState(AGameState *a_pChildState) __asm__("fn_7F01109C");
    // Takes a_pChildState out of its list, removes and deletes it.
    void RemoveChildState(AGameState *a_pChildState) __asm__("fn_7F0110EC");
    // Sets the colour index; the rectangle is shown for index 1 only.
    void SetColourIndex(TINT a_iIndex) __asm__("fn_7F011158");
    static void SetColour(TINT a_iIndex, TUINT32 a_uiColour) __asm__("fn_7F0111D8");
    static void Unk7F0111E8() __asm__("fn_7F0111E8");

    HUDParams m_HUDParams;                // 0xC
    T2DList<AGameState> m_ChildStates;    // 0x30
    TUnk7F215A70 *m_pMessageBox;          // 0x38
    TFLOAT m_fMessageTime;                // 0x3C
    TINT m_iColourIndex;                  // 0x40
    void *m_pInputMap;                    // 0x44
    AGameState *m_pOwnerState;            // 0x48
    TINT m_iMessagePriority;              // 0x4C: -2000 when none
    TUINT8 m_bUnk50;                      // 0x50
    TUnk7F038C88 *m_pRectangle;           // 0x54
};

inline void AGameState::Unk4() {}
inline TBOOL AGameState::IsMessageShown() { return m_fMessageTime > 0.0f; }
inline TBOOL AGameState::Unk13() { return TFALSE; }
inline TINT AGameState::Unk23() { return 0; }
inline TINT AGameState::Unk24() { return 0; }

#endif

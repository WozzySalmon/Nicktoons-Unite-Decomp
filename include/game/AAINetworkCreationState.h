#ifndef GAME_AAINETWORKCREATIONSTATE_H
#define GAME_AAINETWORKCREATIONSTATE_H

#include "game/AGameState.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk7F21A4EC.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TString16.h"
#include "toshi/TVector4.h"

class TUnk7F2AE940;
class AFreeCamera;
class AAINode;
class AAILink;
class ANTWorldEntity;

// The debug buttons' frame style (game/TUnk7F203068.cpp).
extern const TUnk7F21A4ECStyle g_oDebugButtonStyle __asm__("lbl_800A3048");

// The debug button of the AI network editor (0xDC bytes, code in
// game/TUnk7F203068.cpp): a GUI element with a
// label and a callback that it calls when it is clicked. Only the editor
// uses it.
class TUnk7F203068 : public TUnk7F21A4EC {
public:
    typedef void (*t_Callback)(TUnk7F203068 *a_pButton, void *a_pUserData);

    // a_pStyle is g_oDebugButtonStyle, a_pFont the debug font.
    TUnk7F203068(const void *a_pStyle, void *a_pFont);
    virtual ~TUnk7F203068();
    // Slot 1: follows the mouse and calls the callback.
    virtual void Tick(TFLOAT a_fDeltaTime);

    void SetText(const TWCHAR *a_wszText);
    void SetVisible(TBOOL a_bVisible);
    void SetCallback(t_Callback a_pfnCallback, void *a_pUserData) TSTRIPPED;

    TUnk7F2AE940 *m_pText;      // 0xB4
    t_Callback m_pfnCallback;   // 0xB8
    void *m_pUserData;          // 0xBC
    void *m_pFont;              // 0xC0
    TString16 m_strText;        // 0xC4
    TBOOL m_bUnkD0;             // 0xD0: set when the callback is called
    TBOOL m_bUnkD4;             // 0xD4
    TBOOL m_bPressed;           // 0xD8: the pointer holds the button down
};

inline void TUnk7F203068::SetCallback(t_Callback a_pfnCallback, void *a_pUserData)
{
    m_pUserData = a_pUserData;
    m_pfnCallback = a_pfnCallback;
}

// The AI network editor, a game state with a free camera and 18 debug
// buttons. The pointer selects and drags the nodes of the AI network
// (AAINetwork) and links them; the buttons delete, create and build them.
// OpenBarnyard's interior network editor (AInteriorNetworkPlacementState,
// written after this one) gives the meaning of the fields. The names of
// the functions are unknown: those that aren't a button's keep their
// addresses' names.
class AAINetworkCreationState : public AGameState {
    TDECLARE_CLASS();

public:
    enum MODE {
        MODE_SELECT = 0,
        MODE_DRAG = 1,
        MODE_NEW_LINK = 2,
        MODE_NEW_NODE = 3,
        MODE_FLOOD_CHECK = 5,
    };

    enum BUTTON {
        BUTTON_QUIT,
        BUTTON_DELETE_LINK,
        BUTTON_DELETE_NODE,
        BUTTON_TELEPORT_NODE,
        BUTTON_NEW_NODE,
        BUTTON_NEW_LINK,
        BUTTON_SAVE,
        BUTTON_AUTO_BUILD,
        BUTTON_CLEAR_AUTO_LINKS,
        BUTTON_CLEAR_LINKS,
        BUTTON_DELETE_ALL_NODES,
        BUTTON_CLEAR_AUTO_NODES,
        BUTTON_FLOOD_CHECK,
        BUTTON_AUTO_PLACE_NODES,
        BUTTON_TOGGLE_ENTITY_VIS,
        BUTTON_SNAP_TO_GRID,
        BUTTON_AUTO_BUILT,
        BUTTON_WALKABLE_LINK,
        NUM_BUTTONS
    };

    // A pointer button: held, and for how long.
    struct PointerButton {
        TBOOL m_bHeld;
        TFLOAT m_fTime;
    };

    // An entity that Toggle Entity Vis hid, with what to restore.
    struct HiddenEntity {
        TINT m_iUnk0;              // 0x0: the entity's Unk7F084614()
        TBOOL m_bUnk4;             // 0x4: bit 2 of its byte at 0xB8
        ANTWorldEntity *m_pEntity; // 0x8
    };

    // The buttons' user data points at m_pSelf, which holds the state.
    typedef AAINetworkCreationState *CallbackData;

    AAINetworkCreationState();
    virtual ~AAINetworkCreationState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent) __asm__("fn_7F1B222C");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    // Creates the buttons in a column at the top left, all as wide as the
    // widest.
    void CreateButtons();
    void DestroyButtons();
    // Shows the buttons of the mode (all of them in MODE_SELECT, those of
    // the selection only if something is selected).
    void SetMode(TINT a_iMode);

    // The buttons. The static functions are the callbacks; most of them
    // call the member of the same name.
    TBOOL OnQuit(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    TBOOL OnDeleteLink(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    TBOOL OnDeleteNode(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    TBOOL OnNewNode(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    TBOOL OnNewLink(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    TBOOL OnSave(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    TBOOL OnWalkableLink(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnQuitButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnDeleteLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnDeleteNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnTeleportNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnNewNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnNewLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnSaveButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnAutoBuildButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnClearAutoLinksButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnClearLinksButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnDeleteAllNodesButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnClearAutoNodesButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnFloodCheckButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnAutoPlaceNodesButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnToggleEntityVisButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnSnapToGridButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnAutoBuiltButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnWalkableLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);

    // Shows the labels of the selected link (TNULL: hides them).
    void SelectLink(AAILink *a_pLink);
    // Where the pointer's ray hits the ground (TFALSE: nothing hit).
    TBOOL PickGround(TVector4 &a_rOut, TVector4 *a_pRayStart, TVector4 *a_pRayDirection);
    // Moves a_rPosition to the 4-unit grid, onto the ground below or above.
    void SnapToGrid(TVector4 &a_rPosition);
    void OnPointerButtonDown(TINT a_iButton);
    void OnPointerButtonHeld(TINT a_iButton);
    void OnPointerButtonUp(TINT a_iButton);
    // Finds the node or link under the pointer.
    void UpdateHover() __asm__("fn_7F1B4050");

    static TINT ms_iNumInstances __asm__("lbl_80195C88");

    TINT m_iMode;                              // 0x58
    AFreeCamera *m_pCamera;                    // 0x5C
    TVector4 m_vCameraForward;                 // 0x60
    AAINode *m_pHoverNode;                     // 0x70
    AAILink *m_pHoverLink;                     // 0x74
    AAINode *m_pSelectedNode;                  // 0x78
    AAILink *m_pSelectedLink;                  // 0x7C
    PointerButton m_aPointerButtons[2];        // 0x80
    TINT m_iOldNetworkShow;                    // 0x90: network_show before the editor
    TBOOL m_bSnapToGrid;                       // 0x94
    TBOOL m_bFreeCamera;                       // 0x98: the camera takes the input
    AAINetworkCreationState *m_pSelf;          // 0x9C
    TUnk7F203068 *m_apButtons[NUM_BUTTONS];    // 0xA0
    TBOOL m_bEntitiesHidden;                   // 0xE8
    T2DynamicVector<HiddenEntity> m_oHiddenEntities; // 0xEC
    TBOOL m_bUnk104;                           // 0x104: cleared by the build buttons
    TBOOL m_bQuit;                             // 0x108
    TUINT8 m_aUnk10C[0x4];                     // 0x10C
};

#endif

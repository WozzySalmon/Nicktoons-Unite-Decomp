// Unit 0x7F010164-0x7F0115C4 (was game/Unk7F010164.cpp): AGameState
// (include/game/AGameState.h) and T2DList<AGameState>'s template copies.

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "toshi/TColor.h"
#include "game/AGameState.h"
#include "game/AControllerRemovedState.h"
#include "game/APlayerEntity.h"
#include "game/APlayerManager.h"
#include "game/AHudElementManager.h"
#include "game/T2GUIElement.h"
#include "game/AGUIPicture.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMessageBoxHudElement.h"

// The classes AGameState uses, named after their constructors or their
// instance pointers, with only what it uses.

// The input map manager (AApplication.cpp's AInputMapManagerView).
class AInputMapManagerView {
public:
    void PushInputMap(void *a_pInputMap) __asm__("PushInputMap__16AInputMapManagerP9AInputMap");
    void PopInputMap() __asm__("PopInputMap__16AInputMapManager");
    static AInputMapManagerView *ms_pSingleton __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");
};

// The game state controller (AApplication.h's AGameStateController, OpenBarnyard's
// AGameStateController).
class AGameStateController {
public:
    void PushState(AGameState *a_pState) __asm__("PushState__20AGameStateControllerP10AGameState");
    void PopCurrentState() __asm__("PopCurrentState__20AGameStateController");
    static AGameStateController *ms_pSingleton __asm__("_t10TSingleton1Z20AGameStateController.ms_pSingleton");
};

TDEFINE_CLASS(AGameState, TObject, 0x10000, 4);

// The rectangle's colour for each colour index.
static TColor s_aColours[2] __asm__("s_aColours") = { TColor(0), TColor(0x4C004C00) };

AGameState::AGameState()
{
    m_pMessageBox = TNULL;
    m_fMessageTime = 0.0f;
    m_iColourIndex = 0;
    m_pInputMap = TNULL;
    m_pOwnerState = TNULL;
    m_iMessagePriority = -2000;
    m_bStateFlags = TFALSE;
    m_pRectangle = TNULL;
}

AGameState::~AGameState()
{
    m_ChildStates.DeleteAll();

    if (m_pMessageBox) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox((AHudElement *)m_pMessageBox);
        delete m_pMessageBox;
        m_pMessageBox = TNULL;
    }
}

TBOOL AGameState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it) {
        if (it->ProcessInput(a_pInputEvent) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it) {
        if (it->ProcessInactiveDeviceInput(a_pInputEvent) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it) {
        AInputMapManagerView::ms_pSingleton->PushInputMap(it->m_pInputMap);
        TBOOL bResult = it->ProcessCommand(a_iCommand, a_pInputEvent);
        AInputMapManagerView::ms_pSingleton->PopInputMap();

        if (bResult == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::OnDeviceRemoved(void *a_pUnk)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it) {
        if (it->OnDeviceRemoved(a_pUnk) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::OnDeviceInserted(void *a_pUnk)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it) {
        if (it->OnDeviceInserted(a_pUnk) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::Unk9(void *a_pUnk1, void *a_pUnk2)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it) {
        if (it->Unk9(a_pUnk1, a_pUnk2) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::AreControllersPresent()
{
    return TTRUE;
}

TBOOL AGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (!AreControllersPresent()) {
        AControllerRemovedState *pState = new AControllerRemovedState(1, PauseOnControllerReinserted());
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;

        for (TINT i = 0; i < 4; i++) {
            if (pPlayers->m_apPlayers[i]->IsPlayerControlled())
                pState->AddController((TInputDeviceController *)pPlayers->m_aiControllers[i]);
        }

        AGameStateController::ms_pSingleton->PushState(pState);
    } else {
        for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(); it != m_ChildStates.End();) {
            AGameState *pState = it;
            ++it;
            pState->OnUpdate(a_fDeltaTime);
        }

        // The tests are written negated: `x > 0.0f` compiles to a `ble`
        // over the block, the original tests `<=` (and then `>=`) with a
        // cror (as an early return in an inline function does).
        if (m_pMessageBox && m_fMessageTime > 0.0f) {
            m_fMessageTime -= a_fDeltaTime;

            if (m_fMessageTime < 0.0f)
                HideMessage();
        }

        if (m_pRectangle)
            m_pRectangle->m_oPicture.m_iColour = s_aColours[m_iColourIndex].m_uiValue;
    }

    return TTRUE;
}

void AGameState::ShowMessage(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iPriority)
{
    if (m_fMessageTime <= 0.0f || a_iPriority > m_iMessagePriority) {
        if (m_pMessageBox && m_fMessageTime > 0.0f)
            HideMessage();

        m_fMessageTime = a_fTime;
        m_iMessagePriority = a_iPriority;

        if (m_pMessageBox) {
            m_pMessageBox->SetText(a_wszText, a_iPriority);
            m_pMessageBox->SetVisible(TTRUE);
        }
    }
}

void AGameState::HideMessage()
{
    m_fMessageTime = 0.0f;

    if (m_pMessageBox)
        m_pMessageBox->SetVisible(TFALSE);

    m_iMessagePriority = -2000;
}

void AGameState::Unk21()
{
    for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(), itEnd = m_ChildStates.End(); it != itEnd; ++it)
        it->Unk21();
}

void AGameState::Unk22()
{
    for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(), itEnd = m_ChildStates.End(); it != itEnd; ++it)
        it->Unk22();
}

void AGameState::OnInsertion()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnInsertion();

    m_HUDParams.Apply();

    TFLOAT fWidth;
    TFLOAT fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pRectangle = new AGUIPicture();
    m_pRectangle->SetSize(fWidth, fHeight);
    // One expression: the original loads the pointer once for both.
    m_pRectangle->m_iPivot = m_pRectangle->m_iAnchor = 4;
    m_pRectangle->m_oPicture.m_iColour = 0;
    m_pRectangle->SetEnabled(TFALSE);
    m_pRectangle->m_uiFlags &= ~1;
    AGUISystemView::ms_pSingleton->GetRootElement()->AddChildTail(m_pRectangle);

    if (AHudElementManager::IsSingletonCreated()) {
        m_pMessageBox = new AMessageBoxHudElement();
        AHudElementManager::ms_pSingleton->AddMessageBox((AHudElement *)m_pMessageBox);
        // An empty 16-bit string, written as in TS16_LITERAL
        // (include/toshi/TPString16.h).
        m_pMessageBox->Create((const TWCHAR *)"\0", (const TWCHAR *)"\0", 5);
    }
}

void AGameState::OnRemoval()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnRemoval();

    m_ChildStates.DeleteAll();
    m_HUDParams.Remove();

    AGUIPicture *pRectangle = m_pRectangle;

    if (pRectangle) {
        pRectangle->RemoveFromParent();
        delete m_pRectangle;
        m_pRectangle = TNULL;
    }
}

void AGameState::OnResume(AGameState *a_pPreviousState)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnResume(a_pPreviousState);

    m_HUDParams.Apply();
}

void AGameState::OnSuspend()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnDeactivate();

    m_HUDParams.Remove();
}

void AGameState::AddChildState(AGameState *a_pChildState)
{
    m_ChildStates.PushBack(a_pChildState);
    a_pChildState->m_pOwnerState = this;
    a_pChildState->OnInsertion();
}

void AGameState::RemoveChildState(AGameState *a_pChildState)
{
    a_pChildState->Remove();
    a_pChildState->OnRemoval();
    delete a_pChildState;
}

void AGameState::SetColourIndex(TINT a_iIndex)
{
    m_iColourIndex = a_iIndex;
    TBOOL bVisible = a_iIndex == 1;
    m_pRectangle->SetEnabled(bVisible);
    m_pRectangle->SetFlag(1, bVisible);
}

void AGameState::SetColour(TINT a_iIndex, TUINT32 a_uiColour)
{
    s_aColours[a_iIndex].m_uiValue = a_uiColour;
}

void AGameState::RemoveSelf()
{
    AGameStateController::ms_pSingleton->PopCurrentState();
}

void AGameState::OnActivate()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnActivate();
}

void AGameState::OnDeactivate()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); ++it)
        it->OnDeactivate();
}

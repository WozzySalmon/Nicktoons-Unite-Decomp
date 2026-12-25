// Unit 0x7F0115C4-0x7F0123BC: the game state controller (AGameStateController,
// OpenBarnyard's AGameStateController) and its global event
// (include/game/AGameStateController.h).
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AGameStateController.h"
#include "toshi/TMath.h"
#include "toshi/TApplication.h"

// The out-of-line instance lives in src/toshi/TGlobalEmitter.cpp.
extern template void TGlobalEmitter<TGenericGlobalEvent>::Throw(const TGenericGlobalEvent &);

template <> AGameStateController *TSingleton<AGameStateController>::ms_pSingleton = TNULL;

extern TApplication g_oTheApp;

// TSingleton<AInputMapManager>::ms_pSingleton (defined in game/AInputMapManager.cpp).
extern AInputMapManager *g_pInputMapManager __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");

// Sends EVENT to the listeners of the controller's events: the loop of
// TGlobalEmitter<T>::Throw, written out where an event is thrown (as an
// inline function, its iterator would be reached through a register).
#define THROW_EVENT(EVENT)                                                                       \
    {                                                                                            \
        const AGameStateControllerEvent &rEvent = EVENT;                                                 \
        struct {                                                                                 \
            TGenericGlobalListener<AGameStateControllerEvent> *m_pCur;                                  \
            TGenericGlobalListener<AGameStateControllerEvent> *m_pNext;                                 \
            TQList<TGenericGlobalListener<AGameStateControllerEvent> >::TNode *m_pEnd;                  \
        } it;                                                                                    \
        it.m_pCur = TGlobalEmitter<AGameStateControllerEvent>::sm_oListeners.m_oRoot.Next();            \
        it.m_pNext = TNULL;                                                                      \
        it.m_pEnd = &TGlobalEmitter<AGameStateControllerEvent>::sm_oListeners.m_oRoot;                  \
        while (it.m_pCur != it.m_pEnd) {                                                         \
            it.m_pNext = it.m_pCur->Next();                                                      \
            it.m_pCur->Execute(rEvent);                                                          \
            it.m_pCur = it.m_pNext;                                                              \
        }                                                                                        \
    }

inline void AGameStateControllerEvent::ThrowGlobal() const
{
    THROW_EVENT(*this);
    TGlobalEmitter<TGenericGlobalEvent>::Throw(*(const TGenericGlobalEvent *)this);
}

// Declared in game/AInputMapManager.h.
inline AInputCommandArray::AInputCommandArray(TINT *a_pBuffer, TINT a_iSize) : m_oCommands(a_pBuffer, a_iSize, 0)
{
}

AGameStateController::AGameStateController() : m_oCommands(m_aCommandBuffer, 5)
{
    m_pPushedState = TNULL;
}

AGameStateController::~AGameStateController()
{
}

TBOOL AGameStateController::Init()
{
    PushState(new AGameState);
    return TTRUE;
}

void AGameStateController::Update(TFLOAT a_fDeltaTime)
{
    a_fDeltaTime = TMath::Min(a_fDeltaTime, 0.1f);
    GetCurrentState()->OnUpdate(a_fDeltaTime);
}

void AGameStateController::Unk21()
{
    GetCurrentState()->Unk21();
}

void AGameStateController::Unk22()
{
    GetCurrentState()->Unk22();
}

void AGameStateController::DestroyCurrentState()
{
    AGameState *pState = m_oStates.Back();
    m_oStates.PopBack();

    if (pState->m_bStateFlags & 1) {
        pState->OnDeactivate();
        pState->m_bStateFlags &= ~1;
        THROW_EVENT(AGameStateControllerEvent(pState, AGameStateControllerEvent::TYPE_DEACTIVATED));
    }

    if (pState->m_bStateFlags & 2) {
        pState->OnRemoval();
        pState->m_bStateFlags &= ~2;
    }

    delete pState;
}

void AGameStateController::PushState(AGameState *a_pState)
{
    m_pPushedState = a_pState;

    if (!m_oStates.IsEmpty()) {
        if (!(m_oStates.Back()->m_bStateFlags & 4)) {
            m_oStates.Back()->OnSuspend();
            m_oStates.Back()->m_bStateFlags |= 4;
        }
        if (m_oStates.Back()->m_bStateFlags & 1) {
            m_oStates.Back()->OnDeactivate();
            m_oStates.Back()->m_bStateFlags &= ~1;
            THROW_EVENT(AGameStateControllerEvent(m_oStates.Back(), AGameStateControllerEvent::TYPE_DEACTIVATED));
        }
    }

    m_oStates.PushBack(a_pState);
    m_pPushedState = TNULL;

    if (!(a_pState->m_bStateFlags & 2)) {
        a_pState->OnInsertion();
        a_pState->m_bStateFlags |= 2;
    }

    if ((a_pState->m_bStateFlags & 1) == 0) {
        a_pState->OnActivate();
        a_pState->m_bStateFlags |= 1;
        THROW_EVENT(AGameStateControllerEvent(a_pState, AGameStateControllerEvent::TYPE_ACTIVATED));
    }
}

void AGameStateController::PopCurrentState()
{
    AGameState *pState = GetCurrentState();
    if (m_oStates.Size() > 1)
        PopState(pState);
}

void AGameStateController::PopState(AGameState *a_pState)
{
    AGameState *pState = m_oStates.Back();
    m_oStates.PopBack();

    if (pState->m_bStateFlags & 1) {
        pState->OnDeactivate();
        pState->m_bStateFlags &= ~1;
        THROW_EVENT(AGameStateControllerEvent(pState, AGameStateControllerEvent::TYPE_DEACTIVATED));
    }

    if (pState->m_bStateFlags & 2) {
        pState->OnRemoval();
        pState->m_bStateFlags &= ~2;
    }

    if (m_oStates.Size() == 1) {
        g_oTheApp.Destroy();
    } else {
        if (m_oStates.Back()->m_bStateFlags & 4) {
            m_oStates.Back()->OnResume(pState);
            m_oStates.Back()->m_bStateFlags &= ~4;
        }
        if ((m_oStates.Back()->m_bStateFlags & 1) == 0) {
            TINT eType = AGameStateControllerEvent::TYPE_ACTIVATED;
            m_oStates.Back()->OnActivate();
            m_oStates.Back()->m_bStateFlags |= 1;
            THROW_EVENT(AGameStateControllerEvent(m_oStates.Back(), eType));
        }
    }

    delete pState;
}

AGameState *AGameStateController::GetCurrentState()
{
    return m_oStates.Back();
}

TBOOL AGameStateController::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    AGameState *pState = GetCurrentState();
    pState->OnInputEvent(a_pEvent);

    g_pInputMapManager->PushInputMap((AInputMap *)pState->m_pInputMap);
    g_pInputMapManager->GetEventCommands(a_pEvent, m_oCommands);

    for (TINT i = 0; i < m_oCommands.m_oCommands.Size(); i++) {
        if (pState->ProcessCommand(m_oCommands.m_oCommands.At(i), a_pEvent) == TTRUE) {
            g_pInputMapManager->PopInputMap();
            return TTRUE;
        }
    }

    g_pInputMapManager->PopInputMap();
    return pState->ProcessInput(a_pEvent) == TTRUE;
}

TBOOL AGameStateController::ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pEvent)
{
    return GetCurrentState()->ProcessInactiveDeviceInput(a_pEvent) == TTRUE;
}

void AGameStateController::Shutdown()
{
    TBOOL bCurrent = TTRUE;

    while (m_oStates.Size() > 1) {
        AGameState *pState = m_oStates.Back();
        m_oStates.PopBack();

        if (bCurrent) {
            bCurrent = TFALSE;
            if (pState->m_bStateFlags & 1) {
                pState->OnDeactivate();
                pState->m_bStateFlags &= ~1;
                THROW_EVENT(AGameStateControllerEvent(pState, AGameStateControllerEvent::TYPE_DEACTIVATED));
            }
        }

        if (pState->m_bStateFlags & 2) {
            pState->OnRemoval();
            pState->m_bStateFlags &= ~2;
        }

        delete pState;
    }
}

void AGameStateController::Unk7F012120()
{
}

// AInputMapManager.cpp calls these two. Without the template repository
// (configure.py's cflags_game_norepo) an implicit instance is local to the
// unit; an explicit one is global.
template void T2DynamicVector<TINT>::Clear();
template TINT T2DynamicVector<TINT>::Size() const;

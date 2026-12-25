// Unit 0x7F1C7980-0x7F1C7E78: AFadeTransitionState, the game state that
// fades the screen between two states. Its .rodata starts with the
// "bad_alloc" at 0x800985C0.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/AFadeTransitionState.h"
#include "game/ALevelWorldView.h"
#include "game/ACameraController.h"
#include "game/AApplication.h"

TDEFINE_CLASS_NORUNTIME(AFadeTransitionState, ANTGameState, 0x10000, 1);

AFadeTransitionState::AFadeTransitionState()
{
    m_iStep = 0;
    m_fStepTime = 0.0f;
}

AFadeTransitionState::~AFadeTransitionState() {}

// The world in g_pLevelWorld (ALevelWorld): its vptr is at 0x560.
class ALevelWorldDeleteView {
public:
    virtual ~ALevelWorldDeleteView();
    virtual void Unk2(TFLOAT a_fDeltaTime);

    TUINT8 m_aUnk00[0x560];
};

TBOOL AFadeTransitionState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TBOOL bDone = TFALSE;
    m_fStepTime = m_fStepTime + a_fDeltaTime;
    switch (m_iStep) {
    case 0:
        m_iUnk60 = 0;
        break;
    case 1:
        m_iUnk60 = 0;
        SetFadeAlpha(m_fStepTime * 1.4285715f);
        if (m_fStepTime >= 0.7f) {
            OnFadeOutDone();
            m_iStep = 2;
            m_fStepTime = 0.0f;
            g_oTheApp.SetUnk78(0);
        }
        break;
    case 2:
        m_iUnk60 = 0;
        m_fStepTime = 0.0f;
        g_oTheApp.SetUnk78(1);
        ((ALevelWorldDeleteView *)ALevelWorldView::ms_pSingleton)->Unk2(a_fDeltaTime);
        ACameraController::ms_pSingleton->Tick(a_fDeltaTime);
        m_iStep = 3;
        break;
    case 3:
        if (m_iUnk60 == 0) {
            OnFadeInStart();
            m_iUnk60 = 1;
        }
        SetFadeAlpha(1.0f - m_fStepTime * 1.4285715f);
        if (m_fStepTime >= 0.7f) {
            m_iStep = 0;
            m_fStepTime = 0.0f;
            bDone = TTRUE;
        }
        break;
    }
    if (bDone) {
        RemoveSelf();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AFadeTransitionState::OnInsertion()
{
    m_iStep = 1;
    m_fStepTime = 0.0f;
    g_oTheApp.SetUnk78(1);
    AGameState::OnInsertion();
    AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
}

void AFadeTransitionState::OnRemoval()
{
    AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
    g_oTheApp.SetUnk78(0);
    AGameState::OnRemoval();
}

void AFadeTransitionState::OnActivate()
{
    AGameState::OnActivate();
}

void AFadeTransitionState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

TBOOL AFadeTransitionState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    return TFALSE;
}

void AFadeTransitionState::SetFadeAlpha(TFLOAT a_fAlpha)
{
    if (a_fAlpha < 0.0f)
        a_fAlpha = 0.0f;
    if (a_fAlpha >= 1.0f)
        a_fAlpha = 1.0f;
    AGameState::SetColour(1, (TINT)(a_fAlpha * 255.0f));
}

// Emitted after the static initialiser with the inline virtuals.
inline void AFadeTransitionState::OnFadeOutDone()
{
}
inline void AFadeTransitionState::OnFadeInStart()
{
}
inline TBOOL AFadeTransitionState::UpdatesWhilePaused()
{
    return TTRUE;
}

// Unit 0x7F201FD8-0x7F202744: ASBL1SandyEscortState
// (include/game/ASBL1SandyEscortState.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AGameLoader.h"
#include "game/ALocaleString.h"
inline void ASBL1SandyEscortState::UnkStripped() { UnkPrint("Sandy"); }
inline void ASBL1SandyEscortState::UnkPrint(const TCHAR *) {}
#include "game/ACameraController.h"
#include "toshi/TMath.h"
#include "game/ACamera.h"
#include "game/ALevelWorld.h"

TDEFINE_CLASS(ASBL1SandyEscortState, AMiniGameState, 0, 16);

// Declared after the class's TClass so the string is constructed second.
static TPString8Static s_strSandy = "sandy";

ASBL1SandyEscortState::ASBL1SandyEscortState()
    : m_pSandy(TNULL)
{
    m_iState = 3;
    m_fFade = 0.0f;
    m_fElapsedTime = 0.0f;
    m_vCameraPosition = TVector4::VEC_ZERO;
    m_vCameraDirection = TVector4::VEC_ZERO;

    m_pSandy = ANTWorldEntity::FindEntity(s_strSandy.m_oString);
    if (m_pSandy)
        m_iState = 0;
}

ASBL1SandyEscortState::~ASBL1SandyEscortState() {}

// The fade's alpha, 0 to 1, as SetColour's 0-255 value (the name is
// unknown). Converted inside an inline, the float is multiplied after the
// index argument is set, as in the original.
static inline void SetFadeAlpha(TFLOAT a_fAlpha)
{
    AGameState::SetColour(1, (TUINT32)(TINT)(a_fAlpha * 255.0f));
}

TBOOL ASBL1SandyEscortState::UpdateGame(TFLOAT a_fDeltaTime)
{
    ACameraController *pController = ACameraController::ms_pSingleton;

    switch (m_iState) {
    case 0: {
        if (m_pSandy->IsDead() != 0) {
            m_iState = 1;
            pController->SetMode(5);
            SetColourIndex(1);
            m_fFade = 0.0f;
            SetFadeAlpha(m_fFade);

            // Every other mini-game state of the owner stops.
            T2DList<AGameState> &rStates = m_pOwnerState->m_ChildStates;
            T2DList<AGameState>::Iterator it, itEnd;
            for (it = rStates.Begin(), itEnd = rStates.End(); it != itEnd; ++it) {
                if (it->GetClass()->IsA(&AMiniGameState::ms_oClass)) {
                    AGameState *pState = it;
                    if (pState != this)
                        ((AMiniGameState *)pState)->m_bRunning = TFALSE;
                }
            }
        }
        return TTRUE;
    }

    case 1: {
        m_fFade += a_fDeltaTime * 0.5f;
        m_fFade = TMath::Min(1.0f, m_fFade);
        SetFadeAlpha(m_fFade);

        if (m_fFade < 1.0f)
            return TTRUE;

        m_iState = 2;
        m_vCameraPosition = m_pSandy->m_vTranslation;

        m_vCameraPosition.Add(TVector4::VEC_NEGY * 2.0f);
        m_vCameraPosition.x += 1.0f;
        m_vCameraPosition.z += 1.0f;

        pController->m_pCamera->LookAtPoint(m_vCameraPosition, m_pSandy->m_vTranslation);

        m_vCameraDirection = m_pSandy->m_vTranslation - m_vCameraPosition;
        m_vCameraDirection.Normalise();
        return TTRUE;
    }

    case 2: {
        if (m_fFade > 0.0f) {
            m_fFade -= a_fDeltaTime * 0.5f;
            m_fFade = TMath::Max(0.0f, m_fFade);
            SetFadeAlpha(m_fFade);
        } else {
            SetColourIndex(0);
        }

        m_fElapsedTime += a_fDeltaTime;

        if (TVector4::Distance(m_vCameraPosition, m_pSandy->m_vTranslation) < 10.0f) {
            m_vCameraPosition -= m_vCameraDirection * a_fDeltaTime;
            pController->m_pCamera->LookAtPoint(m_vCameraPosition, m_pSandy->m_vTranslation);
        }

        ShowMessage(T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_SANDYESCORT_FAILED), 15.0f, 400);

        if (m_fElapsedTime > 10.0f) {
            AGameLoader::EndLevel(ANickToonsWorldState::ms_pSingleton->m_pLevelWorld->m_oParams.m_iLevel, 0);
            return TFALSE;
        }
        return TTRUE;
    }
    }

    return TTRUE;
}

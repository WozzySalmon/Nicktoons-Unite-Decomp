// Unit 0x7F201FD8-0x7F202744: ASBL1SandyEscortState
// (include/game/ASBL1SandyEscortState.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AGameLoader.h"
inline void ASBL1SandyEscortState::UnkStripped() { UnkPrint("Sandy"); }
inline void ASBL1SandyEscortState::UnkPrint(const TCHAR *) {}
#include "game/ACameraController.h"
#include "toshi/TMath.h"

// Unknown functions keep their addresses as names.

TDEFINE_CLASS(ASBL1SandyEscortState, AMiniGameState, 0, 16);

// Declared after the class's TClass so the string is constructed second.
static TPString8Static s_strSandy __asm__("lbl_8012D568") = "sandy";

ASBL1SandyEscortState::ASBL1SandyEscortState()
    : m_pUnk5C(TNULL)
{
    m_iState60 = 3;
    m_fUnk64 = 0.0f;
    m_fElapsedTime = 0.0f;
    m_vecUnk70 = TVector4::VEC_ZERO;
    m_vecUnk80 = TVector4::VEC_ZERO;

    m_pUnk5C = ANTWorldEntity::FindEntity(s_strSandy.m_oString);
    if (m_pUnk5C)
        m_iState60 = 0;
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

    switch (m_iState60) {
    case 0: {
        if (m_pUnk5C->IsDead() != 0) {
            m_iState60 = 1;
            pController->SetMode(5);
            SetColourIndex(1);
            m_fUnk64 = 0.0f;
            SetFadeAlpha(m_fUnk64);

            // Every other mini-game state of the owner stops.
            T2DList<AGameState> &rStates = m_pOwnerState->m_ChildStates;
            T2DList<AGameState>::Iterator it, itEnd;
            for (it = rStates.Begin(), itEnd = rStates.End(); it != itEnd; ++it) {
                if (((AGameState *)it)->GetClass()->IsA(&AMiniGameState::ms_oClass)) {
                    AGameState *pState = it;
                    if (pState != this)
                        ((AMiniGameState *)pState)->m_bUnk58 = TFALSE;
                }
            }
        }
        return TTRUE;
    }

    case 1: {
        m_fUnk64 += a_fDeltaTime * 0.5f;
        m_fUnk64 = TMath::Min(1.0f, m_fUnk64);
        SetFadeAlpha(m_fUnk64);

        if (m_fUnk64 < 1.0f)
            return TTRUE;

        m_iState60 = 2;
        m_vecUnk70 = m_pUnk5C->m_vTranslation;

        m_vecUnk70.Add(TVector4::VEC_NEGY * 2.0f);
        m_vecUnk70.x += 1.0f;
        m_vecUnk70.z += 1.0f;

        ((ACameraView *)pController->m_pCamera)->Unk7F01F518(m_vecUnk70, m_pUnk5C->m_vTranslation);

        m_vecUnk80 = m_pUnk5C->m_vTranslation - m_vecUnk70;
        m_vecUnk80.Normalise();
        return TTRUE;
    }

    case 2: {
        if (m_fUnk64 > 0.0f) {
            m_fUnk64 -= a_fDeltaTime * 0.5f;
            m_fUnk64 = TMath::Max(0.0f, m_fUnk64);
            SetFadeAlpha(m_fUnk64);
        } else {
            SetColourIndex(0);
        }

        m_fElapsedTime += a_fDeltaTime;

        if (TVector4::Distance(m_vecUnk70, m_pUnk5C->m_vTranslation) < 10.0f) {
            m_vecUnk70 -= m_vecUnk80 * a_fDeltaTime;
            ((ACameraView *)pController->m_pCamera)->Unk7F01F518(m_vecUnk70, m_pUnk5C->m_vTranslation);
        }

        ShowMessage(T2Locale::ms_pSingleton->GetString(0xBD), 15.0f, 400);

        if (m_fElapsedTime > 10.0f) {
            AGameLoader::EndLevel(AWorldStateView::ms_pSingleton->m_pUnk58->m_uiUnk08, 0);
            return TFALSE;
        }
        return TTRUE;
    }
    }

    return TTRUE;
}

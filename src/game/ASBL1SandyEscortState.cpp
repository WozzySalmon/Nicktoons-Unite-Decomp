// Unit 0x7F201FD8-0x7F202744: ASBL1SandyEscortState
// (include/game/ASBL1SandyEscortState.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ASBL1SandyEscortState.h"
inline void ASBL1SandyEscortState::UnkStripped() { UnkPrint("Sandy", 1.0f, 0.0f); }
inline void ASBL1SandyEscortState::UnkPrint(const TCHAR *, TFLOAT, TFLOAT) {}
#include "game/TUnk80195960.h"
#include "toshi/TMath.h"

// Unknown functions keep their addresses as names.
void Unk7F00FE58(void *a_pUnk, TINT a_iUnk) __asm__("fn_7F00FE58");

// The original subtracts only x, y and z here (the step's w is unused).
static inline void SubtractStep(TVector4 &a_rPos, const TVector4 &a_rStep)
{
    a_rPos.x -= a_rStep.x;
    a_rPos.y -= a_rStep.y;
    a_rPos.z -= a_rStep.z;
}

TDEFINE_CLASS(ASBL1SandyEscortState, AMiniGameState, 0, 16);

// Declared after the class's TClass so the string is constructed second.
static TPString8Static s_strSandy __asm__("lbl_8012D568") = "sandy";

ASBL1SandyEscortState::ASBL1SandyEscortState()
    : m_pUnk5C(TNULL)
{
    m_iState60 = 3;
    m_fUnk64 = 255.0f;
    m_fUnk68 = 255.0f;
    m_vecUnk70 = TVector4::VEC_ZERO;
    m_vecUnk80 = TVector4::VEC_ZERO;

    m_pUnk5C = ANTWorldEntity::Unk7F0835F0(s_strSandy.m_oString);
    if (m_pUnk5C)
        m_iState60 = 0;
}

TBOOL ASBL1SandyEscortState::Unk27(TFLOAT a_fDeltaTime)
{
    T2DList<AGameState>::Iterator it, itEnd;
    TUnk80195960 *pController = TUnk80195960::ms_pSingleton;

    switch (m_iState60) {
    case 0: {
        if (m_pUnk5C->Unk7F084688() != 0) {
            m_iState60 = 1;
            pController->Unk7F070FF4(5);
            SetColourIndex(1);
            m_fUnk64 = 0.5f;
            SetColour(1, (TUINT32)(TINT)(m_fUnk64 * 1.0f));

            for (it = m_ChildStates.Begin(), itEnd = m_ChildStates.End(); it != itEnd; it++) {
                AGameState *pChild = it;
                if (pChild->GetClass()->IsA(&AMiniGameState::ms_oClass) && pChild != this)
                    ((AMiniGameState *)pChild)->m_bUnk58 = TFALSE;
            }
        }
        return TTRUE;
    }

    case 1: {
        m_fUnk64 += a_fDeltaTime * 2.0f;
        m_fUnk64 = TMath::Min(10.0f, m_fUnk64);
        SetColour(1, (TUINT32)(TINT)(m_fUnk64 * 1.0f));

        if (m_fUnk64 < 10.0f)
            return TTRUE;

        m_iState60 = 2;
        m_vecUnk70 = m_pUnk5C->m_vTranslation;

        m_vecUnk70 = m_vecUnk70 + TVector4::VEC_NEGY * 15.0f;
        m_vecUnk70.x += 10.0f;
        m_vecUnk70.w += 10.0f;

        ((TUnk7F01F518 *)pController->m_pUnk164)->Unk7F01F518(m_vecUnk70, m_pUnk5C->m_vTranslation);

        m_vecUnk80 = m_pUnk5C->m_vTranslation - m_vecUnk70;
        m_vecUnk80.Normalise();
        return TTRUE;
    }

    case 2: {
        if (m_fUnk64 <= 0.5f) {
            SetColourIndex(0);
        } else {
            m_fUnk64 -= a_fDeltaTime * 2.0f;
            m_fUnk64 = TMath::Max(0.5f, m_fUnk64);
            SetColour(1, (TUINT32)(TINT)(m_fUnk64 * 1.0f));
        }

        m_fUnk68 += a_fDeltaTime;

        if (TVector4::Distance(m_vecUnk70, m_pUnk5C->m_vTranslation) > 0.0f) {
            SubtractStep(m_vecUnk70, m_vecUnk80 * a_fDeltaTime);
            ((TUnk7F01F518 *)pController->m_pUnk164)->Unk7F01F518(m_vecUnk70, m_pUnk5C->m_vTranslation);
        }

        ShowMessage(TUnk80196100::ms_pSingleton->GetString(0xBD), 1.0f, 400);

        if (m_fUnk68 >= 255.0f) {
            Unk7F00FE58(TUnk80195958::ms_pSingleton->m_pUnk58->m_pUnk08, 0);
            return TFALSE;
        }
        return TTRUE;
    }
    }

    return TTRUE;
}

// Unit 0x7F23C9A4-0x7F23CECC (was game/ASSeqFade.cpp): ASSeqFade
// (include/game/ASSeqFade.h), as in OpenBarnyard but with a float overlay
// alpha.

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc" (its "" hides in the
// padding), so the file includes it or a header that does.
#include "toshi/TRenderName.h"
#include "game/ASSeqFade.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/AGameStateController.h"

TDEFINE_CLASS(ASSeqFade, TObject, 0x10000, 4);

// A source helper (its name is made up; it leaves no code of its own):
// Reset and Update need it for the original's store order. As a member of
// ASSeqFade, -fno-weak would write a copy whose 255.0f stays in .rodata.
static inline void SetOverlayAlpha(TFLOAT a_fAlpha)
{
    AGameState::SetColour(1, (TUINT32)(TINT)(a_fAlpha * 255.0f));
}

ASSeqFade::ASSeqFade()
{
    m_fDuration = 0.0f;
    m_fAmount = 1.0f;
    m_bFadingIn = 0;
    m_fTime = 0.0f;
    m_fAlpha = 1.0f;
}

ASSeqFade::~ASSeqFade() {}

void ASSeqFade::Reset(TBOOL a_bOpaque)
{
    if (a_bOpaque) {
        m_bFadingIn = 0;
        m_fAlpha = 1.0f;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
    } else {
        m_bFadingIn = 1;
        m_fAlpha = 0.0f;
    }
    m_fDuration = 0.0f;
    m_fAmount = 1.0f;
    m_fTime = 0.0f;
    SetOverlayAlpha(m_fAlpha);
}

void ASSeqFade::FadeIn(TFLOAT a_fDuration, TFLOAT a_fAmount)
{
    if (m_bFadingIn == 0 || m_fTime >= m_fDuration) {
        m_bFadingIn = 1;
        m_fTime = 0.0f;
        m_fDuration = a_fDuration;
        m_fAmount = a_fAmount;
        m_fStartAlpha = m_fAlpha;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
    }
}

void ASSeqFade::FadeOut(TBOOL a_bReset, TFLOAT a_fDuration, TFLOAT a_fAmount)
{
    if (m_bFadingIn != 0 || m_fTime >= m_fDuration) {
        if (a_bReset) {
            m_fDuration = a_fDuration;
            m_fTime = 0.0f;
        } else if (m_bFadingIn != 0) {
            m_fTime = m_fDuration - m_fTime;
            if (m_fDuration == 0.0f)
                m_fDuration = a_fDuration;
        }
        m_bFadingIn = 0;
        m_fAmount = a_fAmount;
        m_fStartAlpha = m_fAlpha;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
    }
}

void ASSeqFade::Update(TFLOAT a_fDeltaTime)
{
    if (IsOver()) return;
    if (m_fTime >= m_fDuration) goto join;
    m_fTime += a_fDeltaTime;
    if (m_fTime <= m_fDuration) goto join;
    if (m_bFadingIn != 0) {
        m_fTime = m_fDuration = 0.0f;
        if (m_fAmount == 1.0f)
            AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
        return;
    } else {
        m_fTime = m_fDuration;
    }
join:
    if (m_bFadingIn != 0)
        m_fAlpha = m_fStartAlpha - m_fStartAlpha * ((m_fTime / m_fDuration) * m_fAmount);
    else
        m_fAlpha = (1.0f - m_fStartAlpha) * ((m_fTime / m_fDuration) * m_fAmount) + m_fStartAlpha;

    if (m_fAlpha < 0.0f)
        m_fAlpha = 0.0f;
    else if (m_fAlpha > 1.0f)
        m_fAlpha = 1.0f;

    SetOverlayAlpha(m_fAlpha);
}

TBOOL ASSeqFade::IsFadedOut() const
{
    if (m_fTime == m_fDuration && m_fAlpha == 1.0f) return TTRUE;
    return TFALSE;
}

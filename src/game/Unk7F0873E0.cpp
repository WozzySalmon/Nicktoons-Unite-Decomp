// Unit 0x7F0873E0-0x7F087768: a helper that plays a sound at an entity's
// position from time to time (include/game/ACharacterVoice.h).

#include <new>
#include "game/ACharacterVoice.h"
#include "game/ANTWorldEntity.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/ASSeqController.h"
#include "game/ASSeqState.h"
#include "game/AApplication.h"
#include "game/AVoiceData.h"
#include "toshi/TMemory.h"

// The original's .rodata has a 0.0f before the constants of the constructor
// and no code that reads it: a function the linker removed.
TFLOAT Unk7F0873E0Stripped() TSTRIPPED;
TFLOAT Unk7F0873E0Stripped() { return 0.0f; }

ACharacterVoice::ACharacterVoice(ANTCharEntity *a_pEntity)
{
    m_pUnk00 = a_pEntity;
    m_iUnk04 = -1;
    m_iUnk08 = -1;
    m_fUnk0C = 0.0f;
    m_iUnk10 = 5;
    m_fUnk14 = 10.0f;
    m_fUnk18 = 20.0f;
}

ACharacterVoice::~ACharacterVoice() {}

void ACharacterVoice::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk04 != -1) {
        if (m_fUnk0C > 0.0f)
            m_fUnk0C = m_fUnk0C - a_fDeltaTime;
        else
            OnTimer();
    }
}

void ACharacterVoice::SayMaybe(TINT a_iUnk, TINT a_iRange)
{
    if (a_iUnk != -1) {
        if (ARandom::ms_pSingleton->m_oRandom.GetInt(a_iRange) == 0)
            Say(a_iUnk);
    }
}

void ACharacterVoice::Say(TINT a_iUnk)
{
    ASoundManager *pSound = ASoundManager::ms_pSingleton;
    if (pSound->IsCueActive(m_iUnk08) == 0) {
        if (!AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&ASSeqState::ms_oClass)) {
            m_iUnk08 = pSound->PlayCue3D(a_iUnk, ((ANTWorldEntity *)m_pUnk00)->m_vTranslation.AsVector3(), -1.0f);
            pSound->SetCueCallback(m_iUnk08, 1, SoundEndedCallback, this);
        }
    }
}

void ACharacterVoice::OnTimer()
{
    if (ShouldSay() == 1)
        Say(m_iUnk04);
    m_fUnk0C = GetNextDelay();
}

TBOOL ACharacterVoice::ShouldSay()
{
    if (ASSeqController::IsSingletonCreated() == 1 && ASSeqController::ms_pSingleton->IsPlaying() == 1)
        return 0;
    return ARandom::ms_pSingleton->m_oRandom.GetInt(AVoiceData::ms_pSingleton->m_pUnk4->m_iUnk00) == 0;
}

TFLOAT ACharacterVoice::GetNextDelay()
{
    return ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(m_fUnk14, m_fUnk18);
}

void ACharacterVoice::SoundEndedCallback(void *, TINT a_iUnk, void *a_pData)
{
    ACharacterVoice *pThis = (ACharacterVoice *)a_pData;
    if (pThis->m_iUnk08 == a_iUnk) {
        if (pThis != TNULL)
            pThis->m_iUnk08 = -1;
    }
}

void ACharacterVoice::SetIdleSound(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_iUnk10 = a_iUnk;
    m_fUnk14 = a_fUnk1;
    m_fUnk18 = a_fUnk2;
}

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
#include "game/AGameStateController.h"
#include "game/ANTCharEntity.h"

// The original's .rodata has a 0.0f before the constants of the constructor
// and no code that reads it: a function the linker removed.
TFLOAT ACharacterVoice_Stripped() TSTRIPPED;
TFLOAT ACharacterVoice_Stripped() { return 0.0f; }

ACharacterVoice::ACharacterVoice(ANTCharEntity *a_pEntity)
{
    m_pOwner = a_pEntity;
    m_iIdleCue = -1;
    m_iPlayingCue = -1;
    m_fNextDelay = 0.0f;
    m_iIdleChance = 5;
    m_fMinIdleDelay = 10.0f;
    m_fMaxIdleDelay = 20.0f;
}

ACharacterVoice::~ACharacterVoice() {}

void ACharacterVoice::Update(TFLOAT a_fDeltaTime)
{
    if (m_iIdleCue != -1) {
        if (m_fNextDelay > 0.0f)
            m_fNextDelay = m_fNextDelay - a_fDeltaTime;
        else
            OnTimer();
    }
}

void ACharacterVoice::SayMaybe(TINT a_iCue, TINT a_iRange)
{
    if (a_iCue != -1) {
        if (ARandom::ms_pSingleton->m_oRandom.GetInt(a_iRange) == 0)
            Say(a_iCue);
    }
}

void ACharacterVoice::Say(TINT a_iUnk)
{
    ASoundManager *pSound = ASoundManager::ms_pSingleton;
    if (pSound->IsCueActive(m_iPlayingCue) == 0) {
        if (!AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&ASSeqState::ms_oClass)) {
            m_iPlayingCue = pSound->PlayCue3D(a_iUnk, m_pOwner->m_vTranslation.AsVector3(), -1.0f);
            pSound->SetCueCallback(m_iPlayingCue, 1, SoundEndedCallback, this);
        }
    }
}

void ACharacterVoice::OnTimer()
{
    if (ShouldSay() == 1)
        Say(m_iIdleCue);
    m_fNextDelay = GetNextDelay();
}

TBOOL ACharacterVoice::ShouldSay()
{
    if (ASSeqController::IsSingletonCreated() == 1 && ASSeqController::ms_pSingleton->IsPlaying() == 1)
        return 0;
    return ARandom::ms_pSingleton->m_oRandom.GetInt(AVoiceData::ms_pSingleton->m_pPatrick->m_iIdleChance) == 0;
}

TFLOAT ACharacterVoice::GetNextDelay()
{
    return ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(m_fMinIdleDelay, m_fMaxIdleDelay);
}

void ACharacterVoice::SoundEndedCallback(void *, TINT a_iUnk, void *a_pData)
{
    ACharacterVoice *pThis = (ACharacterVoice *)a_pData;
    if (pThis->m_iPlayingCue == a_iUnk) {
        if (pThis != TNULL)
            pThis->m_iPlayingCue = -1;
    }
}

void ACharacterVoice::SetIdleSound(TINT a_iChance, TFLOAT a_fMinDelay, TFLOAT a_fMaxDelay)
{
    m_iIdleChance = a_iChance;
    m_fMinIdleDelay = a_fMinDelay;
    m_fMaxIdleDelay = a_fMaxDelay;
}

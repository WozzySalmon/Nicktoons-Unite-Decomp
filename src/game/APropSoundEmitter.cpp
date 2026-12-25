// Unit 0x7F1378E4-0x7F137CA0 (was game/APropSoundEmitter.cpp): APropSoundEmitter
// (include/game/APropSoundEmitter.h).

#include <new>
#include "game/APropSoundEmitter.h"
#include "game/ASoundManager.h"
#include "game/AEntityParams.h"

TDEFINE_CLASS(APropSoundEmitter, ANTWorldEntity, 0x10000, 16);

// The original has one float constant here that none of its functions use,
// left behind by an inline member the linker removed (TSTRIPPED). What that
// function was is unknown; this stand-in gives the 0.0f.
TSTRIPPED TFLOAT APropSoundEmitter::UnkStrippedZero() { return 0.0f; }

APropSoundEmitter::APropSoundEmitter()
    : m_fMaxSoundDistance(30.0f)
    , m_fMinSoundDistance(10.0f)
    , m_iSoundEffect(-1)
    , m_iPlaying(0)
    , m_iSound(-1)
    , m_bStartPlaying(TFALSE)
    , m_fSoundVolumeFraction(1.0f)
{
}

APropSoundEmitter::~APropSoundEmitter()
{
}

void APropSoundEmitter::ProcessParams(AEntityParams *a_pProperties)
{
    TINT iSoundEffect;

    ANTWorldEntity::ProcessParams(a_pProperties);
    a_pProperties->GetValue(iSoundEffect, "SoundEffect");
    m_iSoundEffect = iSoundEffect;
    a_pProperties->GetIntAsBool(m_bStartPlaying, "StartPlaying");
    a_pProperties->GetFloat(m_fMinSoundDistance, "MinSoundDistance");
    a_pProperties->GetFloat(m_fMaxSoundDistance, "MaxSoundDistance");
    a_pProperties->GetFloat(m_fSoundVolumeFraction, "SoundVolumeFraction");
}

void APropSoundEmitter::Tick(TFLOAT a_fDeltaTime)
{
    TINT iStartPlaying = m_bStartPlaying;
    TINT iSound;

    if (iStartPlaying == 1) {
        if (m_iPlaying == 0 && m_iSound == -1) {
            TFLOAT fMaxDistanceSq = m_fMaxSoundDistance * m_fMaxSoundDistance;
            iSound = ASoundManager::ms_pSingleton->PlayCue3DEx(m_iSoundEffect, m_vTranslation, 1.0f, 0, 0.0f, fMaxDistanceSq);
            m_iSound = iSound;
            m_iPlaying = iStartPlaying;
        }
    } else if (m_iPlaying == 1) {
        iSound = m_iSound;
        if (iSound != -1) {
            ASoundManager::ms_pSingleton->StopCue(iSound);
            m_iSound = -1;
            m_iPlaying = 0;
        }
    }
    ANTWorldEntity::Tick(a_fDeltaTime);
}

void APropSoundEmitter::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    m_bStartPlaying ^= 1;
}

// A second unused float stood just before the class's vtable in the original.
TSTRIPPED TFLOAT APropSoundEmitter::UnkStrippedOne() { return 1.0f; }

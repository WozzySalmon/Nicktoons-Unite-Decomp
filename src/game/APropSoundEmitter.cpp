// Unit 0x7F1378E4-0x7F137CA0 (was game/Unk7F1378E4.cpp): APropSoundEmitter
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
    , m_iUnkDC(0)
    , m_iUnkE0(-1)
    , m_bStartPlaying(TFALSE)
    , m_fSoundVolumeFraction(1.0f)
{
}

APropSoundEmitter::~APropSoundEmitter()
{
}

void APropSoundEmitter::Unk7F0828CC(AEntityParams *a_pProperties)
{
    TINT iSoundEffect;

    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    a_pProperties->Unk7F069E58(iSoundEffect, "SoundEffect");
    m_iSoundEffect = iSoundEffect;
    a_pProperties->Unk7F069CC4(m_bStartPlaying, "StartPlaying");
    a_pProperties->Unk7F069C10(m_fMinSoundDistance, "MinSoundDistance");
    a_pProperties->Unk7F069C10(m_fMaxSoundDistance, "MaxSoundDistance");
    a_pProperties->Unk7F069C10(m_fSoundVolumeFraction, "SoundVolumeFraction");
}

void APropSoundEmitter::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TINT iStartPlaying = m_bStartPlaying;
    TINT iSound;

    if (iStartPlaying == 1) {
        if (m_iUnkDC == 0 && m_iUnkE0 == -1) {
            TFLOAT fMaxDistanceSq = m_fMaxSoundDistance * m_fMaxSoundDistance;
            iSound = ASoundManager::ms_pSingleton->Unk7F03CEBC(m_iSoundEffect, m_vTranslation, 1.0f, 0, 0.0f, fMaxDistanceSq);
            m_iUnkE0 = iSound;
            m_iUnkDC = iStartPlaying;
        }
    } else if (m_iUnkDC == 1) {
        iSound = m_iUnkE0;
        if (iSound != -1) {
            ASoundManager::ms_pSingleton->Unk7F03D078(iSound);
            m_iUnkE0 = -1;
            m_iUnkDC = 0;
        }
    }
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
}

void APropSoundEmitter::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_bStartPlaying ^= 1;
}

// A second unused float stood just before the class's vtable in the original.
TSTRIPPED TFLOAT APropSoundEmitter::UnkStrippedOne() { return 1.0f; }

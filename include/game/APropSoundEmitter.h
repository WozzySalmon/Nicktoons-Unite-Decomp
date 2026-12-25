#ifndef GAME_APROPSOUNDEMITTER_H
#define GAME_APROPSOUNDEMITTER_H

#include "game/ANTWorldEntity.h"

class AEntityParams;

// A world entity (0xF0 bytes, alignment 16) that plays a positional sound
// when its "StartPlaying" property is set. The property names are the strings
// its slot 34 reads; the two words without a name are addressed by offset.
class APropSoundEmitter : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    APropSoundEmitter();
    virtual ~APropSoundEmitter();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData);

    // Stand-ins for inline members removed by the linker (TSTRIPPED): their
    // float constants stay in the original's .rodata.
    static TFLOAT UnkStrippedZero() TSTRIPPED;
    static TFLOAT UnkStrippedOne() TSTRIPPED;

    TFLOAT m_fMaxSoundDistance;      // 0xD0, "MaxSoundDistance"
    TFLOAT m_fMinSoundDistance;      // 0xD4, "MinSoundDistance"
    TINT m_iSoundEffect;             // 0xD8, "SoundEffect"
    TINT m_iPlaying;                   // 0xDC
    TINT m_iSound;                   // 0xE0
    TBOOL m_bStartPlaying;           // 0xE4, "StartPlaying"
    TFLOAT m_fSoundVolumeFraction;   // 0xE8, "SoundVolumeFraction"
    TUINT8 m_aUnkEC[4];              // 0xEC
};

#endif

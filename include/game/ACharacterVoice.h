#ifndef GAME_ACHARACTERVOICE_H
#define GAME_ACHARACTERVOICE_H

#include "toshi/Defines.h"

class ANTCharEntity;

// The 0x20-byte object allocated by AEnemyBoss (constructor fn_7F0873E0,
// vtable lbl_80055760). Its vtable pointer is at 0x1C, after the data the
// constructor writes, and it has a destructor and a float setter in slots
// 1 and 2. The other two functions are non-virtual. Only calls to them
// are needed here; their code stays in another unit.
class ACharacterVoice {
public:
    ACharacterVoice(ANTCharEntity *a_pEntity);
    virtual ~ACharacterVoice();

    virtual void Update(TFLOAT a_fUnk);

    // The second argument goes to TRandom::GetInt (r5).
    void SayMaybe(TINT a_iUnk, TINT a_iRange);
    void SetIdleSound(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2);

    // Plays sound a_iUnk at the entity's position, unless one of its
    // sounds is still playing (ACharacterVoice::Say).
    void Say(TINT a_iUnk);
    // The timer ran out: maybe play the sound, then pick the next wait
    // (fn_7F0875C8).
    void OnTimer();
    // A random check, false while a sequence runs (fn_7F087614).
    TBOOL ShouldSay();
    // A random wait between m_fMinIdleDelay and m_fMaxIdleDelay (fn_7F087680).
    TFLOAT GetNextDelay();
    // The sound-ended callback (fn_7F087738): forgets the playing sound.
    static void SoundEndedCallback(void *a_pUnk, TINT a_iUnk, void *a_pData);

    ANTCharEntity *m_pOwner; // 0x00: passed to the constructor
    TINT m_iIdleCue;    // 0x04
    TINT m_iPlayingCue;    // 0x08
    TFLOAT m_fNextDelay;  // 0x0C
    TINT m_iIdleChance;    // 0x10
    TFLOAT m_fMinIdleDelay;  // 0x14
    TFLOAT m_fMaxIdleDelay;  // 0x18
};

#endif

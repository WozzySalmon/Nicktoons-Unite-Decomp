#ifndef GAME_AANIMATIONBREAKPOINTSOUND_H
#define GAME_AANIMATIONBREAKPOINTSOUND_H

#include "game/AAnimationBreakpoint.h"
#include "toshi/TPString8.h"

// A breakpoint that plays a sound (0xC bytes). The sound is looked up by
// name ("Sound" in the properties) in the sound manager and stored as an
// ID. Its destructor is inline (the code is after the static initialiser in
// the original unit). The code is in src/game/AAnimationBreakpointSound.cpp.
class AAnimationBreakpointSound : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointSound();

    virtual TBOOL Create(const PProperties *a_pProperties) __asm__("fn_7F026A58");
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) __asm__("fn_7F026C48");

    // Looks the sound up by name; the other sets the ID and the time.
    virtual TBOOL Unk7F026B00(const TPString8 &a_rName) __asm__("fn_7F026B00");
    virtual TBOOL Unk7F026C10(TFLOAT a_fTime, TINT a_iSound) __asm__("fn_7F026C10");

    TINT m_iSoundId; // 0x8

    // Stand-in for the empty string the original's .rodata keeps right
    // after "bad_alloc"; the function that used it was removed by the
    // linker (as AActorGary's UnkStripped).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AAnimationBreakpointSound::UnkStripped() { return ""; }

#endif

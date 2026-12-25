#ifndef GAME_APATRICK_H
#define GAME_APATRICK_H

#include "game/ASandy.h"
#include "game/APlayerBehaviour.h"

// Patrick, one of the player characters (0x320 bytes). Its unit,
// game/APatrick.cpp, registers the class with TClass; the functions and
// members below are the ones its code shows. No Toshi decomp has this class,
// so its own functions are named after their vtable slots or their
// addresses.
class APatrick : public ASandy {
    TDECLARE_CLASS();

public:
    APatrick();

    virtual ~APatrick() {}

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void SayFollowMe(); // slot 149
    virtual TBOOL IsPathOffNetwork(); // slot 150
    virtual void OnIntroOver(); // slot 151
    virtual const TCHAR *GetFaceName(); // slot 152

    // Called by Unk7F0A8DD8: whether the current animation is a fly-through.
    TBOOL IsPlayingFlyThrough();

    // Stand-ins for inline members removed by the original linker: their
    // strings stay in this unit's .rodata in this order.
    const TCHAR *UnkStrippedPatrickFace() TSTRIPPED;
    const TCHAR *UnkStrippedError() TSTRIPPED;

    TFLOAT m_fAnimationTime; // 0x310
    TFLOAT m_fChatterDelay; // 0x314
    TINT m_iIntroLinePending;   // 0x318
    TUINT8 m_aUnk31C[0x4]; // 0x31C..0x31F
};

inline const TCHAR *APatrick::UnkStrippedPatrickFace() { return "PatrickFace"; }
inline const TCHAR *APatrick::UnkStrippedError() { return "[ERROR] %s is to long, needs to be less then %d characters\n"; }


#endif

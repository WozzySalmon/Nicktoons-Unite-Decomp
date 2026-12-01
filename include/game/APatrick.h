#ifndef GAME_APATRICK_H
#define GAME_APATRICK_H

#include "game/ASandy.h"
#include "game/APlayerBehaviour.h"

// Patrick, one of the player characters (0x320 bytes). Its unit,
// game/Unk7F09A928.cpp, registers the class with TClass; the functions and
// members below are the ones its code shows. No Toshi decomp has this class,
// so its own functions are named after their vtable slots or their
// addresses.
class APatrick : public ASandy {
    TDECLARE_CLASS();

public:
    APatrick();

    virtual ~APatrick() {}

    virtual TBOOL Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual void Unk149(); // slot 149
    virtual TBOOL Unk7F0A946C(); // slot 150
    virtual void Unk7F0A9800(); // slot 151
    virtual const TCHAR *Unk7F0A99A4(); // slot 152

    // Called by Unk7F0A8DD8: whether the current animation is a fly-through.
    TBOOL Unk7F09AD78();

    // Stand-ins for inline members removed by the original linker: their
    // strings stay in this unit's .rodata in this order.
    const TCHAR *UnkStrippedEmpty() TSTRIPPED;
    const TCHAR *UnkStrippedSandy() TSTRIPPED;
    const TCHAR *UnkStrippedPatrickFace() TSTRIPPED;
    const TCHAR *UnkStrippedError() TSTRIPPED;
    const TCHAR *UnkStrippedPatrick() TSTRIPPED;

    TFLOAT m_fUnk310; // 0x310
    TFLOAT m_fUnk314; // 0x314
    TINT m_iUnk318;   // 0x318
    TUINT8 m_aUnk31C[0x4]; // 0x31C..0x31F
};

inline const TCHAR *APatrick::UnkStrippedEmpty() { return ""; }
inline const TCHAR *APatrick::UnkStrippedSandy() { return "Sandy"; }
inline const TCHAR *APatrick::UnkStrippedPatrickFace() { return "PatrickFace"; }
inline const TCHAR *APatrick::UnkStrippedError() { return "[ERROR] %s is to long, needs to be less then %d characters\n"; }
inline const TCHAR *APatrick::UnkStrippedPatrick() { return "patrick"; }


#endif

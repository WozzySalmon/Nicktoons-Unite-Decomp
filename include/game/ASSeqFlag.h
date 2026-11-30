#ifndef GAME_ASSEQFLAG_H
#define GAME_ASSEQFLAG_H

#include "toshi/TObject.h"

// A set of flags (bits) for the scripted sequences (0xC bytes), going by
// its name and code. No Toshi decomp has it; the code is in
// src/game/ASSeqFlag.cpp.
class ASSeqFlag : public TObject {
    TDECLARE_CLASS();

public:
    // Used by CreateTObject: sets nothing. Inlined there, but GCC also
    // writes a copy of it (see docs/prodg_notes.md), which the original's
    // linker removed as unused: TSTRIPPED (include/toshi/Defines.h), which
    // only works on a declaration, so it is defined after the class.
    ASSeqFlag() TSTRIPPED;
    ASSeqFlag(TINT a_iNumFlags);
    virtual ~ASSeqFlag();

    // Clears all the flags.
    void Clear() __asm__("fn_7F23D040");
    // Inlined into ASSeq; the copies ProDG writes with -fno-weak are
    // stripped, as in the other headers with inline members.
    void Set(TINT a_iFlag) TSTRIPPED;
    TBOOL IsSet(TINT a_iFlag) const TSTRIPPED;

    TINT m_iNumFlags; // 0x4
    TUINT *m_pFlags;  // 0x8: one bit per flag, 32 to a word
};

inline ASSeqFlag::ASSeqFlag()
{
}

inline void ASSeqFlag::Set(TINT a_iFlag)
{
    TINT iWord = a_iFlag / 32;
    m_pFlags[iWord] |= 1 << (a_iFlag - iWord * 32);
}

inline TBOOL ASSeqFlag::IsSet(TINT a_iFlag) const
{
    TINT iWord = a_iFlag / 32;
    return (m_pFlags[iWord] & (1 << (a_iFlag - iWord * 32))) != 0;
}

#endif

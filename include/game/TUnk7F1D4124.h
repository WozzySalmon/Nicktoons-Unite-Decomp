#ifndef GAME_TUNK7F1D4124_H
#define GAME_TUNK7F1D4124_H

#include "toshi/Defines.h"

// The weapon-upgrade info unit's four character-name virtuals were inline
// and removed by the original linker; their strings remain in this unit's
// .rodata. Their addresses are the four functions that return them in
// game/AUpgradeLists.cpp.
class TUnk7F1D4124 {
public:
    static const TCHAR *UnkStripped1() TSTRIPPED;
    static const TCHAR *UnkStripped2() TSTRIPPED;
    static const TCHAR *UnkStripped3() TSTRIPPED;
    static const TCHAR *UnkStripped4() TSTRIPPED;
};

inline const TCHAR *TUnk7F1D4124::UnkStripped1() { return "Jimmy"; }
inline const TCHAR *TUnk7F1D4124::UnkStripped2() { return "Danny"; }
inline const TCHAR *TUnk7F1D4124::UnkStripped3() { return "Timmy"; }
inline const TCHAR *TUnk7F1D4124::UnkStripped4() { return "Bob"; }

#endif

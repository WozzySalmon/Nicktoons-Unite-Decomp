#ifndef GAME_AMODELLOADERSTRIPPED_H
#define GAME_AMODELLOADERSTRIPPED_H

#include "toshi/Defines.h"

// The strings of these inline members are in the model loader's .rodata but
// no emitted code uses them. They are TSTRIPPED, like the other stand-ins
// for functions removed by the original linker (docs/prodg_notes.md).
class AModelLoaderStripped {
public:
    const TCHAR *UnkStrippedVolLight() TSTRIPPED;
    const TCHAR *UnkStrippedCaustics() TSTRIPPED;
};

inline const TCHAR *AModelLoaderStripped::UnkStrippedVolLight() { return "SB_VolLight"; }
inline const TCHAR *AModelLoaderStripped::UnkStrippedCaustics() { return "SB_Caustics"; }

#endif

#ifndef GAME_TUNK7F05DBBC_H
#define GAME_TUNK7F05DBBC_H

#include "toshi/Defines.h"

// The strings of these inline members are in the model loader's .rodata but
// no emitted code uses them. They are TSTRIPPED, like the other stand-ins
// for functions removed by the original linker (docs/prodg_notes.md).
class TUnk7F05DBBC {
public:
    const TCHAR *UnkStrippedVolLight() TSTRIPPED;
    const TCHAR *UnkStrippedCaustics() TSTRIPPED;
};

inline const TCHAR *TUnk7F05DBBC::UnkStrippedVolLight() { return "SB_VolLight"; }
inline const TCHAR *TUnk7F05DBBC::UnkStrippedCaustics() { return "SB_Caustics"; }

#endif

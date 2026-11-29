#ifndef GAME_TUNK7F059F60_H
#define GAME_TUNK7F059F60_H

#include "toshi/Defines.h"

// Placeholder for the object fn_7F059F60 stores in TUnk7F059C10's 0x2C
// (its constructor or real name is not visible in this unit). Its only
// decoded member is fn_7F05CFAC, which walks its child list and sets two
// float properties on AFXMesh nodes; the name is the function's address.
class TUnk7F059F60 {
public:
    void Unk7F05CFAC(TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F05CFAC");
};

#endif

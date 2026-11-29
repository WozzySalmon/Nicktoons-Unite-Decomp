#ifndef TOSHI_PPROPERTYWRITER_H
#define TOSHI_PPROPERTYWRITER_H

#include "toshi/TPString8.h"

class PProperties;
class PPropertyValue;

// The parts of the property parser's writer that other units use so far (as
// in OpenBarnyard, Plugins/PPropertyParser/PPropertyWriter.h). Neither the
// class nor these functions are decompiled yet: they keep their addresses.
class PPropertyWriter {
public:
    TBOOL PutBlockHeader(const TPString8 &a_rcName) __asm__("fn_7F28CEA8");
    TBOOL PutPropertyBlock(const PProperties *a_pProperties) __asm__("fn_7F28CF34");

    // The overloads of OpenBarnyard's Put, in this game's address order.
    TBOOL Put(const TPString8 &a_rcString) __asm__("fn_7F28D740");
    TBOOL Put(TUINT a_uiValue) __asm__("fn_7F28D9CC");
    TBOOL Put(TBOOL a_bValue) __asm__("fn_7F28DA88");
    TBOOL Put(TFLOAT a_fValue) __asm__("fn_7F28DA54");
    // OpenBarnyard's Put(PPropertyValue, int).
    TBOOL Put(const PPropertyValue &a_rcValue, TINT a_iFlags) __asm__("fn_7F28D2E0");
    TBOOL PutSpace() __asm__("fn_7F28D134");
    TBOOL PutEndLine() __asm__("fn_7F28D168");
};

#endif

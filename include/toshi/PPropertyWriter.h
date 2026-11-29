#ifndef TOSHI_PPROPERTYWRITER_H
#define TOSHI_PPROPERTYWRITER_H

#include "toshi/TPString8.h"

class PProperties;

// The parts of the property parser's writer that other units use so far (as
// in OpenBarnyard, Plugins/PPropertyParser/PPropertyWriter.h). Neither the
// class nor these functions are decompiled yet: they keep their addresses.
class PPropertyWriter {
public:
    TBOOL PutBlockHeader(const TPString8 &a_rcName) __asm__("fn_7F28CEA8");
    TBOOL PutPropertyBlock(const PProperties *a_pProperties) __asm__("fn_7F28CF34");
};

#endif

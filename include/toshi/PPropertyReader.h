#ifndef TOSHI_PPROPERTYREADER_H
#define TOSHI_PPROPERTYREADER_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"

// The parts of the property parser's reader and property list that other
// units use so far (OpenBarnyard's Plugins/PPropertyParser), not decompiled
// yet: the functions keep their addresses' names.
class PProperties : public TObject {
public:
    virtual ~PProperties();

    // Getters as in OpenBarnyard: each reads the named property's value
    // into a_rOut and returns whether it could. Here they are small
    // functions that call a shared one with a flag (0 or 1) that nothing
    // reads: OpenBarnyard's a_bRequired, whose check is compiled out. The
    // Optional ones (0, 7 functions) come first, as in OpenBarnyard, and the
    // callers agree: properties with a default (MaxAge, -1) use 0, those
    // without (MinAge, Name, Type, Class) use 1.
    TBOOL GetOptionalPropertyValue(TFLOAT &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F28638C");
    TBOOL GetOptionalPropertyValue(TPString8 &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F2863B0");
    TBOOL GetRequiredPropertyValue(TFLOAT &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F286464");
    TBOOL GetRequiredPropertyValue(TPString8 &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F286488");
};

class PPropertyReader {
public:
    // Reads the properties of a block.
    PProperties *LoadPropertyBlock() __asm__("fn_7F288658");
};

#endif

#ifndef TOSHI_PPROPERTYREADER_H
#define TOSHI_PPROPERTYREADER_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"

// The parts of the property parser's reader and property list that other
// units use so far (OpenBarnyard's Plugins/PPropertyParser), not decompiled
// yet: the functions keep their addresses' names.
class PProperties;

// A property's value (OpenBarnyard's PPropertyValue): its type is a TClass.
class PPropertyValue {
public:
    // The properties of a block value.
    PProperties *GetProperties() const __asm__("fn_7F28BAB4");

    // The type of a block (the types are a table of TClass pointers in
    // .sdata in OpenBarnyard's order, INT at lbl_80195FC8).
    static const TClass *TYPE_PROPS __asm__("lbl_80195FE8");
};

class PProperties : public TObject {
public:
    virtual ~PProperties();

    // The named property's value if it has type a_pType, else TNULL. Two
    // functions with the same code: by the getters' order below, the first
    // (fn_7F285B58) is the optional one.
    const PPropertyValue *GetRequiredProperty(const TPString8 &a_rcName, const TClass *a_pType) const
        __asm__("fn_7F285BA8");

    // Getters as in OpenBarnyard: each reads the named property's value
    // into a_rOut and returns whether it could. Here they are small
    // functions that call a shared one with a flag (0 or 1) that nothing
    // reads: OpenBarnyard's a_bRequired, whose check is compiled out. The
    // Optional ones (0, 7 functions) come first, as in OpenBarnyard, and the
    // callers agree: properties with a default (MaxAge, -1) use 0, those
    // without (MinAge, Name, Type, Class) use 1.
    // TBOOL is an int here, so the TBOOL getters can't be overloads of
    // the TINT ones: they get their own name.
    TBOOL GetOptionalPropertyBool(TBOOL &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F286320");
    TBOOL GetOptionalPropertyValue(TINT &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F286344");
    TBOOL GetOptionalPropertyValue(TFLOAT &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F28638C");
    TBOOL GetOptionalPropertyValue(TPString8 &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F2863B0");
    TBOOL GetRequiredPropertyValue(TINT &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F286440");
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

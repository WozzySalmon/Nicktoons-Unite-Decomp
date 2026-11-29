#ifndef TOSHI_PPROPERTYREADER_H
#define TOSHI_PPROPERTYREADER_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TRefCounted.h"
#include "toshi/TArray.h"

// The parts of the property parser's reader and property list that other
// units use so far (OpenBarnyard's Plugins/PPropertyParser), not decompiled
// yet: the functions keep their addresses' names.
class PProperties;
class PPropertyValueArray;
class PPropertyWriter;
class TVector4;

// A property's value (OpenBarnyard's PPropertyValue): its type is a TClass.
class PPropertyValue {
public:
    // The value as an int: an INT or UINT32 as it is, a FLOAT converted,
    // anything else 0.
    TINT GetInteger() const __asm__("fn_7F28B560");
    // The array of an array value.
    PPropertyValueArray *GetArray() const __asm__("fn_7F28BADC");
    // The properties of a block value.
    PProperties *GetProperties() const __asm__("fn_7F28BAB4");

    // The type of a block (the types are a table of TClass pointers in
    // .sdata in OpenBarnyard's order, INT at lbl_80195FC8).
    static const TClass *TYPE_PROPS __asm__("lbl_80195FE8");
    // The type of an array (after PROPNAME, as in OpenBarnyard).
    static const TClass *TYPE_ARRAY __asm__("lbl_80195FF0");

    const TClass *m_pType; // 0x0
    TUINT32 m_uValue;      // 0x4: OpenBarnyard's union of the values
};

// An array of values (OpenBarnyard's PPropertyValueArray, 0x14 bytes). As
// OpenBarnyard notes for the retail game, the values are a
// TArray<PPropertyValue> base at 0x4 (callers add 4 before reading them).
class PPropertyValueArray : public TRefCounted, public TArray<PPropertyValue> {
public:
    // OpenBarnyard's (not called by the code decompiled so far).
    PPropertyValueArray(TINT a_iSize);

    PPropertyValue *GetValue(TINT a_iIndex) { return &(*this)[a_iIndex]; }
};

class PProperties : public TObject {
public:
    // The constructor is out of line here (fn_7F285684). The destructor
    // keeps its declaration: ProDG drops a `delete' call if an __asm__ label
    // is put on a destructor.
    PProperties() __asm__("fn_7F285684");
    virtual ~PProperties();

    // The named property's value if it has type a_pType, else TNULL. Two
    // functions with the same code: by the getters' order below, the first
    // (fn_7F285B58) is the optional one.
    const PPropertyValue *GetOptionalProperty(const TPString8 &a_rcName, const TClass *a_pType) const
        __asm__("fn_7F285B58");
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
    // The reader's vector getter writes the three components of a vector
    // (AParticleAttractor::Create), leaving its fourth alone.
    TBOOL GetRequiredPropertyValue(TVector4 &a_rOut, const TPString8 &a_rcName) const
        __asm__("fn_7F2864AC");

    // The class is 0x18 bytes in the game (its TClass version argument); only
    // the list at 0x4..0xC is used by the code decompiled here.
    TUINT8 m_aUnk[0x14];
};

class PPropertyReader {
public:
    // Reads the properties of a block.
    PProperties *LoadPropertyBlock() __asm__("fn_7F288658");
    // Reports a problem with the block (fn_7F28A350).
    void Unk7F28A350(const TString8 &a_rMessage) __asm__("fn_7F28A350");
};

// The writer of a .gui file (OpenBarnyard's PPropertyWriter).
class PPropertyWriter {
public:
    TBOOL PutBlockHeader(const TPString8 &a_rcName) __asm__("fn_7F28CEA8");
    TBOOL PutPropertyBlock(const PProperties *a_pProperties) __asm__("fn_7F28CF34");
};

#endif

#ifndef TOSHI_PPROPERTYREADER_H
#define TOSHI_PPROPERTYREADER_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TRefCounted.h"
#include "toshi/TArray.h"
#include "toshi/TDList.h"
#include "toshi/TFileLexerUTF8.h"
#include "toshi/PPropertyName.h"

// The parts of the property parser's reader and property list that other
// units use so far (OpenBarnyard's Plugins/PPropertyParser), not decompiled
// yet: the functions keep their addresses' names.
class PProperties;
class PPropertyName;
class PPropertyValueArray;
class PPropertyWriter;
class TPString16;
class TVector4;

// A property's value (OpenBarnyard's PPropertyValue): its type is a TClass.
class PPropertyValue {
public:
    // The value as an int: an INT or UINT32 as it is, a FLOAT converted,
    // anything else 0.
    TINT GetInteger() const __asm__("fn_7F28B560");
    TBOOL GetBoolean() const __asm__("fn_7F28B6C0");
    // OpenBarnyard's IsType, CanBeType, IsDefined, IsEmpty and GetTObject.
    TBOOL IsType(const TClass *a_pType) const __asm__("fn_7F28B320");
    const TClass *GetType() const __asm__("fn_7F28B558");
    // As an int: an INT or UINT32 as it is, a FLOAT converted. TUINT keeps
    // PPropertyWriter::Put(TUINT) unambiguous (TBOOL and TINT are both int).
    TUINT GetUINT32() const __asm__("fn_7F28B5B4");
    TBOOL CanBeType(const TClass *a_pType) const __asm__("fn_7F28B334");
    TBOOL IsDefined() const __asm__("fn_7F28B0F8");
    TBOOL IsEmpty() const __asm__("fn_7F28B114");
    TObject *GetTObject() const __asm__("fn_7F28BAE4");
    // Returns the pooled string (or the empty one), OpenBarnyard's
    // GetTPString8 with a pointer return in this engine.
    TPString8 *Unk7F28B944() const __asm__("fn_7F28B944");
    // The other value accessors used by PPropertyWriter::Put; the first two
    // return pooled strings.
    const TPString16 *GetString16Value() const __asm__("fn_7F28BA0C");
    const TWCHAR *GetString16A() const __asm__("fn_7F28BA88");
    const PPropertyName *GetPropertyName() const __asm__("fn_7F28BAD4");
    // OpenBarnyard's ToString: the type's name, or "TNULL".
    static const TCHAR *ToString(const TClass *a_pType) __asm__("fn_7F28C748");
    // Two no-op casts of GetTObject() used by Serialise. Their names are the
    // addresses: no Toshi decomp has them. Defined in this unit.
    TObject *Unk7F2612B4() const;
    TObject *Unk7F2612D4() const;
    // OpenBarnyard's accessor of the pooled string held in the value.
    TPString8 &GetTPString8() __asm__("fn_7F28B788");
    // The array of an array value.
    PPropertyValueArray *GetArray() const __asm__("fn_7F28BADC");
    // OpenBarnyard's constructor from an array and assignment.
    PPropertyValue(PPropertyValueArray *a_pArray) __asm__("fn_7F28AB74");
    PPropertyValue &operator=(const PPropertyValue &a_rOther) __asm__("fn_7F28B098");
    // The properties of a block value.
    PProperties *GetProperties() const __asm__("fn_7F28BAB4");
    // The value as a float: an INT or FLOAT converted, anything else 0
    // (OpenBarnyard's GetFloat).
    TFLOAT GetFloat() const __asm__("fn_7F28B638");

    // The type of a block (the types are a table of TClass pointers in
    // .sdata in OpenBarnyard's order, INT at lbl_80195FC8).
    static const TClass *TYPE_UNDEF __asm__("lbl_80195FC4");
    static const TClass *TYPE_INT __asm__("lbl_80195FC8");
    static const TClass *TYPE_UINT32 __asm__("lbl_80195FCC");
    static const TClass *TYPE_FLOAT __asm__("lbl_80195FD0");
    static const TClass *TYPE_BOOL __asm__("lbl_80195FD4");
    static const TClass *TYPE_TPSTRING8 __asm__("lbl_80195FD8");
    static const TClass *TYPE_STRING16 __asm__("lbl_80195FDC");
    static const TClass *TYPE_STRING16A __asm__("lbl_80195FE0");
    static const TClass *TYPE_LOCALEID __asm__("lbl_80195FE4");
    static const TClass *TYPE_PROPS __asm__("lbl_80195FE8");
    static const TClass *TYPE_PROPNAME __asm__("lbl_80195FEC");
    // The type of an array (after PROPNAME, as in OpenBarnyard).
    static const TClass *TYPE_ARRAY __asm__("lbl_80195FF0");

    // OpenBarnyard's constructors from an integer (fn_7F28A9B0 stores the
    // INT type and the value), from a float (fn_7F28A9D8, the FLOAT type)
    // and from a pooled string, and its destructor (fn_7F28AD70, which frees
    // the value by type). They are out of line in the unit that is not
    // decompiled yet.
    // The undefined-value constructor (fn_7F28A998) is used by the texture
    // blocks' Load before reading token values.
    PPropertyValue() __asm__("fn_7F28A998");
    PPropertyValue(TINT a_iValue);
    PPropertyValue(TFLOAT a_fValue);
    PPropertyValue(const TPString8 &a_rString);
    PPropertyValue(PProperties *a_pProperties) __asm__("fn_7F28AAC4");
    PPropertyValue(unsigned char a_bValue) __asm__("fn_7F28A9EC");
    // The copy constructor (fn_7F28AD38): stores the undefined type, then
    // assigns the other value (fn_7F28C404, which counts pooled strings and
    // arrays). Declaring it also keeps calls returning a PPropertyValue by
    // value from getting a crclr.
    PPropertyValue(const PPropertyValue &a_rOther) __asm__("fn_7F28AD38");
    ~PPropertyValue();

    const TClass *m_pType; // 0x0
    TUINT32 m_uValue;      // 0x4: OpenBarnyard's union of the values
};

// An array of values (OpenBarnyard's PPropertyValueArray, 0x14 bytes). As
// OpenBarnyard notes for the retail game, the values are a
// TArray<PPropertyValue> base at 0x4 (callers add 4 before reading them).
class PPropertyValueArray : public TRefCounted, public TArray<PPropertyValue> {
public:
    // OpenBarnyard's (not called by the code decompiled so far).
    PPropertyValueArray() : TArray<PPropertyValue>(0, 0) {}
    PPropertyValueArray(TINT a_iSize);

    PPropertyValue *GetValue(TINT a_iIndex) { return &(*this)[a_iIndex]; }
    // OpenBarnyard's (fn_7F28C8FC): the array holds values of a_pType when
    // a_iSize is -1, or exactly a_iSize of them otherwise.
    TBOOL CanBeTypeArray(const TClass *a_pType, TINT a_iSize) __asm__("fn_7F28C8FC");
};

// A named value in a PProperties list (OpenBarnyard's PProperty): the list
// node, then the name and the value.
class PProperty : public TDList<PProperty>::TNode {
public:
    const PPropertyName &GetName() const { return m_oName; }
    const PPropertyValue &GetValue() const { return m_oValue; }

    PPropertyName m_oName;   // 0x8
    PPropertyValue m_oValue; // 0x10
};

class PProperties : public TObject, public TRefCounted {
public:
    // The constructor and destructor are out of line here (OpenBarnyard's
    // versions) and keep their addresses.
    PProperties() __asm__("fn_7F285684");
    PProperties(PProperties *a_pParent) __asm__("fn_7F2856DC");
    virtual ~PProperties();
    void Sort() __asm__("fn_7F285CF4");

    // The named property's value if it has type a_pType, else TNULL. Two
    // functions with the same code: by the getters' order below, the first
    // (fn_7F285B58) is the optional one.
    const PPropertyValue *GetOptionalProperty(const TPString8 &a_rcName, const TClass *a_pType) const
        __asm__("fn_7F285B58");
    const PPropertyValue *GetOptionalProperty(const TPString8 &a_rcName, const TPString8 &a_rcSubName, const TClass *a_pType) const
        __asm__("fn_7F285BF8");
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

    // OpenBarnyard's (fn_7F285A44).
    // Advances the property iterator (a_iState is the word at this+0xC).
    PProperties *Unk7F285CBC(const TPString8 &a_rcName, void **a_ppState) const __asm__("fn_7F285CBC");

    void AddProperty(const TPString8 &a_rcName, const PPropertyValue &a_rcValue)
        __asm__("fn_7F285A44");
    void AddProperty(const TPString8 &a_rcName, const TPString8 &a_rcSubName, const PPropertyValue &a_rcValue)
        __asm__("fn_7F285A94");

    // Reads a property block out of a TTRB symbol (OpenBarnyard's
    // PPropertyBlock's loader is not in this build).
    static TBOOL Unk7F2854F0(void *a_pSymbol, PProperties &a_rOut) __asm__("fn_7F2854F0");
    // Finds the named child of a property block, in its own pool.
    PProperties *Unk7F2862CC(const TPString8 &a_rcName) __asm__("fn_7F2862CC");

    // OpenBarnyard's GetProperty, by name and by property name. The first
    // builds a PPropertyName and calls the second.
    const PPropertyValue *GetProperty(const TPString8 &a_rcName) const __asm__("fn_7F2858A4");
    const PPropertyValue *GetProperty(const PPropertyName &a_rcName) const __asm__("fn_7F285944");

    // OpenBarnyard's layout: the parent, an intrusive list of properties and
    // their count.
    TDList<PProperty> &GetProperties() { return m_llProperties; }

    PProperties *m_pParent;           // 0x8
    TDList<PProperty> m_llProperties; // 0xC
    TINT m_iNumProperties;            // 0x14
};

class PPropertyReader {
public:
    PPropertyReader() __asm__("fn_7F2871A0");
    // The original's destroying destructor, called with flag 2 here.
    void Unk7F287240(TINT a_iFlag) __asm__("fn_7F287240");

    // Reads the properties of a block.
    PProperties *LoadPropertyBlock() __asm__("fn_7F288658");
    // Loads the named block into a_rOut from this reader.
    TBOOL Unk7F287CBC(const TString8 &a_rcName, PProperties &a_rOut, PProperties *a_pParent, TINT a_iUnk) __asm__("fn_7F287CBC");
    // OpenBarnyard's (fn_7F28A350), with a TString8 message.
    void Warning(const TString8 &a_rcMessage) __asm__("fn_7F28A350");
    // OpenBarnyard's, with the offending token first (fn_7F28A484).
    void Error(const TFileLexerUTF8::Token &a_rcToken, const TString8 &a_rcMessage)
        __asm__("fn_7F28A484");
    // OpenBarnyard's Token2Value (fn_7F288560) and GetLexer.
    PPropertyValue Token2Value(const TFileLexerUTF8::Token &a_rcToken) __asm__("fn_7F288560");
    // OpenBarnyard's GetValue
    TBOOL GetValue(PPropertyValue &a_rOut) const __asm__("fn_7F2896BC");
    TFileLexerUTF8 *GetLexer() const { return m_pLexer; }

    TUINT8 m_aUnk[0x14]; // 0x0
    TFileLexerUTF8 *m_pLexer; // 0x14
};

#endif

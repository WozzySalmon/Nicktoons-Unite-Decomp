#ifndef TOSHI_PPROPERTYREADER_H
#define TOSHI_PPROPERTYREADER_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TRefCounted.h"
#include "toshi/TRef.h"
#include "toshi/TArray.h"
#include "toshi/TDList.h"
#include "toshi/TFile.h"
#include "toshi/TFileLexerUTF8.h"
#include "toshi/TEvent.h"
#include "toshi/TPString8Static.h"
#include "toshi/PPropertyBlock.h"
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
class TQuaternion;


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
    // The assignment wrappers used by the reader (OpenBarnyard's operator=).
    PPropertyValue &operator=(const TWCHAR *a_wszValue) __asm__("fn_7F28B038");
    PPropertyValue &operator=(TINT a_iValue) __asm__("fn_7F28B068");
    PPropertyValue &operator=(PPropertyValueArray *a_pArray) __asm__("fn_7F28B0C8");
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
    PPropertyValue(TUINT32 a_uiValue) __asm__("fn_7F28A9C4");
    PPropertyValue(TFLOAT a_fValue);
    PPropertyValue(PPropertyName *a_pName) __asm__("fn_7F28AC80");
    PPropertyValue(const TPString8 &a_rString);
    PPropertyValue(PProperties *a_pProperties) __asm__("fn_7F28AAC4");
    PPropertyValue(unsigned char a_bValue) __asm__("fn_7F28A9EC");
    // The copy constructor (fn_7F28AD38): stores the undefined type, then
    // assigns the other value (fn_7F28C404, which counts pooled strings and
    // arrays). Declaring it also keeps calls returning a PPropertyValue by
    // value from getting a crclr.
    PPropertyValue(const PPropertyValue &a_rOther) __asm__("fn_7F28AD38");
    ~PPropertyValue();

    TBOOL GetBooleanValue(TBOOL &a_rOut) const __asm__("fn_7F28BC04");
    TBOOL GetIntegerValue(TINT &a_rOut) const __asm__("fn_7F28BB14");
    TBOOL GetValue(TUINT32 &a_rOut) const __asm__("fn_7F28BB64");
    TBOOL GetValue(TFLOAT &a_rOut) const __asm__("fn_7F28BBB4");
    TBOOL GetValue(TPString8 &a_rOut) const __asm__("fn_7F28BC54");
    TBOOL GetTVector4(TVector4 &a_rOut) const __asm__("fn_7F28BCF8");
    TBOOL Unk7F28BD48(TQuaternion &a_rOut) const __asm__("fn_7F28BD48");

    const TClass *m_pType; // 0x0
    union {
        TINT m_iValue;
        TUINT32 m_uiValue;
        TFLOAT m_fValue;
        TBOOL m_bValue;
        void *m_pValue;
    } m_uValue; // 0x4: raw value payload
};

// An array of values (OpenBarnyard's PPropertyValueArray, 0x14 bytes). As
// OpenBarnyard notes for the retail game, the values are a
// TArray<PPropertyValue> base at 0x4 (callers add 4 before reading them).
class PPropertyValueArray : public TRefCounted, public TArray<PPropertyValue> {
public:
    // OpenBarnyard's (not called by the code decompiled so far).
    PPropertyValueArray() : TArray<PPropertyValue>(0, 0) {}
    PPropertyValueArray(TINT a_iSize) : TArray<PPropertyValue>(a_iSize, a_iSize) {}

    PPropertyValue *GetValue(TINT a_iIndex) { return &(*this)[a_iIndex]; }
    // OpenBarnyard's (fn_7F28C8FC): the array holds values of a_pType when
    // a_iSize is -1, or exactly a_iSize of them otherwise.
    TBOOL CanBeTypeArray(const TClass *a_pType, TINT a_iSize) __asm__("fn_7F28C8FC");
};

// The raw forms read from a TTRB property symbol.
struct TUnk7F284EE0 {
    const TCHAR *m_szName;     // 0x0
    const TCHAR *m_szSubName;  // 0x4
};

struct TUnk7F285290 {
    TINT m_iUnk0;              // 0x0
    const TCHAR *m_szString;   // 0x4
};

// Raw property value record (8 bytes) converted by TUnk7F284E8C::Unk7F2852D8.
// m_iType is 0..7; the payload at +4 is read according to that tag.
// The m_oString overlay covers the whole record (case 7 passes it to Unk7F285290).
struct TUnk7F2852D8Value {
    union {
        struct {
            TINT m_iType; // 0x0
            union {
                TINT m_iValue;
                TUINT32 m_uiValue;
                TFLOAT m_fValue;
                void *m_pSymbol;
                TUnk7F284EE0 *m_pName;
                struct TUnk7F284FCC *m_pArray;
                const TCHAR *m_szString;
            } m_uValue; // 0x4
        } m_sRaw;
        TUnk7F285290 m_oString; // 0x0: case 7
    };
};

struct TUnk7F284FCC {
    TUnk7F2852D8Value *m_pValues; // 0x0
    TINT m_iCount;                // 0x4
};

struct TUnk7F2854F0Entry {
    const TUnk7F284EE0 *m_pName;       // 0x0
    const TUnk7F2852D8Value *m_pValue; // 0x4
};

class TUnk7F284E8C {
public:
    static PProperties *Unk7F284E8C(void *a_pSymbol);
    static PPropertyName *Unk7F284EE0(const TUnk7F284EE0 &a_rcName);
    static PPropertyValueArray *Unk7F284FCC(const TUnk7F284FCC &a_rcValues);
    static TPString8 Unk7F285290(const TUnk7F285290 &a_rcString);
    static PPropertyValue *Unk7F2852D8(const TUnk7F2852D8Value &a_rcValue);

    TINT m_iUnk0;                  // 0x0
    TUnk7F2854F0Entry *m_pEntries; // 0x4
    TINT m_iCount;                  // 0x8
};

// A named value in a PProperties list (OpenBarnyard's PProperty): the list
// node, then the name and the value.
class PProperty : public TDList<PProperty>::TNode {
public:
    PProperty(const PPropertyName &a_rcName, const PPropertyValue &a_rcValue);
    ~PProperty() {}

    const PPropertyName &GetName() const { return m_oName; }
    const PPropertyValue &GetValue() const { return m_oValue; }

    PPropertyName m_oName;   // 0x8
    PPropertyValue m_oValue; // 0x10
};

class PProperties : public TObject, public TRefCounted {
    TDECLARE_CLASS();

public:
    PProperties();
    PProperties(PProperties *a_pParent);
    virtual ~PProperties();

    void Clear();
    const PPropertyValue *GetProperty(const PPropertyName &a_rcName) const;
    const PPropertyValue *GetProperty(const TPString8 &a_rcName) const;
    const PPropertyValue *GetProperty(const TPString8 &a_rcName, const TPString8 &a_rcSubName) const;

    void AddProperty(const PPropertyName &a_rcName, const PPropertyValue &a_rcValue);
    void AddProperty(const TPString8 &a_rcName, const PPropertyValue &a_rcValue);
    void AddProperty(const TPString8 &a_rcName, const TPString8 &a_rcSubName,
                     const PPropertyValue &a_rcValue);
    // The reader passes its line number in r7; the original never reads it.
    void AddCommentedProperty(const PPropertyName &a_rcName, const PPropertyValue &a_rcValue,
                              const TPString8 &a_rcComment, TINT a_iLine);

    const PProperty *FindProperty(const TPString8 &a_rcName,
                                  TDList<PProperty>::Iterator &a_rIt) const;
    PProperties *Unk7F285CBC(const TPString8 &a_rcName, void **a_ppState) const;

    const PPropertyValue *GetOptionalProperty(const TPString8 &a_rcName,
                                               const TClass *a_pType) const;
    const PPropertyValue *GetRequiredProperty(const TPString8 &a_rcName,
                                               const TClass *a_pType) const;
    const PPropertyValue *GetOptionalProperty(const TPString8 &a_rcName,
                                               const TPString8 &a_rcSubName,
                                               const TClass *a_pType) const;
    PProperties *Unk7F2862CC(const TPString8 &a_rcName);

    TBOOL GetOptionalPropertyBool(TBOOL &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetOptionalPropertyValue(TINT &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetOptionalPropertyValue(TUINT32 &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetOptionalPropertyValue(TFLOAT &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetOptionalPropertyValue(TPString8 &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetOptionalPropertyValue(TVector4 &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetOptionalPropertyValue(TQuaternion &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetRequiredPropertyBool(TBOOL &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetRequiredPropertyValue(TINT &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetRequiredPropertyValue(TFLOAT &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetRequiredPropertyValue(TPString8 &a_rOut, const TPString8 &a_rcName) const;
    TBOOL GetRequiredPropertyValue(TVector4 &a_rOut, const TPString8 &a_rcName) const;

    void Sort();

    TBOOL Unk7F2864D0(TBOOL &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL Unk7F286520(TINT &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL Unk7F286570(TUINT32 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL Unk7F2865C0(TFLOAT &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL Unk7F286610(TPString8 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL Unk7F286660(TVector4 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL Unk7F2866B0(TQuaternion &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;

    // Reads a property block out of a TTRB symbol.
    static TBOOL Unk7F2854F0(void *a_pSymbol, PProperties &a_rOut);

    TDList<PProperty> &GetProperties() TSTRIPPED;

    PProperties *m_pParent;           // 0x8
    TDList<PProperty> m_llProperties; // 0xC
    TINT m_iNumProperties;            // 0x14
};

inline TDList<PProperty> &PProperties::GetProperties() { return m_llProperties; }

// The temporary sorted array used only by Sort (OpenBarnyard's
// PPropertySortedArray). Its TArray base has the original's four-word layout.
struct PPropertySortEntry {
    PPropertySortEntry() {}
    ~PPropertySortEntry() {}
    PPropertySortEntry &operator=(const PPropertySortEntry &a_rOther)
    {
        m_oName = a_rOther.m_oName;
        pProperty = a_rOther.pProperty;
        return *this;
    }
    PPropertyName m_oName; // 0x0
    PProperty *pProperty;  // 0x8
};

class PPropertySortedArray {
public:
    PPropertySortedArray(TINT a_iGrowSize) : m_oEntries(a_iGrowSize, 0) {}
    ~PPropertySortedArray() {}

    TINT FindInsertIndex(const PPropertyName &a_rcName, TBOOL &a_rbFound) const
    {
        TINT iLow = 0;
        TINT iHigh = m_oEntries.Size() - 1;
        a_rbFound = TFALSE;
        while (iLow <= iHigh) {
            TINT iMiddle = (iLow + iHigh) / 2;
            const PPropertyName &rcEntryName = m_oEntries[iMiddle].m_oName;
            TINT iResult = rcEntryName.GetName().CompareStrings(a_rcName.GetName());
            if (iResult == 0) {
                if (rcEntryName.GetSubName().GetString8().Length() == 0)
                    iResult = -1;
                else if (a_rcName.GetSubName().GetString8().Length() == 0)
                    iResult = 1;
                else
                    iResult = rcEntryName.GetSubName().CompareStrings(a_rcName.GetSubName());
            }
            if (iResult > 0) {
                iHigh = iMiddle - 1;
            } else if (iResult < 0) {
                iLow = iMiddle + 1;
            } else {
                TINT iIndex = iMiddle + 1;
                while (iIndex <= iHigh) {
                    const PPropertyName &rcNextName = m_oEntries[iIndex].m_oName;
                    TINT iNextResult = rcNextName.GetName().CompareStrings(a_rcName.GetName());
                    if (iNextResult == 0) {
                        if (rcNextName.GetSubName().GetString8().Length() == 0)
                            iNextResult = -1;
                        else if (a_rcName.GetSubName().GetString8().Length() == 0)
                            iNextResult = 1;
                        else
                            iNextResult = rcNextName.GetSubName().CompareStrings(a_rcName.GetSubName());
                    }
                    if (iNextResult != 0)
                        break;
                    iIndex++;
                }
                a_rbFound = TTRUE;
                return iIndex;
            }
        }
        return iLow;
    }

    void InsertEmpty(TINT a_iIndex, TINT a_iCount)
    {
        if (m_oEntries.Size() + a_iCount <= m_oEntries.m_iNumAllocElements) {
            for (TINT i = m_oEntries.Size() - 1; i >= a_iIndex; i--)
                m_oEntries[i + a_iCount] = m_oEntries[i];
            m_oEntries.m_iNumElements += a_iCount;
            return;
        }

        TINT iNumAlloc = m_oEntries.m_iNumAllocElements +
                         ((a_iCount < m_oEntries.m_iGrowSize) ? m_oEntries.m_iGrowSize : a_iCount);
        PPropertySortEntry *pNewEntries = new PPropertySortEntry[iNumAlloc];
        TINT iNumOld = m_oEntries.Size();
        if (m_oEntries.m_pData) {
            for (TINT i = 0; i < a_iIndex; i++)
                pNewEntries[i] = m_oEntries[i];
            for (TINT i = a_iIndex; i < iNumOld; i++)
                pNewEntries[i + a_iCount] = m_oEntries[i];
            delete[] m_oEntries.m_pData;
        }
        m_oEntries.m_iNumAllocElements = iNumAlloc;
        m_oEntries.m_pData = pNewEntries;
        m_oEntries.m_iNumElements += a_iCount;
    }

    void Insert(const PPropertyName &a_rcName, PProperty *a_pProperty)
    {
        PPropertyName oName(a_rcName);
        TBOOL bFound;
        TINT iIndex = FindInsertIndex(oName, bFound);
        InsertEmpty(iIndex, 1);
        m_oEntries[iIndex].m_oName = oName;
        m_oEntries[iIndex].pProperty = a_pProperty;
    }

    TINT GetNumEntries() const { return m_oEntries.Size(); }
    PProperty *GetProperty(TINT a_iIndex) const { return m_oEntries[a_iIndex].pProperty; }
    TArray<PPropertySortEntry>::Iterator Begin() { return m_oEntries.Begin(); }
    TArray<PPropertySortEntry>::Iterator End() { return m_oEntries.End(); }

private:
    TArray<PPropertySortEntry> m_oEntries;
};

// The event thrown by the reader's parse-error emitter (OpenBarnyard's
// PPropertyReaderParseError). The two messages are put into it by
// Error/Warning, the token by the lexer's parse-error callback.
class PPropertyReaderParseError {
public:
    PPropertyReaderParseError() {}
    ~PPropertyReaderParseError() {}

    TFileLexerUTF8::Token m_oToken; // 0x0
    const TCHAR *m_szFileName;      // 0xC
    const TCHAR *m_szMessage;       // 0x10
};

// Reads properties files (.ini) and the .gui files' property blocks into
// PProperties (the layout and the functions are OpenBarnyard's, minus the
// definition-block loading, whose function strings are still in .rodata).
class PPropertyReader : public TObject {
    TDECLARE_CLASS();

public:
    // OpenBarnyard's DefinitionBlock: a pooled name, sorted by its pointer,
    // and a counted block handler.
    struct DefinitionBlock {
        TPString8 strName;       // 0x0
        TRef<PPropertyBlock> pBlock; // 0x4
    };

    typedef TGenericEmitter Emitter;

    PPropertyReader();
    virtual ~PPropertyReader();

    virtual TBOOL Open(const TString8 &a_rcFileName, TINT a_iTokenLookahead);
    virtual TBOOL Open(const TString8 &a_rcFileName, TFile *a_pFile, TINT a_iTokenLookahead);

    void Close();
    void AddDefinitionBlock(TRef<PPropertyBlock> a_pBlock);

    TBOOL Load(const TString8 &a_rcFileName, PProperties &a_rProperties, TBOOL a_bLowerCase);
    // The reported line of the last block's opening brace (m_aBlockLines).
    TINT GetLastBlockLine() const { return m_aBlockLines.m_pData[m_aBlockLines.Size() - 1]; }

    PProperties *LoadPropertyBlock();
    TBOOL LoadPropertyBlock(PProperties &a_rProperties) TSTRIPPED;
    TBOOL LoadProperty(PProperties *a_pProperties);
    TBOOL LoadPropertyName(TPString8 &a_rName, TPString8 &a_rSubName);
    TBOOL LoadBlockHeader(TPString8 &a_rName) TSTRIPPED;
    TBOOL GetValue(PPropertyValue &a_rValue);

    PPropertyValue Token2Value(const TFileLexerUTF8::Token &a_rcToken);

    void Error(const TString8 &a_rcMessage);
    void Error(const TFileLexerUTF8::Token &a_rcToken, const TString8 &a_rcMessage);
    void Warning(const TString8 &a_rcMessage);
    void Warning(const TFileLexerUTF8::Token &a_rcToken, const TString8 &a_rcMessage);

    Emitter *GetParseErrorEmitter() { return &m_oEmitter; }
    TFileLexerUTF8 *GetLexer() const { return m_pLexer; }

private:
    TBOOL ResolveIncludePath(const TString8 &a_rcIncludeName, TString8 &a_rOutPath);
    TBOOL LoadInclude(const TString8 &a_rcPath, PProperties &a_rProperties);
    TBOOL SkipBlock() TSTRIPPED;
    static TBOOL OnLexerParseError(PPropertyReader *a_pReader, TFileLexerUTF8 *a_pLexer,
                                   TFileLexerUTF8::ParseError *a_pError);
    // OpenBarnyard's Token2Value's "true" and "false", built here because
    // the strings are in this unit's static initialiser.
    static TPString8Static ms_strTrue;
    static TPString8Static ms_strFalse;

public:
    TString8 m_strFileName;                // 0x4
    TFile *m_pFile;                        // 0x10
    TFileLexerUTF8 *m_pLexer;              // 0x14
    TArray<DefinitionBlock> m_aDefinitionBlocks; // 0x18
    TBOOL m_bLoadComments;                 // 0x28
    TBOOL m_bAssertOnError;                // 0x2C
    TArray<TINT> m_aBlockLines;            // 0x30
    TGenericEmitter m_oEmitter;            // 0x40
    TGenericListener m_oLexerListener;     // 0x4C

};

#endif

#ifndef TOSHI_PPROPERTYREADER_H
#define TOSHI_PPROPERTYREADER_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/TRefCounted.h"
#include "toshi/TRef.h"
#include "toshi/TArray.h"
#include "toshi/TSortedArray.h"
#include "toshi/TDList.h"
#include "toshi/TQList.h"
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


// A property's value (OpenBarnyard's PPropertyValue, src/toshi/PPropertyValue.cpp):
// its type is a TClass, and the value is a word that the type says how to read.
class PPropertyValue {
public:
    // The types. This engine has TPString16 values where OpenBarnyard has
    // locale IDs. The TClass objects for the plain types are defined with
    // the values; TYPE_UNDEF is TNULL.
    static const TClass *TYPE_UNDEF;
    static const TClass *TYPE_INT;
    static const TClass *TYPE_UINT32;
    static const TClass *TYPE_FLOAT;
    static const TClass *TYPE_BOOL;
    static const TClass *TYPE_TPSTRING8;
    static const TClass *TYPE_TPSTRING16;
    static const TClass *TYPE_STRING16;
    // A 16-bit string the value owns (it frees it).
    static const TClass *TYPE_STRING16A;
    static const TClass *TYPE_PROPS;
    static const TClass *TYPE_PROPNAME;
    static const TClass *TYPE_ARRAY;
    // A type that is a TManagedPtr holds a pointer to a counted block.
    static const TClass *TYPE_MANAGEDPTR;

    static TClass ms_oClassINT;
    static TClass ms_oClassUINT32;
    static TClass ms_oClassFLOAT;
    static TClass ms_oClassBOOL;
    static TClass ms_oClassTPString8;
    static TClass ms_oClassTPString16;
    static TClass ms_oClassString16;
    static TClass ms_oClassString16A;
    static TClass ms_oClassPPropertyName;
    static TClass ms_oClassPPropertyValueArray;

    PPropertyValue();
    PPropertyValue(TINT a_iValue);
    PPropertyValue(TUINT32 a_uiValue);
    PPropertyValue(TFLOAT a_fValue);
    PPropertyValue(unsigned char a_bValue);
    PPropertyValue(const TPString8 &a_rcValue);
    PPropertyValue(TWCHAR *a_wszValue, TBOOL a_bOwned);
    PPropertyValue(PProperties *a_pProperties);
    PPropertyValue(PPropertyValueArray *a_pArray);
    PPropertyValue(const PPropertyName &a_rcName);
    PPropertyValue(TObject *a_pObject);
    // Declaring it also keeps calls returning a PPropertyValue by value from
    // getting a crclr.
    PPropertyValue(const PPropertyValue &a_rcOther);
    ~PPropertyValue();

    PPropertyValue &operator=(TINT a_iValue);
    PPropertyValue &operator=(const TWCHAR *a_wszValue);
    PPropertyValue &operator=(const PPropertyValue &a_rcOther);
    PPropertyValue &operator=(PPropertyValueArray *a_pArray);

    TBOOL IsDefined() const;
    TBOOL IsEmpty() const;
    TBOOL IsType(const TClass *a_pType) const;
    TBOOL CanBeType(const TClass *a_pType) const;
    const TClass *GetType() const;

    TINT GetInteger() const;
    // TUINT keeps PPropertyWriter::Put(TUINT) unambiguous (TBOOL and TINT
    // are both int).
    TUINT GetUINT32() const;
    TFLOAT GetFloat() const;
    TBOOL GetBoolean() const;

    TPString8 &GetTPString8();
    TPString16 &GetTPString16();
    TWCHAR *GetString16();
    // The empty pooled string for another type.
    const TPString8 &GetTPString8() const;
    const TPString16 &GetTPString16() const;
    // The string of a String16 or String16A value, or TNULL.
    const TWCHAR *GetString16() const;
    PProperties *GetProperties() const;
    const PPropertyName *GetPropertyName() const;
    PPropertyValueArray *GetArray() const;
    TObject *GetTObject() const;
    // The value word as the counted pointer it holds.
    TRef<PProperties> &GetPropertiesMP();
    TRef<PPropertyValueArray> &GetPropArrayMP();

    TBOOL GetValue(TINT &a_rOut) const;
    TBOOL GetValue(TUINT32 &a_rOut) const;
    TBOOL GetValue(TFLOAT &a_rOut) const;
    TBOOL GetBooleanValue(TBOOL &a_rOut) const;
    TBOOL GetValue(TPString8 &a_rOut) const;
    // An array of 3 or 4 numbers: the first three (the callers pass a
    // TVector4, whose w is left alone).
    TBOOL GetTVector3(TVector4 &a_rOut) const;
    // An array of 3 numbers (w is then 1) or 4.
    TBOOL GetTQuaternion(TQuaternion &a_rOut) const;

    void SetUndef();
    void SetInteger(TINT a_iValue);
    void SetTPString8(const TPString8 &a_rcValue);
    void SetString16(TWCHAR *a_wszValue);
    void SetString16A(TWCHAR *a_wszValue);
    void SetArray(PPropertyValueArray *a_pArray);
    void SetTObject(TObject *a_pObject);

    // The value as text (dead-stripped).
    TString8 ToString() const TSTRIPPED;
    // The type's name, or "TNULL".
    static const TCHAR *ToString(const TClass *a_pType);

    // Two no-op casts of GetTObject() used by Serialise. Their names are the
    // addresses: no Toshi decomp has them. Defined in TGUIDeserialisable.cpp.
    TObject *GetTextureSection() const;
    TObject *GetStyle() const;

private:
    void ReleaseReference();
    TBOOL ChangeType(const TClass *a_pType);
    void Assign(const PPropertyValue &a_rcOther);

public:
    const TClass *m_pType; // 0x0
    union {
        TINT m_iValue;
        TUINT32 m_uiValue;
        TFLOAT m_fValue;
        TBOOL m_bValue;
        void *m_pValue;
        TWCHAR *m_wszValue;
        PPropertyName *m_pName;
        TRefCounted *m_pManaged;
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
    TBOOL CanBeTypeArray(const TClass *a_pType, TINT a_iSize) const;
    TBOOL GetTVector3(TVector4 &a_rOut) const;
    TBOOL GetTQuaternion(TQuaternion &a_rOut) const;

    // TRef's release.
    void Delete() { delete this; }
};

// The raw forms read from a TTRB property symbol.
struct PRawPropertyName {
    const TCHAR *m_szName;     // 0x0
    const TCHAR *m_szSubName;  // 0x4
};

struct PRawPropertyString {
    TINT m_iUnk0;              // 0x0
    const TCHAR *m_szString;   // 0x4
};

// Raw property value record (8 bytes) converted by PRawPropertyReader::CreateValue.
// m_iType is 0..7; the payload at +4 is read according to that tag.
// The m_oString overlay covers the whole record (case 7 passes it to CreateString).
struct PRawPropertyValue {
    union {
        struct {
            TINT m_iType; // 0x0
            union {
                TINT m_iValue;
                TUINT32 m_uiValue;
                TFLOAT m_fValue;
                void *m_pSymbol;
                PRawPropertyName *m_pName;
                struct PRawPropertyArray *m_pArray;
                const TCHAR *m_szString;
            } m_uValue; // 0x4
        } m_sRaw;
        PRawPropertyString m_oString; // 0x0: case 7
    };
};

struct PRawPropertyArray {
    PRawPropertyValue *m_pValues; // 0x0
    TINT m_iCount;                // 0x4
};

struct PRawProperty {
    const PRawPropertyName *m_pName;       // 0x0
    const PRawPropertyValue *m_pValue; // 0x4
};

class PRawPropertyReader {
public:
    static PProperties *CreateProperties(void *a_pSymbol);
    static PPropertyName *CreateName(const PRawPropertyName &a_rcName);
    static PPropertyValueArray *CreateArray(const PRawPropertyArray &a_rcValues);
    static TPString8 CreateString(const PRawPropertyString &a_rcString);
    static PPropertyValue *CreateValue(const PRawPropertyValue &a_rcValue);

    TINT m_iUnk0;                  // 0x0
    PRawProperty *m_pEntries; // 0x4
    TINT m_iCount;                  // 0x8
};

// A named value in a PProperties list (OpenBarnyard's PProperty): the list
// node, then the name and the value. The list is a TQList here, not
// OpenBarnyard's TDList: PProperties' destructor inlines the list's clearing
// loop and the root's unlink (TDList destructors call RemoveAll out of
// line), and AddProperty and Sort link at the tail in TQList's
// InsertBefore order.
class PProperty : public TQList<PProperty>::TNode {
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
                                  TQList<PProperty>::Iterator &a_rIt) const;
    PProperties *GetNextProperties(const TPString8 &a_rcName, void **a_ppState) const;

    const PPropertyValue *GetOptionalProperty(const TPString8 &a_rcName,
                                               const TClass *a_pType) const;
    const PPropertyValue *GetRequiredProperty(const TPString8 &a_rcName,
                                               const TClass *a_pType) const;
    const PPropertyValue *GetOptionalProperty(const TPString8 &a_rcName,
                                               const TPString8 &a_rcSubName,
                                               const TClass *a_pType) const;
    PProperties *GetPropertiesNamed(const TPString8 &a_rcName);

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

    TBOOL GetBoolValueOrFalse(TBOOL &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL GetPropertyValueOrFalse(TINT &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL GetPropertyValueOrFalse(TUINT32 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL GetPropertyValueOrFalse(TFLOAT &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL GetPropertyValueOrFalse(TPString8 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL GetPropertyValueOrFalse(TVector4 &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;
    TBOOL GetPropertyValueOrFalse(TQuaternion &a_rOut, const TPString8 &a_rcName, TBOOL a_bRequired) const;

    // Reads a property block out of a TTRB symbol.
    static TBOOL LoadFromSymbol(void *a_pSymbol, PProperties &a_rOut);

    TQList<PProperty> &GetProperties() TSTRIPPED;

    PProperties *m_pParent;           // 0x8
    TQList<PProperty> m_llProperties; // 0xC
    TINT m_iNumProperties;            // 0x14
};

inline TQList<PProperty> &PProperties::GetProperties() { return m_llProperties; }

// The temporary sorted array used only by Sort (OpenBarnyard's
// PPropertySortedArray). Its TArray base has the original's four-word layout.
struct PPropertySortEntry {
    PPropertySortEntry() {}
    PPropertySortEntry(const PPropertyName &a_rcName, PProperty *a_pProperty)
        : m_oName(a_rcName), pProperty(a_pProperty)
    {
    }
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
    typedef TArray<PPropertySortEntry>::Iterator Iterator;

    PPropertySortedArray(TINT a_iGrowSize) : m_oEntries(a_iGrowSize, 0) {}
    ~PPropertySortedArray() {}

    // Compares an entry's name with a_rcName; an empty sub name sorts first.
    static TINT Compare(const PPropertyName &a_rcEntryName, const PPropertyName &a_rcName)
    {
        TINT iResult = a_rcEntryName.GetName().CompareStrings(a_rcName.GetName());
        if (iResult == 0) {
            if (a_rcEntryName.GetSubName().GetString8().Length() == 0)
                iResult = -1;
            else if (a_rcName.GetSubName().GetString8().Length() == 0)
                iResult = 1;
            else
                iResult = a_rcEntryName.GetSubName().CompareStrings(a_rcName.GetSubName());
        }
        return iResult;
    }

    // The place to insert a_rcName at: after the entries with the same
    // name. The original tests the negated comparison (`neg.`) and reads
    // the entries as pointer sums.
    Iterator FindInsertIndex(const PPropertyName &a_rcName, TBOOL &a_rbFound)
    {
        TINT iLow = 0;
        TINT iHigh = m_oEntries.Size() - 1;
        a_rbFound = TFALSE;
        while (iLow <= iHigh) {
            TINT iMiddle = (iLow + iHigh) / 2;
            TINT iResult = -Compare((m_oEntries.m_pData + iMiddle)->m_oName, a_rcName);
            if (iResult < 0) {
                iHigh = iMiddle - 1;
            } else if (iResult > 0) {
                iLow = iMiddle + 1;
            } else {
                TINT iIndex = iMiddle + 1;
                while (iIndex <= iHigh) {
                    TINT iNextResult = -Compare((m_oEntries.m_pData + iIndex)->m_oName, a_rcName);
                    if (iNextResult != 0)
                        break;
                    iIndex++;
                }
                a_rbFound = TTRUE;
                return m_oEntries.IteratorAt(iIndex);
            }
        }
        return m_oEntries.IteratorAt(iLow);
    }

    // Makes room for a_iCount entries at a_iIndex.
    void InsertEmpty(TINT a_iIndex, TINT a_iCount)
    {
        TINT i;
        if (m_oEntries.m_iNumElements + a_iCount > m_oEntries.m_iNumAllocElements) {
            TINT iNumAlloc = m_oEntries.m_iNumAllocElements +
                             TArray<PPropertySortEntry>::TArrayMax(a_iCount, m_oEntries.m_iGrowSize);
            PPropertySortEntry *pNewEntries = new PPropertySortEntry[iNumAlloc];
            TINT iNumOld = m_oEntries.m_iNumElements;
            if (m_oEntries.m_pData) {
                if (a_iIndex > 0) {
                    for (i = 0; i < a_iIndex; i++)
                        pNewEntries[i] = m_oEntries.m_pData[i];
                }
                if (iNumOld - a_iIndex > 0) {
                    for (i = a_iIndex; i < iNumOld; i++)
                        pNewEntries[i + a_iCount] = m_oEntries.m_pData[i];
                }
                delete[] m_oEntries.m_pData;
            }
            m_oEntries.m_iNumAllocElements = iNumAlloc;
            m_oEntries.m_pData = pNewEntries;
            m_oEntries.m_iNumElements += a_iCount;
        } else {
            if (a_iIndex < m_oEntries.m_iNumElements) {
                for (i = m_oEntries.m_iNumElements - 1; i >= a_iIndex; i--)
                    m_oEntries.m_pData[i + a_iCount] = m_oEntries.m_pData[i];
            }
            m_oEntries.m_iNumElements += a_iCount;
        }
    }

    void InsertAt(const Iterator &a_rIt, const PPropertySortEntry &a_rcEntry)
    {
        InsertEmpty(a_rIt.Index(), 1);
        m_oEntries[a_rIt.Index()] = a_rcEntry;
    }

    void Insert(const PPropertyName &a_rcName, PProperty *a_pProperty)
    {
        TBOOL bFound = TFALSE;
        PPropertySortEntry oEntry(a_rcName, a_pProperty);
        Iterator it = FindInsertIndex(oEntry.m_oName, bFound);
        InsertAt(it, oEntry);
    }

    TINT GetNumEntries() const { return m_oEntries.Size(); }
    PProperty *GetProperty(TINT a_iIndex) const { return m_oEntries[a_iIndex].pProperty; }
    Iterator Begin() { return m_oEntries.Begin(); }
    Iterator End() { return m_oEntries.End(); }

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
        DefinitionBlock() {}
        // Declared: with the one GCC writes, ~PPropertyReader gets its
        // TSortedArray<DefinitionBlock> destructor inline instead of the
        // original's call.
        ~DefinitionBlock() {}
        DefinitionBlock(const TPString8 &a_rName, const TRef<PPropertyBlock> &a_rBlock)
            : strName(a_rName), pBlock(a_rBlock)
        {
        }

        TPString8 strName;       // 0x0
        TRef<PPropertyBlock> pBlock; // 0x4
    };

    // OpenBarnyard's order: by the pooled name pointers.
    struct DefinitionBlockSort {
        TINT operator()(const DefinitionBlock &a_rcFirst, const DefinitionBlock &a_rcSecond) const
        {
            return a_rcFirst.strName.Compare(a_rcSecond.strName);
        }
    };

    typedef TEmitter<PPropertyReader, PPropertyReaderParseError> Emitter;

    PPropertyReader();
    virtual ~PPropertyReader();

    virtual TBOOL Open(const TString8 &a_rcFileName, TINT a_iTokenLookahead);
    virtual TBOOL Open(const TString8 &a_rcFileName, TFile *a_pFile, TINT a_iTokenLookahead);

    void Close();
    void AddDefinitionBlock(TRef<PPropertyBlock> a_pBlock);

    TBOOL Load(const TString8 &a_rcFileName, PProperties &a_rProperties, TBOOL a_bLowerCase);
    // The reported line of the last block's opening brace (m_aBlockLines).
    TINT GetLastBlockLine() const TSTRIPPED;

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

    // Inline, defined after the class (declared TSTRIPPED so this unit,
    // which writes the vtable, doesn't emit out-of-line copies).
    Emitter *GetParseErrorEmitter() TSTRIPPED;
    TFileLexerUTF8 *GetLexer() const TSTRIPPED;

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
    TSortedArray<DefinitionBlock, DefinitionBlockSort> m_aDefinitionBlocks; // 0x18
    TBOOL m_bLoadComments;                 // 0x28
    TBOOL m_bAssertOnError;                // 0x2C
    TArray<TINT> m_aBlockLines;            // 0x30
    Emitter m_oEmitter;                    // 0x40
    TGenericListener m_oLexerListener;     // 0x4C

};

inline TINT PPropertyReader::GetLastBlockLine() const { return m_aBlockLines.m_pData[m_aBlockLines.Size() - 1]; }
inline PPropertyReader::Emitter *PPropertyReader::GetParseErrorEmitter() { return &m_oEmitter; }
inline TFileLexerUTF8 *PPropertyReader::GetLexer() const { return m_pLexer; }

#endif

#ifndef TOSHI_PBPROPERTIES_H
#define TOSHI_PBPROPERTIES_H

#include "toshi/Defines.h"

// The binary properties a TRB file's "Main" symbol points at (Toshi's
// PPropertyParser plugin), with OpenBarnyard's names
// (Plugins/PPropertyParser/PBProperties.h). Only the members this game's
// units use; the data is read in place.
class PBProperties;
class PBPropertyValueArray;

class PBPropertyValue {
public:
    enum Type {
        TYPE_INT,
        TYPE_UINT32,
        TYPE_FLOAT,
        TYPE_BOOL,
        TYPE_PROPERTIES,
        TYPE_PROPERTYNAME,
        TYPE_ARRAY,
        TYPE_STRING,
        TYPE_LOCALESTRING
    };

    TINT GetInteger() const { return m_uValue.Int; }
    // An int value is converted.
    TFLOAT GetFloat() const { return m_eType == TYPE_FLOAT ? m_uValue.Float : (TFLOAT)m_uValue.Int; }
    const TCHAR *GetString() const { return m_uValue.String; }
    PBProperties *GetProperties() const { return m_uValue.Properties; }
    PBPropertyValueArray *GetArray() const { return m_uValue.Array; }

    Type m_eType; // 0x0
    union {
        TINT Int;
        TUINT32 UInt32;
        TFLOAT Float;
        TBOOL Bool;
        const TCHAR *String;
        PBProperties *Properties;
        PBPropertyValueArray *Array;
    } m_uValue; // 0x4
};

class PBPropertyValueArray {
public:
    TUINT GetSize() const { return m_iSize; }
    PBPropertyValue *GetValue(TUINT a_uiIndex) const { return &m_pValues[a_uiIndex]; }

    PBPropertyValue *m_pValues; // 0x0
    TUINT m_iSize;              // 0x4
};

class PBPropertyName {
public:
    const TCHAR *GetString() const { return m_szName; }

    const TCHAR *m_szName; // 0x0
};

class PBProperties {
public:
    class PBProperty {
    public:
        const PBPropertyName &GetName() const { return *m_pName; }
        PBPropertyValue *GetValue() const { return m_pValue; }

        PBPropertyName *m_pName;   // 0x0
        PBPropertyValue *m_pValue; // 0x4
    };

    TINT GetPropertyCount() const { return m_iCount; }

    PBProperties *m_pParent;     // 0x0
    PBProperty *m_pProperties;   // 0x4
    TINT m_iCount;               // 0x8
};

#endif

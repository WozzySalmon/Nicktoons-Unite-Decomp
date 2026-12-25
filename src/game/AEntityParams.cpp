// Unit 0x7F0699C0-0x7F06A114: the property-list readers (AEntityParams).
#include <new>
#include "game/AEntityParamList.h"
#include "game/AEntityParams.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"


// The property list's entries: 0x14 bytes each, the name and its length at
// the start, the type at 8 and the value at 0x10 (a byte at 0x13).
struct AEntityParamEntry {
    const TCHAR *m_szName; // 0x0: TNULL for an empty entry
    TINT m_iLength;        // 0x4
    TINT m_iType;          // 0x8
    TINT m_iUnk0C;         // 0xC
    union {
        TINT m_iValue;
        TFLOAT m_fValue;
        const TCHAR *m_szValue;
        const TVector4 *m_pVector;
        AEntityParamList *m_pList;
        TUINT8 m_aucValue[4]; // the byte at 0x13 is the last
    };
};

// Entry a_i of the list, with the offset first in the address as the
// original has it.
#define ENTRY(a_i) (*(AEntityParamEntry *)((a_i) * sizeof(AEntityParamEntry) + (TUINT)m_pEntries))

// Each reader below searches the list for the property with the name (the
// same length and the same letters, ignoring the case) and reads its value.
#define MATCHES(a_i) \
    (ENTRY(a_i).m_szName != TNULL && iLength == ENTRY(a_i).m_iLength && \
     TStringManager::String8CompareNoCase(ENTRY(a_i).m_szName, a_pName, iLength) == 0)

AEntityParam *AEntityParams::FindParam(const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i))
            return (AEntityParam *)&((AEntityParamEntry *)m_pEntries)[i];
    }
    return TNULL;
}

AEntityParamList *AEntityParams::GetList() const
{
    for (TINT i = 0; i < m_iCount; i++) {
        if (ENTRY(i).m_iType == 8)
            return ENTRY(i).m_pList;
    }
    return TNULL;
}

TBOOL AEntityParams::GetInt(TINT &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_iValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

// Reads the byte at 0x13 of the entry. The callers pass a TBOOL; only its
// low byte is written.
TBOOL AEntityParams::GetBool(TBOOL &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i)) {
            *(TUINT8 *)&a_rValue = ENTRY(i).m_aucValue[3];
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::GetFloat(TFLOAT &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_fValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::GetIntAsBool(TBOOL &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_iValue != 0;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::GetVector(TVector4 &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i)) {
            a_rValue = *ENTRY(i).m_pVector;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::GetValue(TINT &a_rValue, const char *a_pName) const
{
    return GetInt(a_rValue, a_pName);
}

TBOOL AEntityParams::GetValue(TFLOAT &a_rValue, const char *a_pName) const
{
    return GetFloat(a_rValue, a_pName);
}

TBOOL AEntityParams::GetFlag(TINT &a_rValue, const char *a_pName) const
{
    return GetIntAsBool((TBOOL &)a_rValue, a_pName);
}

TBOOL AEntityParams::GetValue(TVector4 &a_rValue, const char *a_pName) const
{
    return GetVector(a_rValue, a_pName);
}

TBOOL AEntityParams::GetString(const char *&a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_szValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::GetString(TPString8 &a_rString, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (MATCHES(i)) {
            a_rString = TPString8::Create(TStringPools::GetTPString8Pool(), ENTRY(i).m_szValue, TNULL);
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::GetValue(TPString8 &a_rValue, const TCHAR *a_pName) const
{
    return GetString(a_rValue, a_pName);
}

TBOOL AEntityParams::GetValue(const char *&a_rValue, const char *a_pName) const
{
    return GetString(a_rValue, a_pName);
}

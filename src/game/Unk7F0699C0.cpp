// Unit 0x7F0699C0-0x7F06A114: the property-list readers (AEntityParams).
#include <new>
#include "game/TUnk7F069A64.h"
#include "game/AEntityParams.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8Static.h"


// The property list's entries: 0x14 bytes each, the name and its length at
// the start, the type at 8 and the value at 0x10 (a byte at 0x13).
struct TUnk7F069E78Entry {
    const TCHAR *m_szName; // 0x0: TNULL for an empty entry
    TINT m_iLength;        // 0x4
    TINT m_iType;          // 0x8
    TINT m_iUnk0C;         // 0xC
    union {
        TINT m_iValue;
        TFLOAT m_fValue;
        const TCHAR *m_szValue;
        const TVector4 *m_pVector;
        TUnk7F069A64List *m_pList;
        TUINT8 m_ucValue13[4]; // the byte at 0x13 is the last
    };
};

// Entry a_i of the list, with the offset first in the address as the
// original has it.
#define ENTRY(a_i) (*(TUnk7F069E78Entry *)((a_i) * sizeof(TUnk7F069E78Entry) + (TUINT)m_pUnk8))

// Each reader below searches the list for the property with the name (the
// same length and the same letters, ignoring the case) and reads its value.
#define MATCHES(a_i) \
    (ENTRY(a_i).m_szName != TNULL && iLength == ENTRY(a_i).m_iLength && \
     TStringManager::String8CompareNoCase(ENTRY(a_i).m_szName, a_pName, iLength) == 0)

TUnk7F0699C0 *AEntityParams::Unk7F0699C0(const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i))
            return (TUnk7F0699C0 *)&((TUnk7F069E78Entry *)m_pUnk8)[i];
    }
    return TNULL;
}

TUnk7F069A64List *AEntityParams::Unk7F069A64() const
{
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (ENTRY(i).m_iType == 8)
            return ENTRY(i).m_pList;
    }
    return TNULL;
}

TBOOL AEntityParams::Unk7F069AA8(TINT &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_iValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

// Reads the byte at 0x13 of the entry. The callers pass a TBOOL; only its
// low byte is written.
TBOOL AEntityParams::Unk7F069B5C(TBOOL &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            *(TUINT8 *)&a_rValue = ENTRY(i).m_ucValue13[3];
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F069C10(TFLOAT &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_fValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F069CC4(TBOOL &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_iValue != 0;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F069D88(TVector4 &a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = *ENTRY(i).m_pVector;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F069E58(TINT &a_rValue, const char *a_pName) const
{
    return Unk7F069AA8(a_rValue, a_pName);
}

TBOOL AEntityParams::Unk7F069E78(TFLOAT &a_rValue, const char *a_pName) const
{
    return Unk7F069C10(a_rValue, a_pName);
}

TBOOL AEntityParams::Unk7F069E98(TINT &a_rValue, const char *a_pName) const
{
    return Unk7F069CC4((TBOOL &)a_rValue, a_pName);
}

TBOOL AEntityParams::Unk7F069EB8(TVector4 &a_rValue, const char *a_pName) const
{
    return Unk7F069D88(a_rValue, a_pName);
}

TBOOL AEntityParams::Unk7F069ED8(const char *&a_rValue, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rValue = ENTRY(i).m_szValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F069F8C(TPString8 &a_rString, const char *a_pName) const
{
    TINT iLength = TStringManager::String8Length(a_pName);
    for (TINT i = 0; i < m_iUnk4; i++) {
        if (MATCHES(i)) {
            a_rString = TPString8::Create(TUnk80196050::GetTPString8Pool(), ENTRY(i).m_szValue, TNULL);
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F06A0D4(TPString8 &a_rValue, const TCHAR *a_pName) const
{
    return Unk7F069F8C(a_rValue, a_pName);
}

TBOOL AEntityParams::Unk7F06A0F4(const char *&a_rValue, const char *a_pName) const
{
    return Unk7F069ED8(a_rValue, a_pName);
}

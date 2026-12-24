// Unit 0x7F015BD8-0x7F015E8C: the destructor of TUnk7F015BD8 and its record
// array and node list helpers (include/game/TUnk7F015BD8.h).
#include <new>
#include "game/TUnk7F015BD8.h"

TUnk7F015BD8::~TUnk7F015BD8()
{
    m_oRecords.ClearRecords();
}

void TUnk7F015C24::ReleaseNodes()
{
    Iterator it;
    for (it = Begin(); it != End(); ++it)
        it->Unk04();
    Clear();
}

void TUnk7F015C24::Clear()
{
    DeleteAll();
}

void TUnk7F015BD850::ClearRecords()
{
    TUnk7F015BD860 oRecord;
    for (TINT i = 0; i < m_iCount; i++) {
        const TUnk7F015BD860 &rRecord = oRecord;
        m_aRecords[i] = rRecord;
    }
    m_iCount = 0;
}

const TCHAR *TUnk7F015BD8::UnkStripped0()
{
    return "";
}

TFLOAT TUnk7F015BD8::UnkStripped1(TFLOAT a_fValue)
{
    return a_fValue < -5.0f ? 1.0f : 0.0f;
}

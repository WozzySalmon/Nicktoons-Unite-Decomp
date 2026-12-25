// Unit 0x7F14BA28-0x7F14C018: APowerupData, split from game/APropBubblePlatform.cpp.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/APowerupData.h"

// The folder format of the table files (.sdata, pointing at this unit's
// .rodata, right after "bad_alloc").
const TCHAR *g_szCommonDataPath __asm__("g_szCommonDataPath") = "data\\common\\%s";

extern TFLOAT *g_pfPowerupData __asm__("g_pfPowerupData");

void LoadPowerupData(const TCHAR *a_szFile) __asm__("LoadPowerupData__FPCc");

void UnloadPowerupData() __asm__("UnloadPowerupData__Fv");

// ---------------------------------------------------------------------------
// APowerupData: the "Powerup.trb" table.

APowerupData::APowerupData()
    : m_oTable(10, 0)
{
    Load("Powerup.trb");
}

APowerupData::~APowerupData()
{
    UnloadPowerupData();
}

TINT APowerupData::Load(const TCHAR *a_szFile)
{
    TString8 str;
    str.Format(g_szCommonDataPath, a_szFile);
    LoadPowerupData(str);
    TFLOAT fValue;
    fValue = g_pfPowerupData[0];
    SetValue(6, &fValue);
    fValue = g_pfPowerupData[1];
    SetValue(7, &fValue);
    fValue = g_pfPowerupData[2];
    SetValue(8, &fValue);
    return 1;
}

void APowerupData::SetValue(TINT a_iId, TFLOAT *a_pfValue)
{
    m_oTable.Add(a_iId, *a_pfValue);
}

TFLOAT APowerupData::GetValue(TINT a_iId)
{
    TUnk7F14BA28Table::Iterator it = m_oTable.FindKey(a_iId);
    return it->m_Value;
}

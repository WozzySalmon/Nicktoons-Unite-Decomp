// Unit 0x7F01C4FC-0x7F01C644: TUnk7F01C4FC, the JellyFishHarvester walk-bar
// (include/game/ALetterBoxHudElement.h).

#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ALetterBoxHudElement.h"

TUnk7F01C4FC::TUnk7F01C4FC(void *a_pUnk)
    : TUnk7F017890(a_pUnk)
{
    TUnk24 oRecord;
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk1C;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEB);
    oRecord.m_p04 = "JellyFishHarvester";
    m_p8C = pUnk->m_pUnk00;
    m_p90 = pUnk->m_pUnk04;
    SetHudRecord(oRecord);
}

TUnk7F01C4FC::~TUnk7F01C4FC()
{
}

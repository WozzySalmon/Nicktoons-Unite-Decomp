// Unit 0x7F01C4FC-0x7F01C644: AHarvesterWalkBar, the JellyFishHarvester walk-bar
// (include/game/ALetterBoxHudElement.h).

#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ALetterBoxHudElement.h"

AHarvesterWalkBar::AHarvesterWalkBar(void *a_pUnk)
    : AWalkBarHudElement(a_pUnk)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pHarvester;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = ATitleFont::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEB);
    oRecord.m_p04 = "JellyFishHarvester";
    m_p8C = pUnk->m_pUnk00;
    m_p90 = pUnk->m_pUnk04;
    SetHudRecord(oRecord);
}

AHarvesterWalkBar::~AHarvesterWalkBar()
{
}

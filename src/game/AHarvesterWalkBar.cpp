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
    oRecord.m_pPictureX = pUnk->m_pPictureX;
    oRecord.m_pPictureY = pUnk->m_pPictureY;
    oRecord.m_pTextX = pUnk->m_pTextX;
    oRecord.m_pTextY = pUnk->m_pTextY;
    oRecord.m_pShadowX = pUnk->m_pShadowX;
    oRecord.m_pShadowY = pUnk->m_pShadowY;
    oRecord.m_pFont = ATitleFont::ms_pValue;
    oRecord.m_pName = T2Locale::ms_pSingleton->GetString(0xEB);
    oRecord.m_szPicture = "JellyFishHarvester";
    m_pBarX = pUnk->m_pBarX;
    m_pBarY = pUnk->m_pBarY;
    SetHudRecord(oRecord);
}

AHarvesterWalkBar::~AHarvesterWalkBar()
{
}

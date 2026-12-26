// Unit 0x7F01C4FC-0x7F01C644: AHarvesterWalkBar, the JellyFishHarvester walk-bar
// (include/game/ALetterBoxHudElement.h).

#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/ALetterBoxHudElement.h"
#include "game/AFonts.h"
#include "game/ALocaleString.h"

AHarvesterWalkBar::AHarvesterWalkBar(void *a_pTrackedCharacter)
    : AWalkBarHudElement(a_pTrackedCharacter)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pHarvester;
    oRecord.m_iPictureX = pUnk->m_iPictureX;
    oRecord.m_iPictureY = pUnk->m_iPictureY;
    oRecord.m_iTextX = pUnk->m_iTextX;
    oRecord.m_iTextY = pUnk->m_iTextY;
    oRecord.m_iShadowX = pUnk->m_iShadowX;
    oRecord.m_iShadowY = pUnk->m_iShadowY;
    oRecord.m_pFont = g_pMediumFont;
    oRecord.m_wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_HARVESTER);
    oRecord.m_szPicture = "JellyFishHarvester";
    m_iBarX = pUnk->m_iBarX;
    m_iBarY = pUnk->m_iBarY;
    SetHudRecord(oRecord);
}

AHarvesterWalkBar::~AHarvesterWalkBar()
{
}

// Unit 0x7F01D9B8-0x7F01DBCC: ASandyHudBar, the "Sandy" boss bar (split out
// of game/ACamera.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/AGUIFader.h"
#include "game/AGUIPictureEntry.h"
#include "game/AFonts.h"
#include "game/ALocaleString.h"

ASandyHudBar::ASandyHudBar(void *a_pTrackedCharacter)
    : ABossBarHudElement(a_pTrackedCharacter)
{
    AHudRecord oRecord;
    AHudPlayerData *pUnk = AHudData::ms_pSingleton->m_pPlayers;
    oRecord.m_iPictureX = pUnk->m_iPictureX;
    oRecord.m_iPictureY = pUnk->m_iPictureY;
    oRecord.m_iTextX = pUnk->m_iTextX;
    oRecord.m_iTextY = pUnk->m_iTextY;
    oRecord.m_iShadowX = pUnk->m_iShadowX;
    oRecord.m_iShadowY = pUnk->m_iShadowY;
    oRecord.m_pFont = g_pMediumFont;
    oRecord.m_wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_SANDY);
    oRecord.m_szPicture = "Sandy";
    ::SetRecord(this, oRecord);
    ABossBarRect oRect(0, 0, 0, 0);
    oRect.m_iX = pUnk->m_iBarX;
    oRect.m_iY = pUnk->m_iBarY;
    oRect.m_iWidth = pUnk->m_iBarWidth;
    oRect.m_iHeight = pUnk->m_iShadowY;
    SetRect(this, oRect);
}

ASandyHudBar::~ASandyHudBar()
{
}

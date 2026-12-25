// Unit 0x7F01F154-0x7F01F368: AWalkerBossBar, the "Walker" boss bar (split out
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

AWalkerBossBar::AWalkerBossBar(void *a_pUnk)
    : ABossBarHudElement(a_pUnk)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pWalker;
    oRecord.m_pPictureX = pUnk->m_pWalkerPictureX;
    oRecord.m_pPictureY = pUnk->m_pWalkerPictureY;
    oRecord.m_pTextX = pUnk->m_pTextX;
    oRecord.m_pTextY = pUnk->m_pTextY;
    oRecord.m_pShadowX = pUnk->m_pShadowX;
    oRecord.m_pShadowY = pUnk->m_pShadowY;
    oRecord.m_pFont = ATitleFont::ms_pValue;
    oRecord.m_pName = T2Locale::ms_pSingleton->GetString(0xE9);
    oRecord.m_szPicture = "Walker";
    ::SetRecord(this, oRecord);
    ABossBarRect oRect(0, 0, 0, 0);
    oRect.m_iX = (TINT)pUnk->m_pBarX;
    oRect.m_iY = (TINT)pUnk->m_pBarY;
    oRect.m_iWidth = (TINT)pUnk->m_pBarWidth;
    oRect.m_iHeight = (TINT)pUnk->m_pShadowY;
    SetRect(this, oRect);
}

AWalkerBossBar::~AWalkerBossBar()
{
}

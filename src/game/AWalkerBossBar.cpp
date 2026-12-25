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
    oRecord.m_p1C = pUnk->m_pWalkerPictureX;
    oRecord.m_p20 = pUnk->m_pWalkerPictureY;
    oRecord.m_p0C = pUnk->m_pTextX;
    oRecord.m_p10 = pUnk->m_pTextY;
    oRecord.m_p14 = pUnk->m_pShadowX;
    oRecord.m_p18 = pUnk->m_pShadowY;
    oRecord.m_p08 = ATitleFont::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xE9);
    oRecord.m_p04 = "Walker";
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

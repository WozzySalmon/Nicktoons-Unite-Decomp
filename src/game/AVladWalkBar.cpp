// Unit 0x7F01F00C-0x7F01F154: AVladWalkBar, the "Vlad" boss bar (split out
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
#include "game/AVladWalkBar.h"
#include "game/AFonts.h"
#include "game/ALocaleString.h"

AVladWalkBar::AVladWalkBar(void *a_pTrackedCharacter)
    : AWalkBarHudElement(a_pTrackedCharacter)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pVlad;
    oRecord.m_iPictureX = pUnk->m_iPictureX;
    oRecord.m_iPictureY = pUnk->m_iPictureY;
    oRecord.m_iTextX = pUnk->m_iTextX;
    oRecord.m_iTextY = pUnk->m_iTextY;
    oRecord.m_iShadowX = pUnk->m_iShadowX;
    oRecord.m_iShadowY = pUnk->m_iShadowY;
    oRecord.m_pFont = g_pMediumFont;
    oRecord.m_wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_VLAD);
    oRecord.m_szPicture = "Vlad";
    m_iBarX = pUnk->m_iBarX;
    m_iBarY = pUnk->m_iBarY;
    SetHudRecord(oRecord);
}

AVladWalkBar::~AVladWalkBar()
{
}

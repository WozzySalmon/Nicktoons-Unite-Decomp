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

AVladWalkBar::AVladWalkBar(void *a_pUnk)
    : AWalkBarHudElement(a_pUnk)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pVlad;
    oRecord.m_pPictureX = pUnk->m_pPictureX;
    oRecord.m_pPictureY = pUnk->m_pPictureY;
    oRecord.m_pTextX = pUnk->m_pTextX;
    oRecord.m_pTextY = pUnk->m_pTextY;
    oRecord.m_pShadowX = pUnk->m_pShadowX;
    oRecord.m_pShadowY = pUnk->m_pShadowY;
    oRecord.m_pFont = ATitleFont::ms_pValue;
    oRecord.m_pName = T2Locale::ms_pSingleton->GetString(0xEA);
    oRecord.m_szPicture = "Vlad";
    m_pBarX = pUnk->m_pBarX;
    m_pBarY = pUnk->m_pBarY;
    SetHudRecord(oRecord);
}

AVladWalkBar::~AVladWalkBar()
{
}

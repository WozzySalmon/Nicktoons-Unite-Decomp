// Unit 0x7F01CAE0-0x7F01CC28: APlanktonWalkBar, the "Plankton" boss bar (a
// AWalkBarHudElement). Split out of game/ACamera.cpp: each of these HUD
// elements has its own "bad_alloc" block in .rodata.

#include <new>
#include "toshi/TRenderName.h"
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/AGUIFader.h"
#include "game/AGUIPictureEntry.h"
#include "game/APlanktonWalkBar.h"
#include "game/AFonts.h"
#include "game/ALocaleString.h"

APlanktonWalkBar::APlanktonWalkBar(void *a_pTrackedCharacter)
    : AWalkBarHudElement(a_pTrackedCharacter)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pPlankton;
    oRecord.m_iPictureX = pUnk->m_iPictureX;
    oRecord.m_iPictureY = pUnk->m_iPictureY;
    oRecord.m_iTextX = pUnk->m_iTextX;
    oRecord.m_iTextY = pUnk->m_iTextY;
    oRecord.m_iShadowX = pUnk->m_iShadowX;
    oRecord.m_iShadowY = pUnk->m_iShadowY;
    oRecord.m_pFont = g_pMediumFont;
    oRecord.m_wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_PLANKTON);
    oRecord.m_szPicture = "Plankton";
    m_iBarX = pUnk->m_iBarX;
    m_iBarY = pUnk->m_iBarY;
    SetHudRecord(oRecord);
}

APlanktonWalkBar::~APlanktonWalkBar()
{
}

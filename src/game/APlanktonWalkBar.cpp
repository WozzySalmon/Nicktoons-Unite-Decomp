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

APlanktonWalkBar::APlanktonWalkBar(void *a_pUnk)
    : AWalkBarHudElement(a_pUnk)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pPlankton;
    oRecord.m_p1C = pUnk->m_pPictureX;
    oRecord.m_p20 = pUnk->m_pPictureY;
    oRecord.m_p0C = pUnk->m_pTextX;
    oRecord.m_p10 = pUnk->m_pTextY;
    oRecord.m_p14 = pUnk->m_pShadowX;
    oRecord.m_p18 = pUnk->m_pShadowY;
    oRecord.m_p08 = ATitleFont::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEC);
    oRecord.m_p04 = "Plankton";
    m_p8C = pUnk->m_pBarX;
    m_p90 = pUnk->m_pBarY;
    SetHudRecord(oRecord);
}

APlanktonWalkBar::~APlanktonWalkBar()
{
}

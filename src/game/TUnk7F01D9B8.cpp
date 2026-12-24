// Unit 0x7F01D9B8-0x7F01DBCC: TUnk7F01D9B8, the "Sandy" boss bar (split out
// of game/ACamera.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F219FDC.h"
#include "game/AGUIPictureEntry.h"

TUnk7F01D9B8::TUnk7F01D9B8(void *a_pUnk)
    : ABossBarHudElement(a_pUnk)
{
    TUnk24 oRecord;
    TUnk8019565C20 *pUnk = AHudData::ms_pSingleton->m_pUnk20;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xE8);
    oRecord.m_p04 = "Sandy";
    ::SetRecord(this, oRecord);
    TUnk7F016E88Rect oRect(0, 0, 0, 0);
    oRect.m_iX = (TINT)pUnk->m_pUnk00;
    oRect.m_iY = (TINT)pUnk->m_pUnk04;
    oRect.m_iWidth = (TINT)pUnk->m_pUnk18;
    oRect.m_iHeight = (TINT)pUnk->m_pUnk14;
    SetRect(this, oRect);
}

TUnk7F01D9B8::~TUnk7F01D9B8()
{
}

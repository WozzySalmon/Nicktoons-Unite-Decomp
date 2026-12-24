// Unit 0x7F01F00C-0x7F01F154: TUnk7F01F00C, the "Vlad" boss bar (split out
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

TUnk7F01F00C::TUnk7F01F00C(void *a_pUnk)
    : AWalkBarHudElement(a_pUnk)
{
    TUnk24 oRecord;
    TUnk8019565C00 *pUnk = AHudData::ms_pSingleton->m_pUnk08;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEA);
    oRecord.m_p04 = "Vlad";
    m_p8C = pUnk->m_pUnk00;
    m_p90 = pUnk->m_pUnk04;
    SetHudRecord(oRecord);
}

TUnk7F01F00C::~TUnk7F01F00C()
{
}

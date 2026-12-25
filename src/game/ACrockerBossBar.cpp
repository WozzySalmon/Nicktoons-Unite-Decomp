// Unit 0x7F01B184-0x7F01B398: ACrockerBossBar, a HUD element
// (include/game/AFloatHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "toshi/T2Locale.h"
#include "game/AHudShownState.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUITextBox.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "game/ASubquestItemManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "game/ACalamitous.h"
#include "game/AFreeCamera.h"

ACrockerBossBar::ACrockerBossBar(ANTWorldEntity *a_pOwner)
    : ABossBarHudElement(a_pOwner)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pCrocker;
    oRecord.m_pPictureX = pUnk->m_pPictureX;
    oRecord.m_pPictureY = pUnk->m_pPictureY;
    oRecord.m_pTextX = pUnk->m_pTextX;
    oRecord.m_pTextY = pUnk->m_pTextY;
    oRecord.m_pShadowX = pUnk->m_pShadowX;
    oRecord.m_pShadowY = pUnk->m_pShadowY;
    oRecord.m_pFont = ATitleFont::ms_pValue;
    oRecord.m_pName = T2Locale::ms_pSingleton->GetString(0xED);
    oRecord.m_szPicture = "Crocker";
    ::SetRecord(this, oRecord);
    ABossBarRect oRect(0, 0, 0, 0);
    oRect.m_iX = (TINT)pUnk->m_pBarX;
    oRect.m_iY = (TINT)pUnk->m_pBarY;
    oRect.m_iWidth = (TINT)pUnk->m_pBarWidth;
    oRect.m_iHeight = (TINT)pUnk->m_pShadowY;
    SetRect(this, oRect);
}

ACrockerBossBar::~ACrockerBossBar()
{
}

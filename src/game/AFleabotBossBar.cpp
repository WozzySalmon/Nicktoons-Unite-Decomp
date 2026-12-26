// Unit 0x7F01B398-0x7F01B5AC: AFleabotBossBar, a HUD element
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
#include "game/ALocaleString.h"

AFleabotBossBar::AFleabotBossBar(ANTWorldEntity *a_pOwner)
    : ABossBarHudElement(a_pOwner)
{
    AHudRecord oRecord;
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pFleabot;
    oRecord.m_iPictureX = pUnk->m_iPictureX;
    oRecord.m_iPictureY = pUnk->m_iPictureY;
    oRecord.m_iTextX = pUnk->m_iTextX;
    oRecord.m_iTextY = pUnk->m_iTextY;
    oRecord.m_iShadowX = pUnk->m_iShadowX;
    oRecord.m_iShadowY = pUnk->m_iShadowY;
    oRecord.m_pFont = g_pMediumFont;
    oRecord.m_wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_FLEABOT);
    oRecord.m_szPicture = "FleeBot";
    ::SetRecord(this, oRecord);
    ABossBarRect oRect(0, 0, 0, 0);
    oRect.m_iX = pUnk->m_iBarX;
    oRect.m_iY = pUnk->m_iBarY;
    oRect.m_iWidth = pUnk->m_iBarWidth;
    oRect.m_iHeight = pUnk->m_iShadowY;
    SetRect(this, oRect);
}

AFleabotBossBar::~AFleabotBossBar()
{
}

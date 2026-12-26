// Unit 0x7F019BD4-0x7F01A1A0: ACalamitousWalkBar, a HUD element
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

ACalamitousWalkBar::ACalamitousWalkBar(void *a_pTrackedCharacter)
    : AWalkBarHudElement(a_pTrackedCharacter)
{
    m_iWheelState = 1;
    m_iShownWheelState = 1;
    m_iShownCharacter = -1;

    // The record is passed on before its members are set, so OnAttach makes
    // nothing: the loops below make the four pictures and texts.
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pCalamitous;
    AHudRecord oRecord;
    oRecord.m_iPictureX = 0;
    oRecord.m_iPictureY = 0;
    oRecord.m_szPicture = TNULL;
    oRecord.m_iTextX = 0;
    oRecord.m_iTextY = 0;
    oRecord.m_iShadowX = 0;
    oRecord.m_iShadowY = 0;
    oRecord.m_pFont = TNULL;
    oRecord.m_wszText = TNULL;
    m_iBarX = pBlock->m_iBarX;
    m_iBarY = pBlock->m_iBarY;
    SetHudRecord(oRecord);
    oRecord.m_iTextX = pBlock->m_iTextX;
    oRecord.m_iTextY = pBlock->m_iTextY;
    oRecord.m_iShadowX = oRecord.m_iShadowY = pBlock->m_iShadowY;
    oRecord.m_pFont = g_pMediumFont;
    oRecord.m_wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_CALAMITOUS);

    AHudBarData *pCrocker = AHudData::ms_pSingleton->m_pCrocker;
    AHudBarData *pVlad = AHudData::ms_pSingleton->m_pVlad;
    AHudBarData *pPlankton = AHudData::ms_pSingleton->m_pPlankton;
    for (TINT i = 0; i <= 3; i++) {
        const TCHAR *szName = TNULL;
        TINT iX = 0;
        TINT iY = 0;
        switch (i) {
        case 0:
            szName = "Vlad";
            iX = pBlock->m_iPictureX;
            iY = pVlad->m_iPictureY;
            break;
        case 1:
            szName = "Calamidus";
            iX = pBlock->m_iPictureX;
            iY = pBlock->m_iPictureY;
            break;
        case 2:
            szName = "Crocker";
            iX = pBlock->m_iPictureX;
            iY = pCrocker->m_iPictureY;
            break;
        case 3:
            szName = "Plankton";
            iX = pBlock->m_iPictureX;
            iY = pPlankton->m_iPictureY;
            break;
        }
        if (szName)
            AddPicture(szName, iX, iY);
    }

    T2GUIFont *pFont = g_pMediumFont;
    TINT iTextX = pBlock->m_iTextX - (TINT)pFont->GetTextWidth(T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_CALAMITOUS), 1.0f);
    for (TINT j = 0; j <= 3; j++) {
        const TWCHAR *wszText = TNULL;
        T2GUIFont *pTextFont = TNULL;
        TINT iX = 0;
        TINT iY = 0;
        TINT iShadowX = 0;
        TINT iShadowY = 0;
        switch (j) {
        case 0:
            wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_VLAD);
            pTextFont = g_pMediumFont;
            iX = iTextX;
            iY = pBlock->m_iTextY;
            iShadowX = pBlock->m_iShadowX;
            iShadowY = pBlock->m_iShadowY;
            break;
        case 1:
            wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_CALAMITOUS);
            pTextFont = g_pMediumFont;
            iX = iTextX;
            iY = pBlock->m_iTextY;
            iShadowX = pBlock->m_iShadowX;
            iShadowY = pBlock->m_iShadowY;
            break;
        case 2:
            wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_CROCKER);
            pTextFont = g_pMediumFont;
            iX = iTextX;
            iY = pBlock->m_iTextY;
            iShadowX = pBlock->m_iShadowX;
            iShadowY = pBlock->m_iShadowY;
            break;
        case 3:
            wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::INGAME_PLANKTON);
            pTextFont = g_pMediumFont;
            iX = iTextX;
            iY = pBlock->m_iTextY;
            iShadowX = pBlock->m_iShadowX;
            iShadowY = pBlock->m_iShadowY;
            break;
        }
        if (wszText)
            AddText(wszText, pTextFont, iX, iY, iShadowX, iShadowY);
    }
}

ACalamitousWalkBar::~ACalamitousWalkBar()
{
}

void ACalamitousWalkBar::SetFrame(TINT a_iIndex)
{
    if (a_iIndex == -1)
        return;
    if (a_iIndex >= -1) {
        if (a_iIndex < 4) {
            SetPicture(a_iIndex);
            SetText(a_iIndex);
        }
    }
}

void ACalamitousWalkBar::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fSpeed = 6.0f;
    TFLOAT fMinSpeed = 1.5f;
    TFLOAT fSpeedUpTime = 1.0f;
    TFLOAT fSlowDownTime = 2.5f;
    if (m_iWheelState != m_iShownWheelState) {
        // The empty case 1 gives the original's compare order.
        switch (m_iWheelState) {
        case 1:
            break;
        case 2:
            m_fWheelPosition = (TFLOAT)m_iShownCharacter;
            m_fWheelSpeed = 0.0f;
            m_fUnkCC = 0.0f;
            break;
        case 3:
            m_fUnkCC = 0.0f;
            break;
        }
        m_iShownWheelState = m_iWheelState;
    }

    // Calamitous's current character (m_pUnk88 is his ANTCharEntity part):
    // this element's pictures have characters 1 and 3 the other way round.
    TINT iCharacter;
    switch (((ACalamitous *)((TUINT8 *)m_pTrackedCharacter - 0x10))->m_iCharacter) {
    case 3:
        iCharacter = 1;
        break;
    case 1:
        iCharacter = 3;
        break;
    case 0:
        iCharacter = 0;
        break;
    case 2:
        iCharacter = 2;
        break;
    default:
        iCharacter = -1;
        break;
    }

    switch (m_iWheelState) {
    case 1:
        m_iShownCharacter = iCharacter;
        break;
    case 2:
        m_fWheelSpeed += a_fDeltaTime * fSpeed / fSpeedUpTime;
        if (m_fWheelSpeed > fSpeed)
            m_fWheelSpeed = fSpeed;
        UpdateFrame(a_fDeltaTime);
        break;
    case 3:
        m_fWheelSpeed -= a_fDeltaTime * fSpeed / fSlowDownTime;
        if (m_fWheelSpeed < fMinSpeed)
            m_fWheelSpeed = fMinSpeed;
        UpdateFrame(a_fDeltaTime);
        if (m_fWheelSpeed == fMinSpeed && m_iShownCharacter == iCharacter)
            m_iWheelState = 1;
        break;
    }
    SetFrame(m_iShownCharacter);
    AWalkBarHudElement::Update(a_fDeltaTime);
}

void ACalamitousWalkBar::StartWheelSpin()
{
    if (m_iWheelState == 1)
        m_iWheelState = 2;
}

void ACalamitousWalkBar::StopWheelSpin()
{
    if (m_iWheelState == 2)
        m_iWheelState = 3;
}

void ACalamitousWalkBar::UpdateFrame(TFLOAT a_fDeltaTime)
{
    m_fWheelPosition += m_fWheelSpeed * a_fDeltaTime;
    if (m_fWheelPosition >= 4.0f) {
        do {
            m_fWheelPosition -= 4.0f;
        } while (m_fWheelPosition >= 4.0f);
    }
    m_iShownCharacter = (TINT)m_fWheelPosition;
}

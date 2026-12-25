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

ACalamitousWalkBar::ACalamitousWalkBar(void *a_pUnk)
    : AWalkBarHudElement(a_pUnk)
{
    m_iWheelState = 1;
    m_iShownWheelState = 1;
    m_iShownCharacter = -1;

    // The record is passed on before its members are set, so OnAttach makes
    // nothing: the loops below make the four pictures and texts.
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pCalamitous;
    AHudRecord oRecord;
    oRecord.m_pPictureX = TNULL;
    oRecord.m_pPictureY = TNULL;
    oRecord.m_szPicture = TNULL;
    oRecord.m_pTextX = TNULL;
    oRecord.m_pTextY = TNULL;
    oRecord.m_pShadowX = TNULL;
    oRecord.m_pShadowY = TNULL;
    oRecord.m_pFont = TNULL;
    oRecord.m_pName = TNULL;
    m_pBarX = pBlock->m_pBarX;
    m_pBarY = pBlock->m_pBarY;
    SetHudRecord(oRecord);
    oRecord.m_pTextX = pBlock->m_pTextX;
    oRecord.m_pTextY = pBlock->m_pTextY;
    oRecord.m_pShadowX = oRecord.m_pShadowY = pBlock->m_pShadowY;
    oRecord.m_pFont = ATitleFont::ms_pValue;
    oRecord.m_pName = T2Locale::ms_pSingleton->GetString(0xEF);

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
            iX = (TINT)pBlock->m_pPictureX;
            iY = (TINT)pVlad->m_pPictureY;
            break;
        case 1:
            szName = "Calamidus";
            iX = (TINT)pBlock->m_pPictureX;
            iY = (TINT)pBlock->m_pPictureY;
            break;
        case 2:
            szName = "Crocker";
            iX = (TINT)pBlock->m_pPictureX;
            iY = (TINT)pCrocker->m_pPictureY;
            break;
        case 3:
            szName = "Plankton";
            iX = (TINT)pBlock->m_pPictureX;
            iY = (TINT)pPlankton->m_pPictureY;
            break;
        }
        if (szName)
            AddPicture(szName, iX, iY);
    }

    T2GUIFont *pFont = (T2GUIFont *)ATitleFont::ms_pValue;
    TINT iTextX = (TINT)pBlock->m_pTextX - (TINT)pFont->GetTextWidth(T2Locale::ms_pSingleton->GetString(0xEF), 1.0f);
    for (TINT j = 0; j <= 3; j++) {
        const TWCHAR *wszText = TNULL;
        T2GUIFont *pTextFont = TNULL;
        TINT iX = 0;
        TINT iY = 0;
        TINT iShadowX = 0;
        TINT iShadowY = 0;
        switch (j) {
        case 0:
            wszText = T2Locale::ms_pSingleton->GetString(0xEA);
            pTextFont = (T2GUIFont *)ATitleFont::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pTextY;
            iShadowX = (TINT)pBlock->m_pShadowX;
            iShadowY = (TINT)pBlock->m_pShadowY;
            break;
        case 1:
            wszText = T2Locale::ms_pSingleton->GetString(0xEF);
            pTextFont = (T2GUIFont *)ATitleFont::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pTextY;
            iShadowX = (TINT)pBlock->m_pShadowX;
            iShadowY = (TINT)pBlock->m_pShadowY;
            break;
        case 2:
            wszText = T2Locale::ms_pSingleton->GetString(0xED);
            pTextFont = (T2GUIFont *)ATitleFont::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pTextY;
            iShadowX = (TINT)pBlock->m_pShadowX;
            iShadowY = (TINT)pBlock->m_pShadowY;
            break;
        case 3:
            wszText = T2Locale::ms_pSingleton->GetString(0xEC);
            pTextFont = (T2GUIFont *)ATitleFont::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pTextY;
            iShadowX = (TINT)pBlock->m_pShadowX;
            iShadowY = (TINT)pBlock->m_pShadowY;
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

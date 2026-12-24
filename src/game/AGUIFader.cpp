// Unit 0x7F20DA24-0x7F20E260: AGUIFader.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"
#include "game/AHudIcon.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AHudHealthIcon.h"
#include "game/AHudLivesCounter.h"
#include "game/AHudCharacterIcon.h"
#include "game/AHudPlayerIcon.h"
#include "game/AHudEnergyIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/ACharacterHud.h"
#include "game/AHudCountIcon.h"
#include "game/AButtonHint.h"
#include "game/AButtonHintRow.h"
#include "game/AHudPlayerIconRow.h"
#include "game/ARandom.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponManager.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/T2GUIPolygon.h"
#include "game/AMessageBoxHudElement.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/AMenuFont.h"
#include "toshi/T2Locale.h"
#include "game/AInGameHud.h"
#include "game/APlayerEntity.h"
#include "game/ATokenManager.h"
#include "game/AGUIQuestionBox.h"
#include "game/ALivesManager.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

AGUIFader::AGUIFader()
{
    m_iColourRunning = 0;
    m_iColourLoops = 0;
    m_fColourSpeed = 1.0f;
    m_uiColourNow = 0xFF;
    m_uiBaseColour = 0xFF;
    m_uiUnk60 = -1;
    m_fUnk64 = 0.0f;
    m_fUnk68 = 0.0f;
    m_iUnk6C = 0;
    m_iFadesAlpha = 0;
    m_fUnk74 = 0.0f;
    m_iAlphaRunning = 0;
    m_fUnk7C = 0.0f;
    m_fAlphaSpeed = 1.0f;
    m_fUnk84 = 0.0f;
    m_iFadesDown = 1;
    m_fUnk8C = 1.0f;
    m_iUnk90 = 1;
    m_iPulsing = 0;
    m_iUnk98 = 0;
    m_fUnk9C = 1.0f;
    m_fUnkA0 = 1.0f;
    m_fUnkA4 = 1.0f;
    m_fUnkA8 = 0.0f;
    m_fUnkAC = 1.0f;
    m_pOwner = TNULL;
}

AGUIFader::~AGUIFader()
{
}

void AGUIFader::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIElement::Tick(a_fDeltaTime);
    if (m_iColourRunning == 1) {
        if (m_iUnk6C == 1) {
            if (m_fUnk64 < m_fUnk68)
                m_fUnk64 += a_fDeltaTime;
            else
                m_iUnk6C = 0;
        } else {
            UpdateColourAnimation(a_fDeltaTime);
        }
    }
    if (m_fUnk7C < 0.0f || (m_fUnk7C -= a_fDeltaTime, (m_fUnk7C < 0.0f))) {
        if (m_iAlphaRunning == 1)
            UpdateAlphaAnimation(a_fDeltaTime);
    }
    if (m_iPulsing == 1)
        UpdatePulse(a_fDeltaTime);
}

void AGUIFader::StartColourAnimation(TINT a_iActive, TINT a_iLoop)
{
    TINT iLoop = 0;
    m_iColourRunning = a_iActive;
    m_uiColourNow = m_uiBaseColour;
    if (a_iLoop != 0 && a_iActive != 0)
        iLoop = 1;
    m_iColourLoops = iLoop;
    if (a_iActive == 0) {
        m_iUnk6C = a_iActive;
        OnColourAnimationEnd();
    }
}

void AGUIFader::StartColourAnimationFrom(TINT a_iActive, TUINT32 a_uiColour, TINT a_iLoop)
{
    m_uiColourNow = a_uiColour;
    TINT iLoop = 0;
    m_iColourRunning = a_iActive;
    if (a_iLoop != 0 && a_iActive != 0)
        iLoop = 1;
    m_iColourLoops = iLoop;
    if (a_iActive == 0) {
        m_iUnk6C = a_iActive;
        OnColourAnimationEnd();
    }
}

static inline void StartColourDelay(AGUIFader *pThis, TINT iSame)
{
    pThis->m_iUnk6C = iSame;
    pThis->m_uiColourNow = pThis->m_uiUnk60;
    pThis->m_fUnk64 = 0.0f;
}

void AGUIFader::UpdateColourAnimation(TFLOAT a_fDeltaTime)
{
    TUINT32 uiColour;
    TINT iDone = BlendColour(GetBaseColour(), m_uiColourNow, &uiColour, m_iFadesAlpha, a_fDeltaTime * m_fColourSpeed);
    SetBaseColour(uiColour);
    if (iDone == 1) {
        if (IsSameColour(m_uiUnk60, m_uiColourNow, m_iFadesAlpha) != 1) {
            TINT iSame = IsSameColour(uiColour, m_uiColourNow, m_iFadesAlpha);
            if (iSame == 1) {
                StartColourDelay(this, iSame);
                return;
            }
        }
        if (m_iColourLoops == 0) {
            m_iColourRunning = m_iColourLoops;
            OnColourAnimationEnd();
        }
        m_uiColourNow = m_uiBaseColour;
    }
}

void AGUIFader::SetBaseColour(TUINT32 a_uiColour)
{
    m_iColour = a_uiColour;
}

void AGUIFader::OnColourAnimationEnd()
{
    if (m_pOwner)
        m_pOwner->OnColourAnimationEnd();
}

void AGUIFader::SetAlphaAnimation(TINT a_iRunning, TINT a_iInstant, TINT a_iDown)
{
    m_iAlphaRunning = a_iRunning;
    m_iFadesDown = a_iDown;
    if (a_iInstant == 0) {
        m_fUnk7C = m_fUnk84;
        return;
    }
    m_fUnk7C = 0.0f;
}

void AGUIFader::StartFade()
{
    SetAnimatedAlpha(1.0f);
}

void AGUIFader::UpdateAlphaAnimation(TFLOAT a_fDeltaTime)
{
    TINT iRunning = 0;
    TFLOAT fAlpha = 0.0f;
    if (m_iFadesDown == 1)
        fAlpha = GetAnimatedAlpha() - a_fDeltaTime * m_fAlphaSpeed;
    else
        fAlpha = a_fDeltaTime * m_fAlphaSpeed + GetAnimatedAlpha();
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (m_iFadesDown == 1) {
        if (fAlpha >= m_fUnk74) {
            SetAnimatedAlpha(fAlpha);
            if (fAlpha >= m_fUnk74 && fAlpha != 0.0f)
                iRunning = 1;
        }
    } else if (fAlpha <= m_fUnk74) {
        SetAnimatedAlpha(fAlpha);
        if (fAlpha <= m_fUnk74 && fAlpha != 1.0f)
            iRunning = 1;
    }
    m_iAlphaRunning = iRunning;
}

void AGUIFader::SetAnimatedAlpha(TFLOAT a_fAlpha)
{
    SetAlpha(a_fAlpha);
}

TFLOAT AGUIFader::GetAnimatedAlpha()
{
    return GetAlpha();
}

void AGUIFader::UpdatePulse(TFLOAT a_fDeltaTime)
{
    if (m_iUnk90 == 1)
        m_fUnk8C = a_fDeltaTime * m_fUnkA0 + m_fUnk8C;
    else
        m_fUnk8C = m_fUnk8C - a_fDeltaTime * m_fUnkA0;
    if (m_iUnk98 == 1 && m_iUnk90 == 0 && m_fUnk8C <= m_fUnk9C) {
        StopPulse();
        return;
    }
    if (m_fUnk8C > m_fUnkA4)
        m_iUnk90 = 0;
    if (m_fUnk8C < m_fUnkA8)
        m_iUnk90 = 1;
    TMath::Clip(m_fUnk8C, m_fUnkA8, m_fUnkA4);
    SetPulseScale(m_fUnk8C);
}

void AGUIFader::StopPulse()
{
    m_iPulsing = 0;
    m_iUnk90 = 1;
    m_fUnk8C = m_fUnkAC;
    SetPulseScale(m_fUnkAC);
}

void AGUIFader::SetPulseScale(TFLOAT a_fScale)
{
    TFLOAT *pfTransform = &m_oTransform.m_aVectors[0].x;
    TFLOAT fX = pfTransform[4];
    TFLOAT fY = pfTransform[5];
    m_oTransform.m_aVectors[0].x = 1.0f;
    pfTransform[1] = 0.0f;
    m_oTransform.m_aVectors[1].y = 1.0f;
    m_oTransform.m_aVectors[1].x = 0.0f;
    m_oTransform.m_aVectors[2].x = 0.0f;
    m_oTransform.m_aVectors[2].y = 0.0f;
    pfTransform[4] = fX;
    pfTransform[5] = fY;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = a_fScale;
    oScale.m_aVectors[0].y = 0.0f;
    oScale.m_aVectors[1].x = 0.0f;
    oScale.m_aVectors[1].y = a_fScale;
    oScale.m_aVectors[2].x = 0.0f;
    oScale.m_aVectors[2].y = 0.0f;
    ((T2GUITransform *)pfTransform)->PreMultiply(oScale);
}

void AGUIFader::SetPulseLimits(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC)
{
    m_fUnk9C = a_fA;
    m_fUnkA8 = a_fB;
    m_fUnkA4 = a_fC;
}

void AGUIFader::SetPulsing(TINT a_iUnk)
{
    m_iPulsing = a_iUnk;
    if (a_iUnk == 0)
        StopPulse();
}

TUINT32 AGUIFader::GetBaseColour()
{
    return GetBaseColour();
}

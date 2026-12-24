// Unit 0x7F20DA24-0x7F20E260: TUnk7F20DA24.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/T2GUIPolygon.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F21A4EC.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

TUnk7F20DA24::TUnk7F20DA24()
{
    m_iUnk4C = 0;
    m_iUnk50 = 0;
    m_fUnk54 = 1.0f;
    m_uiUnk58 = 0xFF;
    m_uiUnk5C = 0xFF;
    m_uiUnk60 = -1;
    m_fUnk64 = 0.0f;
    m_fUnk68 = 0.0f;
    m_iUnk6C = 0;
    m_iUnk70 = 0;
    m_fUnk74 = 0.0f;
    m_iUnk78 = 0;
    m_fUnk7C = 0.0f;
    m_fUnk80 = 1.0f;
    m_fUnk84 = 0.0f;
    m_iUnk88 = 1;
    m_fUnk8C = 1.0f;
    m_iUnk90 = 1;
    m_iUnk94 = 0;
    m_iUnk98 = 0;
    m_fUnk9C = 1.0f;
    m_fUnkA0 = 1.0f;
    m_fUnkA4 = 1.0f;
    m_fUnkA8 = 0.0f;
    m_fUnkAC = 1.0f;
    m_pUnkB0 = TNULL;
}

TUnk7F20DA24::~TUnk7F20DA24()
{
}

void TUnk7F20DA24::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIElement::Tick(a_fDeltaTime);
    if (m_iUnk4C == 1) {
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
        if (m_iUnk78 == 1)
            UpdateAlphaAnimation(a_fDeltaTime);
    }
    if (m_iUnk94 == 1)
        UpdatePulse(a_fDeltaTime);
}

void TUnk7F20DA24::StartColourAnimation(TINT a_iActive, TINT a_iLoop)
{
    TINT iLoop = 0;
    m_iUnk4C = a_iActive;
    m_uiUnk58 = m_uiUnk5C;
    if (a_iLoop != 0 && a_iActive != 0)
        iLoop = 1;
    m_iUnk50 = iLoop;
    if (a_iActive == 0) {
        m_iUnk6C = a_iActive;
        OnColourAnimationEnd();
    }
}

void TUnk7F20DA24::StartColourAnimationFrom(TINT a_iActive, TUINT32 a_uiColour, TINT a_iLoop)
{
    m_uiUnk58 = a_uiColour;
    TINT iLoop = 0;
    m_iUnk4C = a_iActive;
    if (a_iLoop != 0 && a_iActive != 0)
        iLoop = 1;
    m_iUnk50 = iLoop;
    if (a_iActive == 0) {
        m_iUnk6C = a_iActive;
        OnColourAnimationEnd();
    }
}

static inline void StartColourDelay(TUnk7F20DA24 *pThis, TINT iSame)
{
    pThis->m_iUnk6C = iSame;
    pThis->m_uiUnk58 = pThis->m_uiUnk60;
    pThis->m_fUnk64 = 0.0f;
}

void TUnk7F20DA24::UpdateColourAnimation(TFLOAT a_fDeltaTime)
{
    TUINT32 uiColour;
    TINT iDone = BlendColour(GetBaseColour(), m_uiUnk58, &uiColour, m_iUnk70, a_fDeltaTime * m_fUnk54);
    SetBaseColour(uiColour);
    if (iDone == 1) {
        if (IsSameColour(m_uiUnk60, m_uiUnk58, m_iUnk70) != 1) {
            TINT iSame = IsSameColour(uiColour, m_uiUnk58, m_iUnk70);
            if (iSame == 1) {
                StartColourDelay(this, iSame);
                return;
            }
        }
        if (m_iUnk50 == 0) {
            m_iUnk4C = m_iUnk50;
            OnColourAnimationEnd();
        }
        m_uiUnk58 = m_uiUnk5C;
    }
}

void TUnk7F20DA24::SetBaseColour(TUINT32 a_uiColour)
{
    m_iUnk3C = a_uiColour;
}

void TUnk7F20DA24::OnColourAnimationEnd()
{
    if (m_pUnkB0)
        m_pUnkB0->OnColourAnimationEnd();
}

void TUnk7F20DA24::SetAlphaAnimation(TINT a_iRunning, TINT a_iInstant, TINT a_iDown)
{
    m_iUnk78 = a_iRunning;
    m_iUnk88 = a_iDown;
    if (a_iInstant == 0) {
        m_fUnk7C = m_fUnk84;
        return;
    }
    m_fUnk7C = 0.0f;
}

void TUnk7F20DA24::StartFade()
{
    SetAnimatedAlpha(1.0f);
}

void TUnk7F20DA24::UpdateAlphaAnimation(TFLOAT a_fDeltaTime)
{
    TINT iRunning = 0;
    TFLOAT fAlpha = 0.0f;
    if (m_iUnk88 == 1)
        fAlpha = GetAnimatedAlpha() - a_fDeltaTime * m_fUnk80;
    else
        fAlpha = a_fDeltaTime * m_fUnk80 + GetAnimatedAlpha();
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (m_iUnk88 == 1) {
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
    m_iUnk78 = iRunning;
}

void TUnk7F20DA24::SetAnimatedAlpha(TFLOAT a_fAlpha)
{
    SetAlpha(a_fAlpha);
}

TFLOAT TUnk7F20DA24::GetAnimatedAlpha()
{
    return GetAlpha();
}

void TUnk7F20DA24::UpdatePulse(TFLOAT a_fDeltaTime)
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

void TUnk7F20DA24::StopPulse()
{
    m_iUnk94 = 0;
    m_iUnk90 = 1;
    m_fUnk8C = m_fUnkAC;
    SetPulseScale(m_fUnkAC);
}

void TUnk7F20DA24::SetPulseScale(TFLOAT a_fScale)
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

void TUnk7F20DA24::SetPulseLimits(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC)
{
    m_fUnk9C = a_fA;
    m_fUnkA8 = a_fB;
    m_fUnkA4 = a_fC;
}

void TUnk7F20DA24::SetPulsing(TINT a_iUnk)
{
    m_iUnk94 = a_iUnk;
    if (a_iUnk == 0)
        StopPulse();
}

TUINT32 TUnk7F20DA24::GetBaseColour()
{
    return GetBaseColour();
}

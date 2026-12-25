// Unit 0x7F01D5E0-0x7F01D9B8: ALivesHudElement, the listener and one-element
// HUD element (split out of game/ACamera.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/AGUIFader.h"
#include "game/AGUIPictureEntry.h"
#include "game/ALivesHudElement.h"
#include "game/AHudLivesCounter.h"
#include "game/AInGameHud.h"

// A colour from its channels, as 0xRRGGBBAA (see game/AWeaponUpgradeList.cpp).
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

ALivesHudElement::ALivesHudElement(TVector2 a_vPosition, TFLOAT a_fWidth, TFLOAT a_fHeight)
    : AHudElement(2), m_pElement(TNULL)
{
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pBars;
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pRoot;
    AHudLivesCounter *pElement = new AHudLivesCounter();
    m_pElement = pElement;
    pElement->m_iAnchor = 0;
    pElement->m_iPivot = 0;
    pRoot->AddChildTail(m_pElement);
    m_pElement->m_uiFlags &= ~1;
    m_pElement->SetDimensions(a_fWidth, a_fHeight);
    m_pElement->m_oTransform.Scale(pUnk->m_fLivesHudScale, AHudData::ms_pSingleton->m_pBars->m_fLivesHudScale);
    m_pElement->SetTextColour(MakeColour((TINT)(pUnk->m_fLivesTextRed * 255.0f), (TINT)(pUnk->m_fLivesTextGreen * 255.0f),
                                       (TINT)(pUnk->m_fLivesTextBlue * 255.0f), 0xFF));
    m_pElement->m_oTransform.SetTranslation(a_vPosition.x, a_vPosition.y);
}

ALivesHudElement::~ALivesHudElement()
{
}

TBOOL ALivesHudElement::OnAttach()
{
    return TTRUE;
}

void ALivesHudElement::OnDetach()
{
    if (m_pElement != TNULL) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
        m_pElement = TNULL;
    }
}

TBOOL ALivesHudElement::Show()
{
    m_oListener.Connect(&AGUISystem::ms_pSingleton->m_pScreen->m_oScreenPaintEmitter, this, (TGenericListener::t_Callback)&ALivesHudElement::DrawCallback, 0);
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ALivesHudElement::Hide()
{
    m_oListener.Disconnect();
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void ALivesHudElement::DrawCallback()
{
    Draw();
}

TBOOL ALivesHudElement::Draw()
{
    return TTRUE;
}

void ALivesHudElement::Update(TFLOAT)
{
}

void ALivesHudElement::StartFades()
{
    if (m_pElement != TNULL)
        m_pElement->StartFades();
}

void ALivesHudElement::SetFadesRunning(TINT a_iFlag)
{
    if (m_pElement != TNULL)
        m_pElement->SetFadesRunning(a_iFlag);
}

void ALivesHudElement::SetTargetAlphas(TFLOAT a_fValue)
{
    if (m_pElement != TNULL)
        m_pElement->SetTargetAlpha(a_fValue);
}

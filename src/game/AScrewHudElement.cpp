// Unit 0x7F01CC28-0x7F01D234: AScrewHudElement, the "ScrewBit"/"WireBit" HUD
// element (split out of game/ACamera.cpp).

#include <new>
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/AGUIFader.h"
#include "game/AGUIPictureEntry.h"
#include "game/AScrewHudElement.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AInGameHud.h"

AScrewHudElement::AScrewHudElement()
    : AHudElement(2)
{
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pBars;
    for (TINT i = 0; i < 6; i++) {
        m_apScrews[i] = new AGUIMaterialPicture("ScrewBit");
        m_apScrews[i]->m_uiFlags &= ~1;
    }
    m_pWire = new AGUIMaterialPicture("WireBit");
    m_apScrews[0]->m_oTransform.SetTranslation(pUnk->m_fScrew0X, pUnk->m_fScrew0Y);
    m_apScrews[1]->m_oTransform.SetTranslation(pUnk->m_fScrew1X, pUnk->m_fScrew1Y);
    m_apScrews[2]->m_oTransform.SetTranslation(pUnk->m_fScrew2X, pUnk->m_fScrew2Y);
    m_apScrews[3]->m_oTransform.SetTranslation(pUnk->m_fScrew3X, pUnk->m_fScrew3Y);
    m_apScrews[4]->m_oTransform.SetTranslation(pUnk->m_fScrew4X, pUnk->m_fScrew4Y);
    m_apScrews[5]->m_oTransform.SetTranslation(pUnk->m_fScrew5X, pUnk->m_fScrew5Y);
    m_pWire->m_oTransform.SetTranslation(pUnk->m_fWireX, pUnk->m_fWireY);
    AttachElements();
    AttachText();
}

AScrewHudElement::~AScrewHudElement()
{
}

TBOOL AScrewHudElement::OnAttach()
{
    return TTRUE;
}

void AScrewHudElement::OnDetach()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apScrews[i] != TNULL) {
            m_apScrews[i]->RemoveFromParent();
            delete m_apScrews[i];
            m_apScrews[i] = TNULL;
        }
    }
    if (m_pWire != TNULL) {
        m_pWire->RemoveFromParent();
        delete m_pWire;
        m_pWire = TNULL;
    }
}

TBOOL AScrewHudElement::Show()
{
    m_oListener.Connect(&AGUISystem::ms_pSingleton->m_pScreen->m_oScreenPaintEmitter, this, (TGenericListener::t_Callback)&AScrewHudElement::DrawCallback, 0);
    for (TINT i = 0; i < 6; i++)
        m_apScrews[i]->m_uiFlags |= 1;
    m_pWire->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void AScrewHudElement::AttachElements()
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pRoot;
    for (TINT i = 0; i < 6; i++) {
        m_apScrews[i]->RemoveFromParent();
        pRoot->AddChildTail(m_apScrews[i]);
    }
}

void AScrewHudElement::AttachText()
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pRoot;
    m_pWire->RemoveFromParent();
    pRoot->AddChildTail(m_pWire);
}

void AScrewHudElement::Hide()
{
    m_oListener.Disconnect();
    for (TINT i = 0; i < 6; i++)
        m_apScrews[i]->m_uiFlags &= ~1;
    m_pWire->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void AScrewHudElement::DrawCallback()
{
    Draw();
}

TBOOL AScrewHudElement::Draw()
{
    return TTRUE;
}

void AScrewHudElement::Update(TFLOAT)
{
}

void AScrewHudElement::StartFades()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apScrews[i] != TNULL)
            m_apScrews[i]->StartFade();
    }
    if (m_pWire != TNULL)
        m_pWire->StartFade();
}

void AScrewHudElement::SetFadesRunning(TINT a_iRunning)
{
    // The elements are TUnk7F20DA24s (slot 14: the alpha animation).
    for (TINT i = 0; i < 6; i++) {
        if (m_apScrews[i] != TNULL)
            m_apScrews[i]->SetAlphaAnimation(a_iRunning, 0, 1);
    }
    if (m_pWire != TNULL)
        m_pWire->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AScrewHudElement::SetTargetAlphas(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apScrews[i] != TNULL)
            m_apScrews[i]->m_fTargetAlpha = a_fAlpha;
    }
    if (m_pWire != TNULL)
        m_pWire->m_fTargetAlpha = a_fAlpha;
}

void AScrewHudElement::SetAlphaSpeeds(TFLOAT a_fAlphaSpeeds)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apScrews[i] != TNULL)
            m_apScrews[i]->m_fAlphaSpeed = a_fAlphaSpeeds;
    }
    if (m_pWire != TNULL)
        m_pWire->m_fAlphaSpeed = a_fAlphaSpeeds;
}

void AScrewHudElement::SetAlphaDelays(TFLOAT a_fAlphaDelays)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apScrews[i] != TNULL)
            m_apScrews[i]->m_fAlphaDelay = a_fAlphaDelays;
    }
    if (m_pWire != TNULL)
        m_pWire->m_fAlphaDelay = a_fAlphaDelays;
}

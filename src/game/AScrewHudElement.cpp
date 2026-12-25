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

AScrewHudElement::AScrewHudElement()
    : AHudElement(2)
{
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pBars;
    for (TINT i = 0; i < 6; i++) {
        m_apElements[i] = new AGUIMaterialPicture("ScrewBit");
        m_apElements[i]->m_uiFlags &= ~1;
    }
    m_pElement = new AGUIMaterialPicture("WireBit");
    m_apElements[0]->m_oTransform.SetTranslation(pUnk->m_fScrew0X, pUnk->m_fScrew0Y);
    m_apElements[1]->m_oTransform.SetTranslation(pUnk->m_fScrew1X, pUnk->m_fScrew1Y);
    m_apElements[2]->m_oTransform.SetTranslation(pUnk->m_fScrew2X, pUnk->m_fScrew2Y);
    m_apElements[3]->m_oTransform.SetTranslation(pUnk->m_fScrew3X, pUnk->m_fScrew3Y);
    m_apElements[4]->m_oTransform.SetTranslation(pUnk->m_fScrew4X, pUnk->m_fScrew4Y);
    m_apElements[5]->m_oTransform.SetTranslation(pUnk->m_fScrew5X, pUnk->m_fScrew5Y);
    m_pElement->m_oTransform.SetTranslation(pUnk->m_fScrewElementX, pUnk->m_fScrewElementY);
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
        if (m_apElements[i] != TNULL) {
            m_apElements[i]->RemoveFromParent();
            delete m_apElements[i];
            m_apElements[i] = TNULL;
        }
    }
    if (m_pElement != TNULL) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
        m_pElement = TNULL;
    }
}

TBOOL AScrewHudElement::Show()
{
    m_oListener.Connect(&AGUISystemView::ms_pSingleton->m_pUnk4->m_oDrawEmitter, this, (TGenericListener::t_Callback)&AScrewHudElement::Unk7F01D064, 0);
    for (TINT i = 0; i < 6; i++)
        m_apElements[i]->m_uiFlags |= 1;
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void AScrewHudElement::AttachElements()
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pRoot;
    for (TINT i = 0; i < 6; i++) {
        m_apElements[i]->RemoveFromParent();
        pRoot->AddChildTail(m_apElements[i]);
    }
}

void AScrewHudElement::AttachText()
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pRoot;
    m_pElement->RemoveFromParent();
    pRoot->AddChildTail(m_pElement);
}

void AScrewHudElement::Hide()
{
    m_oListener.Disconnect();
    for (TINT i = 0; i < 6; i++)
        m_apElements[i]->m_uiFlags &= ~1;
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void AScrewHudElement::Unk7F01D064()
{
    Unk7F01D084();
}

TBOOL AScrewHudElement::Unk7F01D084()
{
    return TTRUE;
}

void AScrewHudElement::Update(TFLOAT)
{
}

void AScrewHudElement::StartFades()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->StartFade();
    }
    if (m_pElement != TNULL)
        m_pElement->StartFade();
}

void AScrewHudElement::SetFadesRunning(TINT a_iUnk)
{
    // The elements are TUnk7F20DA24s (slot 14: the alpha animation).
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            ((AGUIFader *)m_apElements[i])->SetAlphaAnimation(a_iUnk, 0, 1);
    }
    if (m_pElement != TNULL)
        ((AGUIFader *)m_pElement)->SetAlphaAnimation(a_iUnk, 0, 1);
}

void AScrewHudElement::SetFadeSpeeds(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fTargetAlpha = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fTargetAlpha = a_fUnk;
}

void AScrewHudElement::Unk7F01D1C4(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fAlphaSpeed = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fAlphaSpeed = a_fUnk;
}

void AScrewHudElement::Unk7F01D1FC(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fAlphaDelay = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fAlphaDelay = a_fUnk;
}

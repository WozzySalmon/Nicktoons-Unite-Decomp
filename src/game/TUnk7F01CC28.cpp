// Unit 0x7F01CC28-0x7F01D234: TUnk7F01CC28, the "ScrewBit"/"WireBit" HUD
// element (split out of game/ACamera.cpp).

#include <new>
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F211480.h"

TUnk7F01CC28::TUnk7F01CC28()
    : AHudElement(2)
{
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk00;
    for (TINT i = 0; i < 6; i++) {
        m_apElements[i] = new TUnk7F204B5C("ScrewBit");
        m_apElements[i]->m_uiFlags &= ~1;
    }
    m_pElement = new TUnk7F204B5C("WireBit");
    m_apElements[0]->m_oTransform.SetTranslation(pUnk->m_fUnk1E0, pUnk->m_fUnk1E4);
    m_apElements[1]->m_oTransform.SetTranslation(pUnk->m_fUnk1E8, pUnk->m_fUnk1EC);
    m_apElements[2]->m_oTransform.SetTranslation(pUnk->m_fUnk1F0, pUnk->m_fUnk1F4);
    m_apElements[3]->m_oTransform.SetTranslation(pUnk->m_fUnk1F8, pUnk->m_fUnk1FC);
    m_apElements[4]->m_oTransform.SetTranslation(pUnk->m_fUnk200, pUnk->m_fUnk204);
    m_apElements[5]->m_oTransform.SetTranslation(pUnk->m_fUnk208, pUnk->m_fUnk20C);
    m_pElement->m_oTransform.SetTranslation(pUnk->m_fUnk210, pUnk->m_fUnk214);
    AttachElements();
    AttachText();
}

TUnk7F01CC28::~TUnk7F01CC28()
{
}

TBOOL TUnk7F01CC28::OnAttach()
{
    return TTRUE;
}

void TUnk7F01CC28::OnDetach()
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

TBOOL TUnk7F01CC28::Show()
{
    m_oListener.Connect(&TUnk801956D8::ms_pSingleton->m_pUnk4->m_oUnkC0, this, (TGenericListener::t_Callback)&TUnk7F01CC28::Unk7F01D064, 0);
    for (TINT i = 0; i < 6; i++)
        m_apElements[i]->m_uiFlags |= 1;
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F01CC28::AttachElements()
{
    T2GUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    for (TINT i = 0; i < 6; i++) {
        m_apElements[i]->RemoveFromParent();
        pRoot->AddChildTail(m_apElements[i]);
    }
}

void TUnk7F01CC28::AttachText()
{
    T2GUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    m_pElement->RemoveFromParent();
    pRoot->AddChildTail(m_pElement);
}

void TUnk7F01CC28::Hide()
{
    m_oListener.Disconnect();
    for (TINT i = 0; i < 6; i++)
        m_apElements[i]->m_uiFlags &= ~1;
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F01CC28::Unk7F01D064()
{
    Unk7F01D084();
}

TBOOL TUnk7F01CC28::Unk7F01D084()
{
    return TTRUE;
}

void TUnk7F01CC28::Update(TFLOAT)
{
}

void TUnk7F01CC28::StartFades()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->StartFade();
    }
    if (m_pElement != TNULL)
        m_pElement->StartFade();
}

void TUnk7F01CC28::SetFadesRunning(TINT a_iUnk)
{
    // The elements are TUnk7F20DA24s (slot 14: the alpha animation).
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            ((TUnk7F20DA24 *)m_apElements[i])->SetAlphaAnimation(a_iUnk, 0, 1);
    }
    if (m_pElement != TNULL)
        ((TUnk7F20DA24 *)m_pElement)->SetAlphaAnimation(a_iUnk, 0, 1);
}

void TUnk7F01CC28::SetFadeSpeeds(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fUnk74 = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fUnk74 = a_fUnk;
}

void TUnk7F01CC28::Unk7F01D1C4(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fUnk80 = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fUnk80 = a_fUnk;
}

void TUnk7F01CC28::Unk7F01D1FC(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fUnk84 = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fUnk84 = a_fUnk;
}

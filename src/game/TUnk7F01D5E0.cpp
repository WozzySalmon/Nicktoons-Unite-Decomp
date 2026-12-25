// Unit 0x7F01D5E0-0x7F01D9B8: TUnk7F01D5E0, the listener and one-element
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

// A colour from its channels, as 0xRRGGBBAA (see game/AWeaponUpgradeList.cpp).
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

TUnk7F01D5E0::TUnk7F01D5E0(TVector2 a_vPosition, TFLOAT a_fWidth, TFLOAT a_fHeight)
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
    m_pElement->m_oTransform.Scale(pUnk->m_fTokenHudScale, AHudData::ms_pSingleton->m_pBars->m_fTokenHudScale);
    m_pElement->SetTextColour(MakeColour((TINT)(pUnk->m_fTokenTextRed * 255.0f), (TINT)(pUnk->m_fTokenTextGreen * 255.0f),
                                       (TINT)(pUnk->m_fTokenTextBlue * 255.0f), 0xFF));
    m_pElement->m_oTransform.SetTranslation(a_vPosition.x, a_vPosition.y);
}

TUnk7F01D5E0::~TUnk7F01D5E0()
{
}

TBOOL TUnk7F01D5E0::OnAttach()
{
    return TTRUE;
}

void TUnk7F01D5E0::OnDetach()
{
    if (m_pElement != TNULL) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
        m_pElement = TNULL;
    }
}

TBOOL TUnk7F01D5E0::Show()
{
    m_oListener.Connect(&AGUISystemView::ms_pSingleton->m_pUnk4->m_oDrawEmitter, this, (TGenericListener::t_Callback)&TUnk7F01D5E0::Unk7F01D908, 0);
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F01D5E0::Hide()
{
    m_oListener.Disconnect();
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F01D5E0::Unk7F01D908()
{
    Unk7F01D928();
}

TBOOL TUnk7F01D5E0::Unk7F01D928()
{
    return TTRUE;
}

void TUnk7F01D5E0::Update(TFLOAT)
{
}

void TUnk7F01D5E0::StartFades()
{
    if (m_pElement != TNULL)
        m_pElement->StartFades();
}

void TUnk7F01D5E0::SetFadesRunning(TINT a_iFlag)
{
    if (m_pElement != TNULL)
        m_pElement->SetFadesRunning(a_iFlag);
}

void TUnk7F01D5E0::SetFadeSpeeds(TFLOAT a_fValue)
{
    if (m_pElement != TNULL)
        m_pElement->SetFadeSpeed(a_fValue);
}

// Unit 0x7F01D234-0x7F01D5E0: TUnk7F01D234, the single-element HUD element
// (split out of game/ACamera.cpp).

#include <new>
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F211480.h"

TUnk7F01D234::TUnk7F01D234(TINT a_i0, TUnkHudPair a_oPos, TUnkHudPair a_oSize,
                           TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6)
    : AHudElement(2), m_pElement(TNULL)
{
    T2GUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    TUnk7F204E20 *pElement = new TUnk7F204E20(a_i0, a_oSize, a_f0, a_f1, a_f2, a_i4, a_i5, a_i6);
    m_pElement = pElement;
    pElement->m_iUnk2C = 0;
    pElement->m_iUnk30 = 0;
    pRoot->AddChildTail(m_pElement);
    m_pElement->m_uiFlags &= ~1;
    m_pElement->m_oTransform.SetTranslation(a_oPos.x, a_oPos.y);
}

TUnk7F01D234::~TUnk7F01D234()
{
}

TBOOL TUnk7F01D234::OnAttach()
{
    return TTRUE;
}

void TUnk7F01D234::OnDetach()
{
    if (m_pElement != TNULL) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
        m_pElement = TNULL;
    }
}

TBOOL TUnk7F01D234::Show()
{
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F01D234::Hide()
{
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F01D234::Update(TFLOAT)
{
}

void TUnk7F01D234::ShowWeaponPicture()
{
    if (m_pElement != TNULL)
        m_pElement->ShowWeapon();
}

void TUnk7F01D234::ShowWeaponPictureHeld()
{
    if (m_pElement != TNULL)
        m_pElement->ShowWeaponHeld();
}

void TUnk7F01D234::ReleaseWeaponPicture()
{
    if (m_pElement != TNULL)
        m_pElement->ReleaseWeapon();
}

void TUnk7F01D234::ShowCharacterPicture()
{
    if (m_pElement != TNULL)
        m_pElement->ShowCharacter();
}

void TUnk7F01D234::StartFades()
{
    if (m_pElement != TNULL)
        m_pElement->StartFades();
}

void TUnk7F01D234::SetFadesRunning(TINT a_iFlag)
{
    if (m_pElement != TNULL)
        m_pElement->SetFadesRunning(a_iFlag);
}

void TUnk7F01D234::SetFadeSpeeds(TFLOAT a_fValue)
{
    if (m_pElement != TNULL)
        m_pElement->SetFadeSpeeds(a_fValue);
}

void TUnk7F01D234::SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    if (m_pElement != TNULL)
        m_pElement->SetWeaponAttachment(a_iAnchor, a_iPivot);
}

void TUnk7F01D234::SetWeaponScale(TFLOAT a_fScale)
{
    if (m_pElement != TNULL)
        m_pElement->SetWeaponScale(a_fScale);
}

TINT TUnk7F01D234::Unk7F01D5C8()
{
    return m_pElement->m_iUnk64;
}

TINT TUnk7F01D234::Unk7F01D5D4()
{
    return m_pElement->m_iUnk58;
}

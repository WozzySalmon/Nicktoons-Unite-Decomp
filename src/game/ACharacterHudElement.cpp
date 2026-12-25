// Unit 0x7F01D234-0x7F01D5E0: ACharacterHudElement, the single-element HUD element
// (split out of game/ACamera.cpp).

#include <new>
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/AGUIFader.h"
#include "game/AGUIPictureEntry.h"
#include "game/ACharacterHudElement.h"
#include "game/ACharacterHud.h"
#include "game/AInGameHud.h"

ACharacterHudElement::ACharacterHudElement(APlayerEntity *a_pPlayer, TVector2 a_oPos, TVector2 a_oSize,
                           TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6)
    : AHudElement(2), m_pElement(TNULL)
{
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pRoot;
    ACharacterHud *pElement = new ACharacterHud(a_pPlayer, a_oSize, a_f0, a_f1, a_f2, a_i4, a_i5, a_i6);
    m_pElement = pElement;
    pElement->m_iAnchor = 0;
    pElement->m_iPivot = 0;
    pRoot->AddChildTail(m_pElement);
    m_pElement->m_uiFlags &= ~1;
    m_pElement->m_oTransform.SetTranslation(a_oPos.x, a_oPos.y);
}

ACharacterHudElement::~ACharacterHudElement()
{
}

TBOOL ACharacterHudElement::OnAttach()
{
    return TTRUE;
}

void ACharacterHudElement::OnDetach()
{
    if (m_pElement != TNULL) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
        m_pElement = TNULL;
    }
}

TBOOL ACharacterHudElement::Show()
{
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ACharacterHudElement::Hide()
{
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void ACharacterHudElement::Update(TFLOAT)
{
}

void ACharacterHudElement::ShowWeaponPicture()
{
    if (m_pElement != TNULL)
        m_pElement->ShowWeapon();
}

void ACharacterHudElement::ShowWeaponPictureHeld()
{
    if (m_pElement != TNULL)
        m_pElement->ShowWeaponHeld();
}

void ACharacterHudElement::ReleaseWeaponPicture()
{
    if (m_pElement != TNULL)
        m_pElement->ReleaseWeapon();
}

void ACharacterHudElement::ShowCharacterPicture()
{
    if (m_pElement != TNULL)
        m_pElement->ShowCharacter();
}

void ACharacterHudElement::StartFades()
{
    if (m_pElement != TNULL)
        m_pElement->StartFades();
}

void ACharacterHudElement::SetFadesRunning(TINT a_iFlag)
{
    if (m_pElement != TNULL)
        m_pElement->SetFadesRunning(a_iFlag);
}

void ACharacterHudElement::SetTargetAlphas(TFLOAT a_fValue)
{
    if (m_pElement != TNULL)
        m_pElement->SetTargetAlphas(a_fValue);
}

void ACharacterHudElement::SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    if (m_pElement != TNULL)
        m_pElement->SetWeaponAttachment(a_iAnchor, a_iPivot);
}

void ACharacterHudElement::SetWeaponScale(TFLOAT a_fScale)
{
    if (m_pElement != TNULL)
        m_pElement->SetWeaponScale(a_fScale);
}

AHudWeaponIcon *ACharacterHudElement::GetWeaponIcon()
{
    return m_pElement->m_pWeaponIcon;
}

AHudIcon *ACharacterHudElement::GetHealthIcon()
{
    return m_pElement->m_pHealthIcon;
}

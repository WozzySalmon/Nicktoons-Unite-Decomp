// Unit 0x7F20CD9C-0x7F20D7D0: AHudWeaponIcon.
#include <new>
#include "toshi/TRenderName.h"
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

// The weapon icon's owner: its weapon at 0x174 and its character at 0x318.
class AHudWeaponIconOwner {
public:
    TUINT8 m_aUnk00[0x174];
    TINT m_iWeapon;
    TUINT8 m_aUnk178[0x318 - 0x178];
    TINT m_iPlayerIndex;
};

// ---- AHudWeaponIcon: the constructor ----

void T2GUITransform_Rotate(void *a_pUnk, TFLOAT a_fUnk) __asm__("Rotate__14T2GUITransformf");

AHudWeaponIcon::AHudWeaponIcon(void *a_pOwner, TFLOAT a_fUnk)
{
    m_fShownTime = 0.0f;
    m_iSlot = -1;
    m_pPicture1 = TNULL;
    m_pPicture2 = TNULL;
    m_iWeaponHeld = 0;
    m_iCharacterMode = 0;
    m_pIconOwner = a_pOwner;
    m_uiUnkD0 = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;

    m_pPicture1 = new AGUIFadingPicture();
    T2GUITextureSection *pEntry = AInGameHud::ms_pSingleton->GetCharacterIcon(((AHudWeaponIconOwner *)m_pIconOwner)->m_iPlayerIndex);
    m_pPicture1->SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPicture1->SetAttachment(4, 4);
    m_pPicture1->SetPicture(pEntry);
    m_pPicture1->Show();
    TUINT32 uiColour = Unk7F211480Colour(pBlock->m_fWeaponFlashRed, pBlock->m_fWeaponFlashGreen, pBlock->m_fWeaponFlashBlue, 1.0f);
    m_uiUnkD0 = uiColour;
    m_pPicture1->m_uiBaseColour = uiColour;
    m_pPicture1->m_uiColourNow = m_uiUnkD0;
    m_pPicture1->m_fColourSpeed = pBlock->m_fWeaponColourSpeed;
    m_pPicture1->m_fColourDelay = pBlock->m_fWeaponFlashDelay;
    m_pPicture1->m_fAlphaSpeed = AHudData::ms_pSingleton->m_pBars->m_fIconFadeSpeed;
    m_pPicture1->m_fAlphaDelay = AHudData::ms_pSingleton->m_pBars->m_fIconFadeDelay;

    m_pPicture2 = new AGUIFadingPicture();
    TINT iKey = AWeaponManager::ms_pSingleton->GetWeaponBySlot(((AHudWeaponIconOwner *)m_pIconOwner)->m_iWeapon);
    T2GUITextureSection *pKeyEntry = AInGameHud::ms_pSingleton->GetWeaponIcon(iKey);
    m_pPicture2->SetSize((TFLOAT)(pKeyEntry->m_iRight - pKeyEntry->m_iLeft), (TFLOAT)(pKeyEntry->m_iBottom - pKeyEntry->m_iTop));
    m_pPicture2->SetAttachment(4, 4);
    m_pPicture2->SetPicture(pKeyEntry);
    m_pPicture2->m_uiFlags &= ~1;
    m_pPicture2->m_fAlphaSpeed = AHudData::ms_pSingleton->m_pBars->m_fIconFadeSpeed;
    m_pPicture2->m_fAlphaDelay = AHudData::ms_pSingleton->m_pBars->m_fIconFadeDelay;
    AddChildTail(m_pPicture1);
    AddChildTail(m_pPicture2);
    m_uiFlags |= 1;
    TFLOAT fW, fH;
    m_pPicture2->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW, fH);
    T2GUITransform_Rotate(&m_oTransform, a_fUnk);
    m_pPicture1->m_pOwner = this;
}

// ---- AHudWeaponIcon: a HUD icon of two animated pictures ----

AHudWeaponIcon::~AHudWeaponIcon()
{
    if (m_pPicture1) {
        m_pPicture1->RemoveFromParent();
        if (m_pPicture1)
            delete m_pPicture1;
        m_pPicture1 = TNULL;
    }
    if (m_pPicture2) {
        m_pPicture2->RemoveFromParent();
        if (m_pPicture2)
            delete m_pPicture2;
        m_pPicture2 = TNULL;
    }
}

void AHudWeaponIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_pIconOwner)
        AGUIFader::Tick(a_fDeltaTime);
    if (m_iSlot == ((AHudWeaponIconOwner *)m_pIconOwner)->m_iWeapon) {
        if (m_iWeaponHeld == 0)
            m_fShownTime += a_fDeltaTime;
    } else {
        ShowWeapon();
    }
    if (m_iWeaponHeld == 0)
        CheckWeaponTimeOut();
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudWeaponIcon::SetWarningColour(TINT a_iMode)
{
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    if (a_iMode == 1)
        m_pPicture1->m_oPicture.m_iColour = (TINT)(pBlock->m_fWeaponWarningRed * 255.0f) << 24 | (TINT)(pBlock->m_fWeaponWarningGreen * 255.0f) << 16 |
                                        (TINT)(pBlock->m_fWeaponWarningBlue * 255.0f) << 8 | (TINT)(m_pPicture2->GetAnimatedAlpha() * 255.0f);
    else {
        TINT iWhite = 0xFF;
        m_pPicture1->m_oPicture.m_iColour = iWhite << 24 | iWhite << 16 | iWhite << 8 | (TINT)(m_pPicture1->GetAnimatedAlpha() * 255.0f);
    }
}

void AHudWeaponIcon::CheckWeaponTimeOut()
{
    if (m_fShownTime >= AHudData::ms_pSingleton->m_pBars->m_fWeaponShowTime) {
        ShowCharacterPicture(1);
        ShowWeaponPicture(0);
    }
}

void AHudWeaponIcon::ShowCharacter()
{
    ShowCharacterPicture(1);
    ShowWeaponPicture(0);
    m_iWeaponHeld = 0;
}

void AHudWeaponIcon::ShowWeapon()
{
    m_iSlot = AWeaponManager::ms_pSingleton->GetCurrentSlot(((AHudWeaponIconOwner *)m_pIconOwner)->m_iPlayerIndex);
    T2GUITextureSection *pEntry = AInGameHud::ms_pSingleton->GetWeaponIcon(
        AWeaponManager::ms_pSingleton->GetWeaponInSlot(((AHudWeaponIconOwner *)m_pIconOwner)->m_iPlayerIndex, m_iSlot));
    m_pPicture2->SetPicture(pEntry);
    ShowCharacterPicture(0);
    ShowWeaponPicture(1);
    m_fShownTime = 0.0f;
}

void AHudWeaponIcon::ShowWeaponHeld()
{
    ShowWeapon();
    m_iWeaponHeld = 1;
}

void AHudWeaponIcon::ReleaseWeapon()
{
    m_iWeaponHeld = 0;
}

void AHudWeaponIcon::ShowCharacterPicture(TINT a_iShown)
{
    AGUIFadingPicture *pPicture = m_pPicture1;
    if (a_iShown == 1) {
        pPicture->Show();
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void AHudWeaponIcon::ShowWeaponPicture(TINT a_iShown)
{
    AGUIFadingPicture *pPicture = m_pPicture2;
    if (a_iShown == 1) {
        pPicture->Show();
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void AHudWeaponIcon::StartFades()
{
    m_pPicture1->StartFade();
    m_pPicture2->StartFade();
}

void AHudWeaponIcon::SetFadesRunning(TINT a_iRunning)
{
    m_pPicture1->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pPicture2->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudWeaponIcon::ScaleCharacterPicture(TFLOAT a_fScale)
{
    if (m_pPicture1)
        m_pPicture1->m_oTransform.Scale(a_fScale, a_fScale);
}

void AHudWeaponIcon::ScaleWeaponPicture(TFLOAT a_fScale)
{
    if (m_pPicture2)
        m_pPicture2->m_oTransform.Scale(a_fScale, a_fScale);
}

void AHudWeaponIcon::SetCharacterAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    AGUIFadingPicture *pPicture = m_pPicture1;
    pPicture->m_iAnchor = a_iAnchor;
    pPicture->m_iPivot = a_iPivot;
}

void AHudWeaponIcon::SetCharacterMode(TINT a_iMode)
{
    if (m_iCharacterMode != a_iMode) {
        T2GUITextureSection *pEntry;
        if (a_iMode == 0)
            pEntry = AInGameHud::ms_pSingleton->GetCharacterIcon(((AHudWeaponIconOwner *)m_pIconOwner)->m_iPlayerIndex);
        else
            pEntry = AInGameHud::ms_pSingleton->GetCharacterBadIcon(((AHudWeaponIconOwner *)m_pIconOwner)->m_iPlayerIndex);
        if (pEntry) {
            m_pPicture1->SetPicture(pEntry);
            m_iCharacterMode = a_iMode;
        }
    }
}

void AHudWeaponIcon::SetTargetAlpha(TFLOAT a_fUnk)
{
    m_pPicture1->m_fTargetAlpha = a_fUnk;
    m_pPicture2->m_fTargetAlpha = a_fUnk;
}

void AHudWeaponIcon::OnColourAnimationEnd()
{
    m_pPicture1->SetAnimatedAlpha(m_pPicture2->GetAnimatedAlpha());
}

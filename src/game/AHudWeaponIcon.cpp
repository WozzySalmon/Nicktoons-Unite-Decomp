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
    TINT m_iUnk174;
    TUINT8 m_aUnk178[0x318 - 0x178];
    TINT m_iUnk318;
};

// ---- AHudWeaponIcon: the constructor ----

void Unk7F2AF2A4(void *a_pUnk, TFLOAT a_fUnk) __asm__("Rotate__14T2GUITransformf");

AHudWeaponIcon::AHudWeaponIcon(void *a_pOwner, TFLOAT a_fUnk)
{
    m_fUnkC4 = 0.0f;
    m_iUnkC0 = -1;
    m_pUnkB4 = TNULL;
    m_pUnkB8 = TNULL;
    m_iUnkC8 = 0;
    m_iUnkCC = 0;
    m_pIconOwner = a_pOwner;
    m_uiUnkD0 = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;

    m_pUnkB4 = new AGUIFadingPicture();
    T2GUITextureSection *pEntry = AInGameHud::ms_pSingleton->GetCharacterIcon(((AHudWeaponIconOwner *)m_pIconOwner)->m_iUnk318);
    m_pUnkB4->SetSize((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB4->SetAttachment(4, 4);
    m_pUnkB4->SetPicture(pEntry);
    m_pUnkB4->Show();
    TUINT32 uiColour = Unk7F211480Colour(pBlock->m_fUnk1C4, pBlock->m_fUnk1C8, pBlock->m_fUnk1CC, 1.0f);
    m_uiUnkD0 = uiColour;
    m_pUnkB4->m_uiBaseColour = uiColour;
    m_pUnkB4->m_uiColourNow = m_uiUnkD0;
    m_pUnkB4->m_fColourSpeed = pBlock->m_fUnkF8;
    m_pUnkB4->m_fUnk68 = pBlock->m_fUnk1D0;
    m_pUnkB4->m_fAlphaSpeed = AHudData::ms_pSingleton->m_pBars->m_fUnkD8;
    m_pUnkB4->m_fUnk84 = AHudData::ms_pSingleton->m_pBars->m_fUnkD4;

    m_pUnkB8 = new AGUIFadingPicture();
    TINT iKey = AWeaponManager::ms_pSingleton->GetWeaponBySlot(((AHudWeaponIconOwner *)m_pIconOwner)->m_iUnk174);
    T2GUITextureSection *pKeyEntry = AInGameHud::ms_pSingleton->GetWeaponIcon(iKey);
    m_pUnkB8->SetSize((TFLOAT)(pKeyEntry->m_iUnk10 - pKeyEntry->m_iUnk08), (TFLOAT)(pKeyEntry->m_iUnk14 - pKeyEntry->m_iUnk0C));
    m_pUnkB8->SetAttachment(4, 4);
    m_pUnkB8->SetPicture(pKeyEntry);
    m_pUnkB8->m_uiFlags &= ~1;
    m_pUnkB8->m_fAlphaSpeed = AHudData::ms_pSingleton->m_pBars->m_fUnkD8;
    m_pUnkB8->m_fUnk84 = AHudData::ms_pSingleton->m_pBars->m_fUnkD4;
    AddChildTail(m_pUnkB4);
    AddChildTail(m_pUnkB8);
    m_uiFlags |= 1;
    TFLOAT fW, fH;
    m_pUnkB8->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW, fH);
    Unk7F2AF2A4(&m_oTransform, a_fUnk);
    m_pUnkB4->m_pOwner = this;
}

// ---- AHudWeaponIcon: a HUD icon of two animated pictures ----

AHudWeaponIcon::~AHudWeaponIcon()
{
    if (m_pUnkB4) {
        m_pUnkB4->RemoveFromParent();
        if (m_pUnkB4)
            delete m_pUnkB4;
        m_pUnkB4 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void AHudWeaponIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_pIconOwner)
        AGUIFader::Tick(a_fDeltaTime);
    if (m_iUnkC0 == ((AHudWeaponIconOwner *)m_pIconOwner)->m_iUnk174) {
        if (m_iUnkC8 == 0)
            m_fUnkC4 += a_fDeltaTime;
    } else {
        ShowWeapon();
    }
    if (m_iUnkC8 == 0)
        CheckWeaponTimeOut();
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudWeaponIcon::SetWarningColour(TINT a_iMode)
{
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    if (a_iMode == 1)
        m_pUnkB4->m_oPicture.m_iUnk3C = (TINT)(pBlock->m_fUnkFC * 255.0f) << 24 | (TINT)(pBlock->m_fUnk100 * 255.0f) << 16 |
                                        (TINT)(pBlock->m_fUnk104 * 255.0f) << 8 | (TINT)(m_pUnkB8->GetAnimatedAlpha() * 255.0f);
    else {
        TINT iWhite = 0xFF;
        m_pUnkB4->m_oPicture.m_iUnk3C = iWhite << 24 | iWhite << 16 | iWhite << 8 | (TINT)(m_pUnkB4->GetAnimatedAlpha() * 255.0f);
    }
}

void AHudWeaponIcon::CheckWeaponTimeOut()
{
    if (m_fUnkC4 >= AHudData::ms_pSingleton->m_pBars->m_fUnkAC) {
        ShowCharacterPicture(1);
        ShowWeaponPicture(0);
    }
}

void AHudWeaponIcon::ShowCharacter()
{
    ShowCharacterPicture(1);
    ShowWeaponPicture(0);
    m_iUnkC8 = 0;
}

void AHudWeaponIcon::ShowWeapon()
{
    m_iUnkC0 = AWeaponManager::ms_pSingleton->GetCurrentSlot(((AHudWeaponIconOwner *)m_pIconOwner)->m_iUnk318);
    T2GUITextureSection *pEntry = AInGameHud::ms_pSingleton->GetWeaponIcon(
        AWeaponManager::ms_pSingleton->GetWeaponInSlot(((AHudWeaponIconOwner *)m_pIconOwner)->m_iUnk318, m_iUnkC0));
    m_pUnkB8->SetPicture(pEntry);
    ShowCharacterPicture(0);
    ShowWeaponPicture(1);
    m_fUnkC4 = 0.0f;
}

void AHudWeaponIcon::ShowWeaponHeld()
{
    ShowWeapon();
    m_iUnkC8 = 1;
}

void AHudWeaponIcon::ReleaseWeapon()
{
    m_iUnkC8 = 0;
}

void AHudWeaponIcon::ShowCharacterPicture(TINT a_iShown)
{
    AGUIFadingPicture *pPicture = m_pUnkB4;
    if (a_iShown == 1) {
        pPicture->Show();
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void AHudWeaponIcon::ShowWeaponPicture(TINT a_iShown)
{
    AGUIFadingPicture *pPicture = m_pUnkB8;
    if (a_iShown == 1) {
        pPicture->Show();
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void AHudWeaponIcon::StartFades()
{
    m_pUnkB4->StartFade();
    m_pUnkB8->StartFade();
}

void AHudWeaponIcon::SetFadesRunning(TINT a_iRunning)
{
    m_pUnkB4->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkB8->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudWeaponIcon::ScaleCharacterPicture(TFLOAT a_fScale)
{
    if (m_pUnkB4)
        m_pUnkB4->m_oTransform.Scale(a_fScale, a_fScale);
}

void AHudWeaponIcon::ScaleWeaponPicture(TFLOAT a_fScale)
{
    if (m_pUnkB8)
        m_pUnkB8->m_oTransform.Scale(a_fScale, a_fScale);
}

void AHudWeaponIcon::SetCharacterAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    AGUIFadingPicture *pPicture = m_pUnkB4;
    pPicture->m_iUnk2C = a_iAnchor;
    pPicture->m_iUnk30 = a_iPivot;
}

void AHudWeaponIcon::SetCharacterMode(TINT a_iMode)
{
    if (m_iUnkCC != a_iMode) {
        T2GUITextureSection *pEntry;
        if (a_iMode == 0)
            pEntry = AInGameHud::ms_pSingleton->GetCharacterIcon(((AHudWeaponIconOwner *)m_pIconOwner)->m_iUnk318);
        else
            pEntry = AInGameHud::ms_pSingleton->GetCharacterBadIcon(((AHudWeaponIconOwner *)m_pIconOwner)->m_iUnk318);
        if (pEntry) {
            m_pUnkB4->SetPicture(pEntry);
            m_iUnkCC = a_iMode;
        }
    }
}

void AHudWeaponIcon::SetFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkB4->m_fUnk74 = a_fUnk;
    m_pUnkB8->m_fUnk74 = a_fUnk;
}

void AHudWeaponIcon::OnColourAnimationEnd()
{
    m_pUnkB4->SetAnimatedAlpha(m_pUnkB8->GetAnimatedAlpha());
}

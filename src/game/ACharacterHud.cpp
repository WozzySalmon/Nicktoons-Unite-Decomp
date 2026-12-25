// Unit 0x7F204E20-0x7F205A24: ACharacterHud.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TSkeleton.h"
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
#include "game/AFonts.h"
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

// ---- ACharacterHud: the HUD of a character ----

ACharacterHud::ACharacterHud(APlayerEntity *a_pOwner, TVector2 a_vNameOffset, TFLOAT a_fWidth,
                           TFLOAT a_fHeight, TFLOAT a_fAngle, TINT a_iNameAnchor,
                           TINT a_iNamePivot, TINT a_iIndex)
{
    m_pRoot = TNULL;
    m_pCharacterIcon = TNULL;
    m_pHealthIcon = TNULL;
    m_pEnergyIcon = TNULL;
    m_pBarHolder = TNULL;
    m_pWeaponIcon = TNULL;
    m_pWeaponHolder = TNULL;
    m_pName = TNULL;
    m_pFont = TNULL;
    m_fUnk74 = 0.0f;
    m_iUnk78 = 0;
    m_fUnk7C = 0.0f;
    m_pOwner = a_pOwner;
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    SetOwnDimensions(a_fWidth, a_fHeight);

    const TCHAR *szArrow = "SelectArrow";
    m_pCharacterIcon = new AHudCharacterIcon(a_pOwner, szArrow);
    m_pCharacterIcon->SetAttachment(4, 4);
    TFLOAT fW, fH;
    m_pCharacterIcon->GetDimensions(fW, fH);

    m_pRoot = new T2GUIRectangle();
    m_pRoot->Create(fW, fH);
    m_pRoot->SetAttachment(4, 4);
    m_pRoot->Show();
    m_pRoot->SetColour(MakeColourFromFloats(0.0f, 0.0f, 0.0f, 0.0f));

    const TCHAR *szBar = "Bar";
    m_pBarHolder = new T2GUIRectangle();
    m_pBarHolder->Create(fW * pBlock->m_fCharacterBarWidth, fH);
    m_pBarHolder->SetColour(MakeColourFromFloats(0.0f, 0.0f, 0.0f, 0.0f));
    m_pBarHolder->SetAttachment(5, 5);
    m_pBarHolder->Show();

    m_pHealthIcon = new AHudHealthIcon(a_pOwner, szBar, a_iIndex);
    m_pHealthIcon->SetAttachment(3, 3);
    m_pHealthIcon->SetFrontColour(MakeColourFromFloats(pBlock->m_fHealthRed, pBlock->m_fHealthGreen, pBlock->m_fHealthBlue, 1.0f));
    m_pHealthIcon->SetBackColour(MakeColourFromFloats(pBlock->m_fBarBackRed, pBlock->m_fBarBackGreen, pBlock->m_fBarBackBlue, 1.0f));

    m_pEnergyIcon = new AHudEnergyIcon(a_pOwner, szBar, a_iIndex);
    m_pEnergyIcon->SetAttachment(5, 5);
    m_pEnergyIcon->SetFrontColour(MakeColourFromFloats(pBlock->m_fEnergyRed, pBlock->m_fEnergyGreen, pBlock->m_fEnergyBlue, 1.0f));
    m_pEnergyIcon->SetBackColour(MakeColourFromFloats(pBlock->m_fBarBackRed, pBlock->m_fBarBackGreen, pBlock->m_fBarBackBlue, 1.0f));
    m_pBarHolder->AddChildTail(m_pHealthIcon);
    m_pBarHolder->AddChildTail(m_pEnergyIcon);

    m_pWeaponHolder = new T2GUIRectangle();
    m_pWeaponHolder->Create(fW * pBlock->m_fPowerWidth, fH);
    m_pWeaponHolder->SetAttachment(3, 3);
    m_pWeaponHolder->SetColour(MakeColourFromFloats(0.0f, 0.0f, 0.0f, 0.0f));
    m_pWeaponHolder->Show();
    m_pWeaponIcon = new AHudWeaponIcon(m_pOwner, -a_fAngle);
    m_pWeaponIcon->SetAttachment(4, 4);
    m_pWeaponHolder->AddChildTail(m_pWeaponIcon);

    m_pRoot->AddChildTail(m_pCharacterIcon);
    m_pRoot->AddChildTail(m_pBarHolder);
    m_pRoot->AddChildTail(m_pWeaponHolder);
    m_pRoot->m_oTransform.Rotate(a_fAngle);
    AddChildTail(m_pRoot);

    TINT iPlayer = a_pOwner->m_iCharacterId;
    const TWCHAR *wszName = GetCharacterName(iPlayer);
    m_pFont = g_pMenuFont;
    m_pName = new AGUIFadingText();
    m_pName->SetUpText(m_pFont, wszName, m_pFont->GetTextWidth(wszName, 1.0f));
    m_pName->SetAttachment(a_iNameAnchor, a_iNamePivot);
    m_pName->Show();
    m_pName->m_fAlphaDelay = pBlock->m_fNameFadeDelay;
    m_pName->m_fAlphaSpeed = pBlock->m_fNameFadeSpeed;
    TBOOL bCreated = APlayerManager::IsSingletonCreated();
    if (bCreated == TTRUE && iPlayer != 4)
        m_pName->SetBaseColour(APlayerManager::ms_pSingleton->GetColour(iPlayer));
    AddChildTail(m_pName);
    T2GUITransform &rTrans = m_pName->m_oTransform;
    rTrans.SetTranslation(rTrans.m_aVectors[2].x + a_vNameOffset.x, rTrans.m_aVectors[2].y + a_vNameOffset.y);
    m_oTransform.Scale(pBlock->m_fNameScale, pBlock->m_fNameScale);
    m_pWeaponIcon->ScaleWeaponPicture(pBlock->m_fWeaponPictureScale);
    Show();
}

ACharacterHud::~ACharacterHud()
{
    if (m_pEnergyIcon) {
        m_pEnergyIcon->RemoveFromParent();
        if (m_pEnergyIcon)
            delete m_pEnergyIcon;
        m_pEnergyIcon = TNULL;
    }
    if (m_pHealthIcon) {
        m_pHealthIcon->RemoveFromParent();
        if (m_pHealthIcon)
            delete m_pHealthIcon;
        m_pHealthIcon = TNULL;
    }
    if (m_pBarHolder) {
        m_pBarHolder->RemoveFromParent();
        if (m_pBarHolder)
            delete m_pBarHolder;
        m_pBarHolder = TNULL;
    }
    if (m_pWeaponIcon) {
        m_pWeaponIcon->RemoveFromParent();
        if (m_pWeaponIcon)
            delete m_pWeaponIcon;
        m_pWeaponIcon = TNULL;
    }
    if (m_pWeaponHolder) {
        m_pWeaponHolder->RemoveFromParent();
        if (m_pWeaponHolder)
            delete m_pWeaponHolder;
        m_pWeaponHolder = TNULL;
    }
    if (m_pCharacterIcon) {
        m_pCharacterIcon->RemoveFromParent();
        if (m_pCharacterIcon)
            delete m_pCharacterIcon;
        m_pCharacterIcon = TNULL;
    }
    if (m_pRoot) {
        m_pRoot->RemoveFromParent();
        if (m_pRoot)
            delete m_pRoot;
        m_pRoot = TNULL;
    }
    if (m_pName) {
        m_pName->RemoveFromParent();
        if (m_pName)
            delete m_pName;
        m_pName = TNULL;
    }
}

void ACharacterHud::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIElement::Tick(a_fDeltaTime);
}

void ACharacterHud::ShowWeapon()
{
    m_pWeaponIcon->ShowWeapon();
}

void ACharacterHud::ShowWeaponHeld()
{
    m_pWeaponIcon->ShowWeaponHeld();
}

void ACharacterHud::ReleaseWeapon()
{
    m_pWeaponIcon->ReleaseWeapon();
}

void ACharacterHud::ShowCharacter()
{
    m_pWeaponIcon->ShowCharacter();
}

void ACharacterHud::StartFades()
{
    m_pCharacterIcon->StartFades();
    m_pHealthIcon->StartIconFades();
    m_pEnergyIcon->StartIconFades();
    m_pWeaponIcon->StartFades();
}

void ACharacterHud::SetFadesRunning(TINT a_iRunning)
{
    m_pCharacterIcon->SetFadesRunning(a_iRunning);
    m_pHealthIcon->SetIconFadesRunning(a_iRunning);
    m_pEnergyIcon->SetIconFadesRunning(a_iRunning);
    m_pWeaponIcon->SetFadesRunning(a_iRunning);
}

void ACharacterHud::SetTargetAlphas(TFLOAT a_fAlpha)
{
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    m_pCharacterIcon->SetFaceTargetAlpha(pBlock->m_fFaceAlpha);
    m_pCharacterIcon->SetTokenTargetAlpha(AHudData::ms_pSingleton->m_pBars->m_fTokenAlpha);
    m_pCharacterIcon->SetCountTargetAlpha(AHudData::ms_pSingleton->m_pBars->m_fCountAlpha);
    m_pCharacterIcon->SetBackTargetAlpha(AHudData::ms_pSingleton->m_pBars->m_fCircleAlpha);
    m_pHealthIcon->SetFrontTargetAlpha(AHudData::ms_pSingleton->m_pBars->m_fBarFrontAlpha);
    m_pHealthIcon->SetBackTargetAlpha(AHudData::ms_pSingleton->m_pBars->m_fBarBackAlpha);
    m_pEnergyIcon->SetFrontTargetAlpha(AHudData::ms_pSingleton->m_pBars->m_fBarFrontAlpha);
    m_pEnergyIcon->SetBackTargetAlpha(AHudData::ms_pSingleton->m_pBars->m_fBarBackAlpha);
    m_pWeaponIcon->SetTargetAlpha(a_fAlpha);
}

void ACharacterHud::SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    m_pWeaponIcon->SetCharacterAttachment(a_iAnchor, a_iPivot);
}

void ACharacterHud::SetWeaponScale(TFLOAT a_fScale)
{
    m_pWeaponIcon->ScaleCharacterPicture(a_fScale);
}

void ACharacterHud::UpdateName()
{
    if (m_pOwner) {
        TBOOL bCreated = APlayerManager::IsSingletonCreated();
        if (bCreated == TTRUE) {
            TINT iPlayer = m_pOwner->m_iCharacterId;
            const TWCHAR *wszName = GetCharacterName(iPlayer);
            m_pName->GetText()->SetText(wszName);
            m_pName->GetText()->SetLayoutWidth(m_pFont->GetTextWidth(wszName, 1.0f));
            if (iPlayer != 4)
                m_pName->GetText()->m_iColour = APlayerManager::ms_pSingleton->GetColour(iPlayer);
            m_pName->GetText()->SetAlpha(1.0f);
            m_pName->SetAlphaAnimation(TTRUE, 0, TTRUE);
        }
    }
}

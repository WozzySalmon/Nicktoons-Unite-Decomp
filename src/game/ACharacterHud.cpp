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

// ---- ACharacterHud: the HUD of a character ----

ACharacterHud::ACharacterHud(APlayerEntity *a_pOwner, TVector2 a_vNameOffset, TFLOAT a_fWidth,
                           TFLOAT a_fHeight, TFLOAT a_fAngle, TINT a_iNameAnchor,
                           TINT a_iNamePivot, TINT a_iIndex)
{
    m_pRoot = TNULL;
    m_pUnk54 = TNULL;
    m_pUnk58 = TNULL;
    m_pUnk5C = TNULL;
    m_pBarHolder = TNULL;
    m_pUnk64 = TNULL;
    m_pWeaponHolder = TNULL;
    m_pName = TNULL;
    m_pFont = TNULL;
    m_fUnk74 = 0.0f;
    m_iUnk78 = 0;
    m_fUnk7C = 0.0f;
    m_pOwner = a_pOwner;
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    Unk7F2AC9D8(a_fWidth, a_fHeight);

    const TCHAR *szArrow = "SelectArrow";
    m_pUnk54 = new AHudCharacterIcon(a_pOwner, szArrow);
    m_pUnk54->SetAttachment(4, 4);
    TFLOAT fW, fH;
    m_pUnk54->GetDimensions(fW, fH);

    m_pRoot = new T2GUIRectangle();
    m_pRoot->Create(fW, fH);
    m_pRoot->SetAttachment(4, 4);
    m_pRoot->Show();
    m_pRoot->SetColour(Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.0f));

    const TCHAR *szBar = "Bar";
    m_pBarHolder = new T2GUIRectangle();
    m_pBarHolder->Create(fW * pBlock->m_fCharacterBarWidth, fH);
    m_pBarHolder->SetColour(Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.0f));
    m_pBarHolder->SetAttachment(5, 5);
    m_pBarHolder->Show();

    m_pUnk58 = new AHudHealthIcon(a_pOwner, szBar, a_iIndex);
    m_pUnk58->SetAttachment(3, 3);
    m_pUnk58->SetFrontColour(Unk7F211480Colour(pBlock->m_fUnk40, pBlock->m_fUnk44, pBlock->m_fUnk48, 1.0f));
    m_pUnk58->SetBackColour(Unk7F211480Colour(pBlock->m_fUnk58, pBlock->m_fUnk5C, pBlock->m_fUnk60, 1.0f));

    m_pUnk5C = new AHudEnergyIcon(a_pOwner, szBar, a_iIndex);
    m_pUnk5C->SetAttachment(5, 5);
    m_pUnk5C->SetFrontColour(Unk7F211480Colour(pBlock->m_fUnk4C, pBlock->m_fUnk50, pBlock->m_fUnk54, 1.0f));
    m_pUnk5C->SetBackColour(Unk7F211480Colour(pBlock->m_fUnk58, pBlock->m_fUnk5C, pBlock->m_fUnk60, 1.0f));
    m_pBarHolder->AddChildTail(m_pUnk58);
    m_pBarHolder->AddChildTail(m_pUnk5C);

    m_pWeaponHolder = new T2GUIRectangle();
    m_pWeaponHolder->Create(fW * pBlock->m_fPowerWidth, fH);
    m_pWeaponHolder->SetAttachment(3, 3);
    m_pWeaponHolder->SetColour(Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.0f));
    m_pWeaponHolder->Show();
    m_pUnk64 = new AHudWeaponIcon(m_pOwner, -a_fAngle);
    m_pUnk64->SetAttachment(4, 4);
    m_pWeaponHolder->AddChildTail(m_pUnk64);

    m_pRoot->AddChildTail(m_pUnk54);
    m_pRoot->AddChildTail(m_pBarHolder);
    m_pRoot->AddChildTail(m_pWeaponHolder);
    m_pRoot->m_oTransform.Rotate(a_fAngle);
    AddChildTail(m_pRoot);

    TINT iPlayer = a_pOwner->m_iCharacterId;
    const TWCHAR *wszName = GetCharacterName(iPlayer);
    m_pFont = AMenuFont::ms_pSingleton;
    m_pName = new AGUIFadingText();
    m_pName->SetUpText((TINT)m_pFont, wszName, m_pFont->GetWidth(wszName, 1.0f));
    m_pName->SetAttachment(a_iNameAnchor, a_iNamePivot);
    m_pName->Show();
    m_pName->m_fUnk84 = pBlock->m_fUnk228;
    m_pName->m_fAlphaSpeed = pBlock->m_fUnk22C;
    TBOOL bCreated = APlayerManager::IsSingletonCreated();
    if (bCreated == TTRUE && iPlayer != 4)
        m_pName->SetBaseColour(APlayerManager::ms_pSingleton->GetColour(iPlayer));
    AddChildTail(m_pName);
    T2GUITransform &rTrans = m_pName->m_oTransform;
    rTrans.SetTranslation(rTrans.m_aVectors[2].x + a_vNameOffset.x, rTrans.m_aVectors[2].y + a_vNameOffset.y);
    m_oTransform.Scale(pBlock->m_fNameScale, pBlock->m_fNameScale);
    m_pUnk64->ScaleWeaponPicture(pBlock->m_fUnkF4);
    Show();
}

ACharacterHud::~ACharacterHud()
{
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        if (m_pUnk5C)
            delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        if (m_pUnk58)
            delete m_pUnk58;
        m_pUnk58 = TNULL;
    }
    if (m_pBarHolder) {
        m_pBarHolder->RemoveFromParent();
        if (m_pBarHolder)
            delete m_pBarHolder;
        m_pBarHolder = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pWeaponHolder) {
        m_pWeaponHolder->RemoveFromParent();
        if (m_pWeaponHolder)
            delete m_pWeaponHolder;
        m_pWeaponHolder = TNULL;
    }
    if (m_pUnk54) {
        m_pUnk54->RemoveFromParent();
        if (m_pUnk54)
            delete m_pUnk54;
        m_pUnk54 = TNULL;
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
    m_pUnk64->ShowWeapon();
}

void ACharacterHud::ShowWeaponHeld()
{
    m_pUnk64->ShowWeaponHeld();
}

void ACharacterHud::ReleaseWeapon()
{
    m_pUnk64->ReleaseWeapon();
}

void ACharacterHud::ShowCharacter()
{
    m_pUnk64->ShowCharacter();
}

void ACharacterHud::StartFades()
{
    m_pUnk54->StartFades();
    m_pUnk58->StartIconFades();
    m_pUnk5C->StartIconFades();
    m_pUnk64->StartFades();
}

void ACharacterHud::SetFadesRunning(TINT a_iRunning)
{
    m_pUnk54->SetFadesRunning(a_iRunning);
    m_pUnk58->SetIconFadesRunning(a_iRunning);
    m_pUnk5C->SetIconFadesRunning(a_iRunning);
    m_pUnk64->SetFadesRunning(a_iRunning);
}

void ACharacterHud::SetFadeSpeeds(TFLOAT a_fUnk)
{
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    m_pUnk54->SetFaceFadeSpeed(pBlock->m_fUnk118);
    m_pUnk54->SetTokenFadeSpeed(AHudData::ms_pSingleton->m_pBars->m_fUnk11C);
    m_pUnk54->SetCountFadeSpeed(AHudData::ms_pSingleton->m_pBars->m_fUnk120);
    m_pUnk54->SetBackFadeSpeed(AHudData::ms_pSingleton->m_pBars->m_fUnk168);
    m_pUnk58->SetFrontFadeSpeed(AHudData::ms_pSingleton->m_pBars->m_fUnkB8);
    m_pUnk58->SetBackFadeSpeed(AHudData::ms_pSingleton->m_pBars->m_fUnkBC);
    m_pUnk5C->SetFrontFadeSpeed(AHudData::ms_pSingleton->m_pBars->m_fUnkB8);
    m_pUnk5C->SetBackFadeSpeed(AHudData::ms_pSingleton->m_pBars->m_fUnkBC);
    m_pUnk64->SetFadeSpeed(a_fUnk);
}

void ACharacterHud::SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    m_pUnk64->SetCharacterAttachment(a_iAnchor, a_iPivot);
}

void ACharacterHud::SetWeaponScale(TFLOAT a_fScale)
{
    m_pUnk64->ScaleCharacterPicture(a_fScale);
}

void ACharacterHud::UpdateName()
{
    if (m_pOwner) {
        TBOOL bCreated = APlayerManager::IsSingletonCreated();
        if (bCreated == TTRUE) {
            TINT iPlayer = m_pOwner->m_iCharacterId;
            const TWCHAR *wszName = GetCharacterName(iPlayer);
            m_pName->GetText()->SetText(wszName);
            m_pName->GetText()->SetLayoutWidth(m_pFont->GetWidth(wszName, 1.0f));
            if (iPlayer != 4)
                m_pName->GetText()->m_iColour = APlayerManager::ms_pSingleton->GetColour(iPlayer);
            m_pName->GetText()->SetAlpha(1.0f);
            m_pName->SetAlphaAnimation(TTRUE, 0, TTRUE);
        }
    }
}

// Unit 0x7F203F38-0x7F204B5C: AHudIcon.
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

// ---- AHudIcon: a HUD icon made of two animated pictures ----

// ---- AHudIcon: the constructor ----

AHudIcon::AHudIcon(TINT a_iPlayerIndex, const TCHAR *a_szName)
{
    m_iPlayerIndex = a_iPlayerIndex;
    m_pPicture1 = TNULL;
    m_pPicture2 = TNULL;
    m_uiFrontColour = MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f);
    m_pHolder2 = TNULL;
    m_pHolder1 = TNULL;
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pBars;
    T2GUITextureSection *pEntry = T2GUITextureSectionManager::GetTextureSection(a_szName);

    m_pPicture1 = new AGUIFadingPicture();
    m_pPicture1->SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPicture1->SetAttachment(0, 0);
    m_pPicture1->SetPicture(pEntry);
    m_pPicture1->Show();
    m_pPicture1->m_fAlphaDelay = pBlock->m_fBarFadeDelay;
    m_pPicture1->m_fAlphaSpeed = pBlock->m_fBarFadeSpeed;
    TUINT32 uiColour = MakeColourFromFloats(pBlock->m_fBarFlashRed, pBlock->m_fBarFlashGreen, pBlock->m_fBarFlashBlue, 1.0f);
    m_pPicture1->m_uiBaseColour = uiColour;
    m_pPicture1->m_uiColourNow = uiColour;
    m_pPicture1->m_uiTargetColour = 0xFF;
    m_pPicture1->m_fColourSpeed = pBlock->m_fBarFlashSpeed;
    m_pPicture1->m_fColourDelay = pBlock->m_fBarFlashDelay;
    m_pPicture1->m_pOwner = this;

    m_pPicture2 = new AGUIFadingPicture();
    m_pPicture2->SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPicture2->SetAttachment(0, 0);
    m_pPicture2->SetPicture(pEntry);
    m_pPicture2->Show();
    m_pPicture2->m_fAlphaDelay = pBlock->m_fBarFadeDelay;
    m_pPicture2->m_fAlphaSpeed = pBlock->m_fBarFadeSpeed;
    uiColour = MakeColourFromFloats(pBlock->m_fBarFlashRed, pBlock->m_fBarFlashGreen, pBlock->m_fBarFlashBlue, 1.0f);
    m_pPicture2->m_uiBaseColour = uiColour;
    m_pPicture2->m_uiColourNow = uiColour;
    m_pPicture2->m_fColourSpeed = pBlock->m_fBarFlashSpeed;
    m_pPicture2->m_fColourDelay = pBlock->m_fBarFlashDelay;

    m_pHolder2 = new T2GUIRectangle();
    m_pHolder2->Create((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pHolder2->SetAttachment(0, 0);
    m_pHolder2->SetMaterial(pEntry);
    m_pHolder2->SetFlag(1, TFALSE);
    TFLOAT fW, fH;
    m_pPicture2->GetDimensions(fW, fH);

    m_pHolder1 = new T2GUIRectangle();
    m_pHolder1->Create(fW, fH);
    m_pHolder1->m_iColour = 0;
    m_pHolder1->SetAttachment(4, 4);
    m_pHolder1->Show();
    m_pHolder1->AddChildTail(m_pHolder2);
    m_pHolder1->AddChildTail(m_pPicture1);
    AddChildTail(m_pHolder1);
    m_pHolder1->GetDimensions(fW, fH);
    SetOwnDimensions(fW * pBlock->m_fBarHolderWidth, fH);
    Show();
}

AHudIcon::~AHudIcon()
{
    if (m_pPicture1) {
        m_pPicture1->RemoveFromParent();
        if (m_pPicture1)
            delete m_pPicture1;
        m_pPicture1 = TNULL;
    }
    if (m_pHolder2) {
        m_pHolder2->RemoveFromParent();
        if (m_pHolder2)
            delete m_pHolder2;
        m_pHolder2 = TNULL;
    }
    if (m_pPicture2) {
        m_pPicture2->RemoveFromParent();
        if (m_pPicture2)
            delete m_pPicture2;
        m_pPicture2 = TNULL;
    }
    if (m_pHolder1) {
        m_pHolder1->RemoveFromParent();
        if (m_pHolder1)
            delete m_pHolder1;
        m_pHolder1 = TNULL;
    }
}

void AHudIcon::SetFrontColour(TUINT32 a_uiColour)
{
    if (m_pPicture1) {
        m_uiFrontColour = a_uiColour;
        m_pPicture1->m_oPicture.m_iColour = a_uiColour;
        m_pPicture1->m_uiTargetColour = a_uiColour;
    }
}

void AHudIcon::SetBackColour(TUINT32 a_uiColour)
{
    if (m_pPicture2) {
        m_pPicture2->m_oPicture.m_iColour = a_uiColour;
        m_pPicture2->m_uiTargetColour = a_uiColour;
    }
}

// The index test of SetFraction is an inline call: the argument's copy gives
// the original's saved-register assignment (a plain `a_iUnk == 1` swaps
// three of them).
static inline TBOOL IsSecondIndex(TINT a_iIndex) { return a_iIndex == 1; }

void AHudIcon::SetFraction(TINT a_iUnk, TFLOAT a_fUnk)
{
    TVector2 vA0, vA1, vA2, vA3;
    TVector2 vB0, vB1, vB2, vB3;
    TVector2 vC0, vC1, vC2, vC3;
    m_pPicture1->m_oPicture.GetUV(&vA0, &vA1, &vA2, &vA3);
    m_pPicture2->m_oPicture.GetUV(&vB0, &vB1, &vB2, &vB3);
    m_pHolder2->GetUV(&vC0, &vC1, &vC2, &vC3);
    TVector2 vStep1 = (vC2 - vC1) * a_fUnk;
    TVector2 vStep2 = (vC2 - vC1) * (1.0f - a_fUnk);
    TFLOAT fW, fH;
    m_pHolder2->GetDimensions(fW, fH);
    T2GUITransform *pTrans = &m_pHolder2->m_oTransform;
    TFLOAT fX = pTrans->m_aVectors[2].x;
    TFLOAT fY = pTrans->m_aVectors[2].y;
    if (IsSecondIndex(a_iUnk)) {
        vA0 = vA3 - vStep1;
        vA1 = vA2 - vStep1;
        vB3 = vB0 + vStep2;
        vB2 = vB1 + vStep2;
    } else {
        vA3 = vA0 + vStep1;
        vA2 = vA1 + vStep1;
        vB0 = vB3 - vStep2;
        vB1 = vB2 - vStep2;
    }
    m_pPicture1->m_oPicture.SetUV(&vA0, &vA1, &vA2, &vA3);
    m_pPicture2->m_oPicture.SetUV(&vB0, &vB1, &vB2, &vB3);
    TFLOAT fB = fH * a_fUnk;
    TFLOAT fA = fH * (1.0f - a_fUnk);
    if (IsSecondIndex(a_iUnk)) {
        TFLOAT fW1, fH1;
        m_pPicture1->GetDimensions(fW1, fH1);
        m_pPicture1->m_oTransform.SetTranslation(fX, fY + fH - fB);
    } else {
        TFLOAT fW1, fH1;
        m_pPicture2->GetDimensions(fW1, fH1);
        m_pPicture2->m_oTransform.SetTranslation(fX, fY + fH - fA);
    }
    T2GUIElement *pA = &m_pPicture1->m_oPicture;
    pA->SetDimensions(fW, fB);
    T2GUIElement *pB = &m_pPicture2->m_oPicture;
    pB->SetDimensions(fW, fA);
}

void AHudIcon::StartColourAnimations(TINT a_iActive)
{
    if (m_pPicture1->m_iColourRunning == 0)
        m_pPicture1->StartColourAnimation(a_iActive, 1);
    if (m_pPicture2->m_iColourRunning == 0)
        m_pPicture2->StartColourAnimation(a_iActive, 1);
    if (a_iActive == 0) {
        m_pPicture1->StartColourAnimation(0, 0);
        m_pPicture2->StartColourAnimation(0, 0);
    }
}

void AHudIcon::SetIconFadesRunning(TINT a_iRunning)
{
    m_pPicture1->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pPicture2->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudIcon::SetFrontTargetAlpha(TFLOAT a_fFrontTargetAlpha)
{
    if (m_pPicture1)
        m_pPicture1->m_fTargetAlpha = a_fFrontTargetAlpha;
}

void AHudIcon::SetBackTargetAlpha(TFLOAT a_fAlpha)
{
    if (m_pPicture2)
        m_pPicture2->m_fTargetAlpha = a_fAlpha;
}

void AHudIcon::StartIconFades()
{
    if (m_pPicture1 && m_pPicture2) {
        m_pPicture1->StartFade();
        m_pPicture2->StartFade();
    }
}

void AHudIcon::Tick(TFLOAT a_fDeltaTime)
{
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudIcon::OnColourAnimationEnd()
{
    if (m_pPicture1) {
        m_pPicture1->m_oPicture.m_iColour = m_uiFrontColour;
        m_pPicture1->SetAnimatedAlpha(m_pPicture2->GetAnimatedAlpha());
    }
}

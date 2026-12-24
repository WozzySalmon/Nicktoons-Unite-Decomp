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

// ---- AHudIcon: a HUD icon made of two animated pictures ----

// ---- AHudIcon: the constructor ----

AHudIcon::AHudIcon(TINT a_iUnk, const TCHAR *a_szName)
{
    m_iUnkB4 = a_iUnk;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_uiUnkC0 = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    AHudBarData *pBlock = AHudData::ms_pSingleton->m_pUnk00;
    T2GUITextureSection *pEntry = Unk7F2AECAC(a_szName);

    m_pUnkB8 = new AGUIFadingPicture();
    m_pUnkB8->SetSize((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB8->SetAttachment(0, 0);
    m_pUnkB8->SetPicture(pEntry);
    m_pUnkB8->Show();
    m_pUnkB8->m_fUnk84 = pBlock->m_fUnkB0;
    m_pUnkB8->m_fAlphaSpeed = pBlock->m_fUnkB4;
    TUINT32 uiColour = Unk7F211480Colour(pBlock->m_fUnkC0, pBlock->m_fUnkC4, pBlock->m_fUnkC8, 1.0f);
    m_pUnkB8->m_uiBaseColour = uiColour;
    m_pUnkB8->m_uiColourNow = uiColour;
    m_pUnkB8->m_uiUnk60 = 0xFF;
    m_pUnkB8->m_fColourSpeed = pBlock->m_fUnkD0;
    m_pUnkB8->m_fUnk68 = pBlock->m_fUnkCC;
    m_pUnkB8->m_pOwner = this;

    m_pUnkBC = new AGUIFadingPicture();
    m_pUnkBC->SetSize((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->SetAttachment(0, 0);
    m_pUnkBC->SetPicture(pEntry);
    m_pUnkBC->Show();
    m_pUnkBC->m_fUnk84 = pBlock->m_fUnkB0;
    m_pUnkBC->m_fAlphaSpeed = pBlock->m_fUnkB4;
    uiColour = Unk7F211480Colour(pBlock->m_fUnkC0, pBlock->m_fUnkC4, pBlock->m_fUnkC8, 1.0f);
    m_pUnkBC->m_uiBaseColour = uiColour;
    m_pUnkBC->m_uiColourNow = uiColour;
    m_pUnkBC->m_fColourSpeed = pBlock->m_fUnkD0;
    m_pUnkBC->m_fUnk68 = pBlock->m_fUnkCC;

    m_pUnkC4 = new T2GUIRectangle();
    m_pUnkC4->Create((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC4->SetAttachment(0, 0);
    m_pUnkC4->SetMaterial(pEntry);
    m_pUnkC4->SetFlag(1, TFALSE);
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);

    m_pUnkC8 = new T2GUIRectangle();
    m_pUnkC8->Create(fW, fH);
    m_pUnkC8->m_iUnk3C = 0;
    m_pUnkC8->SetAttachment(4, 4);
    m_pUnkC8->Show();
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkB8);
    AddChildTail(m_pUnkC8);
    m_pUnkC8->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW * pBlock->m_fUnk74, fH);
    Show();
}

AHudIcon::~AHudIcon()
{
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
}

void AHudIcon::SetFrontColour(TUINT32 a_uiColour)
{
    if (m_pUnkB8) {
        m_uiUnkC0 = a_uiColour;
        m_pUnkB8->m_oPicture.m_iUnk3C = a_uiColour;
        m_pUnkB8->m_uiUnk60 = a_uiColour;
    }
}

void AHudIcon::SetBackColour(TUINT32 a_uiColour)
{
    if (m_pUnkBC) {
        m_pUnkBC->m_oPicture.m_iUnk3C = a_uiColour;
        m_pUnkBC->m_uiUnk60 = a_uiColour;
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
    m_pUnkB8->m_oPicture.GetUV(&vA0, &vA1, &vA2, &vA3);
    m_pUnkBC->m_oPicture.GetUV(&vB0, &vB1, &vB2, &vB3);
    m_pUnkC4->GetUV(&vC0, &vC1, &vC2, &vC3);
    TVector2 vStep1 = (vC2 - vC1) * a_fUnk;
    TVector2 vStep2 = (vC2 - vC1) * (1.0f - a_fUnk);
    TFLOAT fW, fH;
    m_pUnkC4->GetDimensions(fW, fH);
    T2GUITransform *pTrans = &m_pUnkC4->m_oTransform;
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
    m_pUnkB8->m_oPicture.SetUV(&vA0, &vA1, &vA2, &vA3);
    m_pUnkBC->m_oPicture.SetUV(&vB0, &vB1, &vB2, &vB3);
    TFLOAT fB = fH * a_fUnk;
    TFLOAT fA = fH * (1.0f - a_fUnk);
    if (IsSecondIndex(a_iUnk)) {
        TFLOAT fW1, fH1;
        m_pUnkB8->GetDimensions(fW1, fH1);
        m_pUnkB8->m_oTransform.SetTranslation(fX, fY + fH - fB);
    } else {
        TFLOAT fW1, fH1;
        m_pUnkBC->GetDimensions(fW1, fH1);
        m_pUnkBC->m_oTransform.SetTranslation(fX, fY + fH - fA);
    }
    T2GUIElement *pA = &m_pUnkB8->m_oPicture;
    pA->SetDimensions(fW, fB);
    T2GUIElement *pB = &m_pUnkBC->m_oPicture;
    pB->SetDimensions(fW, fA);
}

void AHudIcon::StartColourAnimations(TINT a_iActive)
{
    if (m_pUnkB8->m_iColourRunning == 0)
        m_pUnkB8->StartColourAnimation(a_iActive, 1);
    if (m_pUnkBC->m_iColourRunning == 0)
        m_pUnkBC->StartColourAnimation(a_iActive, 1);
    if (a_iActive == 0) {
        m_pUnkB8->StartColourAnimation(0, 0);
        m_pUnkBC->StartColourAnimation(0, 0);
    }
}

void AHudIcon::SetIconFadesRunning(TINT a_iRunning)
{
    m_pUnkB8->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkBC->SetAlphaAnimation(a_iRunning, 0, 1);
}

void AHudIcon::SetFrontFadeSpeed(TFLOAT a_fUnk)
{
    if (m_pUnkB8)
        m_pUnkB8->m_fUnk74 = a_fUnk;
}

void AHudIcon::SetBackFadeSpeed(TFLOAT a_fUnk)
{
    if (m_pUnkBC)
        m_pUnkBC->m_fUnk74 = a_fUnk;
}

void AHudIcon::StartIconFades()
{
    if (m_pUnkB8 && m_pUnkBC) {
        m_pUnkB8->StartFade();
        m_pUnkBC->StartFade();
    }
}

void AHudIcon::Tick(TFLOAT a_fDeltaTime)
{
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudIcon::OnColourAnimationEnd()
{
    if (m_pUnkB8) {
        m_pUnkB8->m_oPicture.m_iUnk3C = m_uiUnkC0;
        m_pUnkB8->SetAnimatedAlpha(m_pUnkBC->GetAnimatedAlpha());
    }
}

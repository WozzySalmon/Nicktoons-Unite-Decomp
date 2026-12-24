// Unit 0x7F20E668-0x7F20EFA4: AHudCountIcon.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/TUnk7F219FDC.h"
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
#include "game/TUnk801956C0.h"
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

// ---- AHudCountIcon: a HUD icon with six children ----

// ---- AHudCountIcon: the constructor ----

AHudCountIcon::AHudCountIcon(TINT a_iUnk, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_pUnkB4 = TNULL;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    m_oCounter.SetTarget(a_iUnk);
    m_oCounter.m_iSound = -1;
    m_oCounter.m_iUnk50 = 1;
    m_oCounter.m_fShown = 0.0f;
    m_oCounter.m_pFont = TNULL;
    TUnk8019565C2C *pBlock = AHudData::ms_pSingleton->m_pUnk2C;
    TUINT32 uiColour = Unk7F211480Colour(pBlock->m_fUnk174, pBlock->m_fUnk178, pBlock->m_fUnk17C, 1.0f);

    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C8;
    m_pUnkB4 = new AGUIFadingText();
    const TWCHAR *wszTitle = T2Locale::ms_pSingleton->GetString(0x161);
    m_pUnkB4->SetUpText((TINT)pFont, wszTitle, pBlock->m_fUnk180);
    m_pUnkB4->SetAttachment(3, 3);
    m_pUnkB4->m_oText.SetAttachment(3, 3);
    m_pUnkB4->m_oText.m_iUnk3C = uiColour;
    m_pUnkB4->m_oText.SetUnk58(0);
    m_pUnkB4->SetFlag(1, TTRUE);
    TFLOAT fW1, fH1;
    m_pUnkB4->GetDimensions(fW1, fH1);

    m_pUnkB8 = new T2GUIRectangle();
    m_pUnkB8->Create(pBlock->m_fUnk180, Unk7F2AD1B8(pFont));
    m_pUnkB8->SetAttachment(3, 3);
    m_pUnkB8->SetFlag(1, TTRUE);
    m_pUnkB8->m_iUnk3C = 0;

    Unk7F0124B0(m_oCounter.m_awszText, 0x20, 0x171, PPropertyValue(0));
    m_oCounter.m_pFont = (T2GUIFont *)TUnk801956C0::ms_pUnk801956C4;
    m_pUnkBC = new AGUIFadingText();
    m_pUnkBC->SetUpText((TINT)m_oCounter.m_pFont, m_oCounter.m_awszText, ((TUnk801956C0 *)m_oCounter.m_pFont)->GetWidth(m_oCounter.m_awszText, 1.0f));
    m_pUnkBC->SetAttachment(5, 5);
    m_pUnkBC->SetFlag(1, TTRUE);
    m_pUnkBC->m_oText.m_iUnk3C = uiColour;
    m_pUnkBC->m_oText.SetUnk58(0);
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);

    m_pUnkC0 = new T2GUIRectangle();
    m_pUnkC0->Create(pBlock->m_fUnk184, fH);
    m_pUnkC0->SetAttachment(3, 5);
    m_pUnkC0->SetFlag(1, TTRUE);
    m_pUnkC0->m_iUnk3C = 0;

    T2GUITextureSection *pEntry = Unk7F2AECAC("LivesBg");
    m_pUnkC4 = new AGUIFadingPicture();
    m_pUnkC4->SetSize((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC4->SetAttachment(4, 4);
    m_pUnkC4->SetPicture(pEntry);
    m_pUnkC4->SetFlag(1, TTRUE);
    m_pUnkC4->m_oTransform.Scale(pBlock->m_fUnk18C, pBlock->m_fUnk18C);
    TFLOAT fW2, fH2;
    m_pUnkC4->GetDimensions(fW2, fH2);

    m_pUnkC8 = new T2GUIRectangle();
    m_pUnkC8->Create(fW2, fH2);
    m_pUnkC8->SetAttachment(5, 5);
    m_pUnkC8->SetFlag(1, TTRUE);
    m_pUnkC8->m_iUnk3C = 0;

    m_pUnkB8->AddChildTail(m_pUnkB4);
    AddChildTail(m_pUnkB8);
    m_pUnkC0->AddChildTail(m_pUnkBC);
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkC0);
    AddChildTail(m_pUnkC8);
    Unk7F2AC9D8(a_fWidth, a_fHeight);
    m_uiFlags |= 1;
}

AHudCountIcon::~AHudCountIcon()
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
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
}

// Rolls the number up towards m_oCounter.m_fTarget (the huddata 0x2C block's 0x190 is
// the time it takes), with the counting sound while it moves.
void AHudCountIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_oCounter.m_fTarget > m_oCounter.m_fShown) {
        m_oCounter.m_fShown += m_oCounter.m_fTarget * a_fDeltaTime / AHudData::ms_pSingleton->m_pUnk2C->m_fUnk190;
        TMath::Clip(m_oCounter.m_fShown, 0.0f, m_oCounter.m_fTarget);
        SetCountSound(1);
        Unk7F0124B0(m_oCounter.m_awszText, 0x20, 0x171, PPropertyValue(TMath::Round(m_oCounter.m_fShown)));
        m_pUnkBC->GetText()->SetText(m_oCounter.m_awszText);
        if (m_oCounter.m_pFont) {
            TFLOAT fWidth, fHeight;
            m_pUnkBC->GetText()->GetDimensions(fWidth, fHeight);
            m_pUnkBC->SetDimensions(((TUnk801956C0 *)m_oCounter.m_pFont)->GetWidth(m_oCounter.m_awszText, 1.0f), fHeight);
            m_pUnkBC->GetText()->SetLayoutWidth(((TUnk801956C0 *)m_oCounter.m_pFont)->GetWidth(m_oCounter.m_awszText, 1.0f));
        }
    } else {
        SetCountSound(0);
        if (m_oCounter.m_iUnk50 == 1) {
            ASoundManager::ms_pSingleton->PlayCue(3);
            m_oCounter.m_iUnk50 = 0;
        }
    }
    AGUIFader::Tick(a_fDeltaTime);
}

void AHudCountIcon::Render()
{
    T2GUIElement::Render();
}

void AHudCountIcon::SetCountSound(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_oCounter.m_iSound == -1)
            m_oCounter.m_iSound = ASoundManager::ms_pSingleton->PlayCue(0xC);
    } else if (m_oCounter.m_iSound != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_oCounter.m_iSound);
        m_oCounter.m_iSound = -1;
    }
}

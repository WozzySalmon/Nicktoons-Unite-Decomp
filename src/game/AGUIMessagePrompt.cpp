// Unit 0x7F21863C-0x7F218C84: the button prompt.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMath.h"
#include "toshi/TColor.h"
#include "game/AGUIText.h"
#include "game/AHudData.h"
#include "game/ALetterBoxHudElement.h"
#include "game/T2GUITextBox.h"
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALocationIcon.h"
#include "game/AGUIMessagePrompt.h"
#include "game/AGUIFader.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/AMenuFont.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudTimer.h"

// ---- AGUIMessagePrompt: the button prompt ----

extern const TCHAR *g_apszFrameStyle[] __asm__("g_apszFrameStyle");

AGUIMessagePrompt::AGUIMessagePrompt()
    : AGUIFrame(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f), Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.75f), 1, 0, g_apszFrameStyle),
      m_iBlinks(0), m_iEnabled(0), m_fTime(0.0f), m_iBlinkOn(0)
{
    m_pFont = AMenuFont::ms_pSingleton;
    TFLOAT fWidth, fHeight;
    AGUISystemView::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScale = fWidth * AHudData::ms_pSingleton->m_pMessageBox->m_fWidthScale;
    m_pTextBox = new AGUIText();
    m_pTextBox->SetUpText(m_pFont, (const TWCHAR *)L"", fScale);
    m_pTextBox->SetEnabled(1);
    m_pTextBox->SetAttachment(4, 4);
    m_pContent->AddChildTail(m_pTextBox);
    m_pText = new T2GUITextBox();
    m_pText->SetAttachment(8, 2);
    m_pText->m_iAlignment = 2;
    m_pTextBox->AddChildTail(m_pText);
}

AGUIMessagePrompt::~AGUIMessagePrompt()
{
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
    }
    if (m_pTextBox) {
        m_pTextBox->RemoveFromParent();
        delete m_pTextBox;
    }
}

void AGUIMessagePrompt::SetMessage(const TWCHAR *a_wszText, TINT a_iBlink)
{
    T2GUITextBox *pBoxText = &m_pTextBox->m_oText;
    pBoxText->m_wszText = (void *)a_wszText;
    pBoxText->m_iHeightDirty = 1;
    TFLOAT fBoxWidth, fBoxHeight;
    m_pTextBox->GetDimensions(fBoxWidth, fBoxHeight);
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    TFLOAT fTextWidth, fTextHeight;
    m_iBlinks = a_iBlink;
    fTextWidth = 0.0f;
    fTextHeight = 0.0f;
    if (a_iBlink != 0) {
        UpdatePrompt();
        m_pText->GetDimensions(fTextWidth, fTextHeight);
        fTextHeight += 20.0f;
        TFLOAT *pPos = (TFLOAT *)((TUINT8 *)m_pText + 0xC);
        pPos[4] += -10.0f;
        pPos[5] += 3.0f;
    }
    TFLOAT fRootWidth, fRootHeight;
    pRoot->GetDimensions(fRootWidth, fRootHeight);
    SetDimensions(fRootWidth * 0.8f, TMath::Max(fBoxHeight + 50.0f + fTextHeight, 100.0f));
}

// Puts the text of the first key bound to command 1 into the prompt.
void AGUIMessagePrompt::UpdatePrompt()
{
    m_pText->RemoveFromParent();
    m_pText->m_oTransform.SetIdentity();
    m_pTextBox->AddChildTail(m_pText);

    AInputMap *pMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    AInputMapManager::ms_pSingleton->PushInputMap(pMap);
    TINT iDoodad = AInputMapManager::ms_pSingleton->GetCommandDoodad(1);
    AInputMapManager::ms_pSingleton->PopInputMap();
    TINT iAction;
    if (!AInputMapManager::ms_pSingleton->FindAction((AInputMapManager::Doodad)iDoodad, iAction)) {
        m_strPrompt = "[*not found*]";
    } else {
        m_strPrompt = TS16_LITERAL("\000 \000");
        m_strPrompt += (const TWCHAR *)iAction;
    }
    TFLOAT fWidth = AMenuFont::ms_pUnk801956C4->GetWidth(m_strPrompt.GetString(0), 1.0f);
    T2GUITextBox_SetFont(m_pText, AMenuFont::ms_pUnk801956C4, fWidth);
    m_pText->SetText(m_strPrompt.GetString(0));
}

void AGUIMessagePrompt::SetPromptEnabled(TINT a_iEnabled)
{
    m_iEnabled = a_iEnabled;
    m_pText->SetFlag(1, a_iEnabled);
    m_fTime = 0.0f;
}

void AGUIMessagePrompt::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iBlinks == 0)
        return;
    if (m_iEnabled == 0)
        return;
    m_fTime += a_fDeltaTime;
    if (m_fTime > 0.25f) {
        m_fTime = 0.0f;
        TFLOAT *pPos = (TFLOAT *)((TUINT8 *)m_pText + 0xC);
        TFLOAT fX = pPos[4];
        TFLOAT fY = pPos[5];
        if (m_iBlinkOn == 0) {
            m_iBlinkOn = 1;
            pPos[4] = fX;
            pPos[5] = fY + 2.0f;
        } else {
            m_iBlinkOn = 0;
            pPos[4] = fX;
            pPos[5] = fY - 2.0f;
        }
    }
}

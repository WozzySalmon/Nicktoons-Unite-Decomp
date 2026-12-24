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
#include "game/TUnk7F219FDC.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudTimer.h"

// ---- AGUIMessagePrompt: the button prompt ----

extern const TCHAR *lbl_800A5004[] __asm__("lbl_800A5004");

AGUIMessagePrompt::AGUIMessagePrompt()
    : AGUIFrame(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f), Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.75f), 1, 0, lbl_800A5004),
      m_iUnkBC(0), m_iEnabled(0), m_fTime(0.0f), m_iUnkD8(0)
{
    m_pFont = TUnk801956C0::ms_pSingleton;
    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScale = fWidth * AHudData::ms_pSingleton->m_pUnk30->m_fUnk28;
    m_pUnkB8 = new AGUIText();
    m_pUnkB8->SetUpText(m_pFont, (const TWCHAR *)L"", fScale);
    m_pUnkB8->SetEnabled(1);
    m_pUnkB8->SetAttachment(4, 4);
    m_pUnk9C->AddChildTail(m_pUnkB8);
    m_pText = new T2GUITextBox();
    m_pText->SetAttachment(8, 2);
    m_pText->m_iUnk58 = 2;
    m_pUnkB8->AddChildTail(m_pText);
}

AGUIMessagePrompt::~AGUIMessagePrompt()
{
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        delete m_pUnkB8;
    }
}

void AGUIMessagePrompt::SetMessage(const TWCHAR *a_wszText, TINT a_iBlink)
{
    T2GUITextBox *pBoxText = &m_pUnkB8->m_oText;
    pBoxText->m_pUnk4C = (void *)a_wszText;
    pBoxText->m_iUnk5C = 1;
    TFLOAT fBoxWidth, fBoxHeight;
    m_pUnkB8->GetDimensions(fBoxWidth, fBoxHeight);
    T2GUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fTextWidth, fTextHeight;
    m_iUnkBC = a_iBlink;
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
    m_pUnkB8->AddChildTail(m_pText);

    AInputMap *pMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    AInputMapManager::ms_pSingleton->PushInputMap(pMap);
    TINT iDoodad = AInputMapManager::ms_pSingleton->GetCommandDoodad(1);
    AInputMapManager::ms_pSingleton->PopInputMap();
    TINT iAction;
    if (!AInputMapManager::ms_pSingleton->FindAction((AInputMapManager::Doodad)iDoodad, iAction)) {
        m_strUnkC8 = "[*not found*]";
    } else {
        m_strUnkC8 = TS16_LITERAL("\000 \000");
        m_strUnkC8 += (const TWCHAR *)iAction;
    }
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C4->GetWidth(m_strUnkC8.GetString(0), 1.0f);
    Unk7F2AE9D0(m_pText, TUnk801956C0::ms_pUnk801956C4, fWidth);
    m_pText->SetText(m_strUnkC8.GetString(0));
}

void AGUIMessagePrompt::SetPromptEnabled(TINT a_iEnabled)
{
    m_iEnabled = a_iEnabled;
    m_pText->SetFlag(1, a_iEnabled);
    m_fTime = 0.0f;
}

void AGUIMessagePrompt::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnkBC == 0)
        return;
    if (m_iEnabled == 0)
        return;
    m_fTime += a_fDeltaTime;
    if (m_fTime > 0.25f) {
        m_fTime = 0.0f;
        TFLOAT *pPos = (TFLOAT *)((TUINT8 *)m_pText + 0xC);
        TFLOAT fX = pPos[4];
        TFLOAT fY = pPos[5];
        if (m_iUnkD8 == 0) {
            m_iUnkD8 = 1;
            pPos[4] = fX;
            pPos[5] = fY + 2.0f;
        } else {
            m_iUnkD8 = 0;
            pPos[4] = fX;
            pPos[5] = fY - 2.0f;
        }
    }
}

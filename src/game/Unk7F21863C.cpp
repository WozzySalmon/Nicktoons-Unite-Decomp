// Unit 0x7F21863C-0x7F218C84: the button prompt.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMath.h"
#include "game/TUnk7F038DD8.h"
#include "game/TUnk8019565C.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F2AE940.h"
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F21863C.h"
#include "game/TUnk7F219FDC.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F218C84.h"

// ---- TUnk7F21863C: the button prompt ----

extern const TCHAR *lbl_800A5004[] __asm__("lbl_800A5004");

TUnk7F21863C::TUnk7F21863C()
    : TUnk7F21A4EC(-1, 0xBF, 1, 0, lbl_800A5004), m_iUnkBC(0), m_iEnabled(0), m_fTime(0.0f), m_iUnkD8(0)
{
    m_pFont = TUnk801956C0::ms_pSingleton;
    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScale = fWidth * TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk28;
    m_pUnkB8 = new TUnk7F038DD8();
    m_pUnkB8->Unk7F038E74(m_pFont, (const TWCHAR *)L"", fScale);
    m_pUnkB8->SetEnabled(1);
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 4;
    m_pUnk9C->AddChildTail(m_pUnkB8);
    m_pText = new TUnk7F2AE940();
    m_pText->m_iUnk30 = 2;
    m_pText->m_iUnk2C = 8;
    m_pText->m_iUnk58 = 2;
    m_pUnkB8->AddChildTail(m_pText);
}

TUnk7F21863C::~TUnk7F21863C()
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

void TUnk7F21863C::Unk7F218894(const TWCHAR *a_wszText, TINT a_iBlink)
{
    TUnk7F2AE940 *pBoxText = &m_pUnkB8->m_oText;
    pBoxText->m_pUnk4C = (void *)a_wszText;
    pBoxText->m_iUnk5C = 1;
    TFLOAT fBoxWidth, fBoxHeight;
    m_pUnkB8->GetDimensions(fBoxWidth, fBoxHeight);
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fTextWidth, fTextHeight;
    m_iUnkBC = a_iBlink;
    fTextWidth = 0.0f;
    fTextHeight = 0.0f;
    if (a_iBlink != 0) {
        Unk7F218A1C();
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
void TUnk7F21863C::Unk7F218A1C()
{
    m_pText->RemoveFromParent();
    m_pText->m_oTransform.SetIdentity();
    m_pUnkB8->AddChildTail(m_pText);

    AInputMap *pMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    AInputMapManager::ms_pSingleton->PushInputMap(pMap);
    TINT iDoodad = AInputMapManager::ms_pSingleton->Unk7F02D18C(1);
    AInputMapManager::ms_pSingleton->PopInputMap();
    TINT iAction;
    TString16 *pString;
    if (!AInputMapManager::ms_pSingleton->Unk7F02CD4C((AInputMapManager::Doodad)iDoodad, iAction)) {
        pString = &m_strUnkC8;
        *pString = "[*not found*]";
    } else {
        pString = &m_strUnkC8;
        *pString = TS16_LITERAL("\000 \000");
        *pString += (const TWCHAR *)iAction;
    }
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C4;
    pFont->GetWidth(pString->GetString(0), 1.0f);
    Unk7F2AE9D0(m_pText, TUnk801956C0::ms_pUnk801956C4, 1.0f);
    const TWCHAR *pChars = pString->GetString(0);
    m_pText->m_iUnk5C = 1;
    m_pText->m_pUnk4C = (void *)pChars;
}

void TUnk7F21863C::Unk7F218BB4(TINT a_iEnabled)
{
    m_iEnabled = a_iEnabled;
    m_pText->SetFlag(1, a_iEnabled);
    m_fTime = 0.0f;
}

void TUnk7F21863C::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnkBC == 0)
        return;
    if (m_iEnabled == 0)
        return;
    m_fTime += a_fDeltaTime;
    if (!(m_fTime <= 0.25f)) {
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

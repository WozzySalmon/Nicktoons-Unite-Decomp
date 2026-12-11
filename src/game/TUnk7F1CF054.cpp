// Unit 0x7F1CF054-0x7F1D0750: TUnk7F1CF054, the upgrade screen's info element.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F1D08E0.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195710.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F20BF94.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195698.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/TUnk7F2AECAC.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956A0.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/AControllerRemovedState.h"

extern TCHAR lbl_800A5004[];

// The angle where the element is fully open (pi - 0.9, set up when the game
// starts; defined at the end of the unit).
extern TFLOAT g_fUnk80197494 __asm__("lbl_80197494");

// The sine (main.dol's maths library).
TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");

// The element's size while it opens or closes: grows with the sine of the
// angle at 0xE4.

static inline void TUnk7F1CF054_Resize(TUnk7F1CF054 *a_pThis)
{
    TFLOAT fGrowX = (Unk7F312518(a_pThis->m_fUnkE4) - 0.9f) * a_pThis->m_fUnk80 * 0.9f;
    TFLOAT fGrowY = (Unk7F312518(a_pThis->m_fUnkE4) - 0.9f) * a_pThis->m_fUnk84 * 0.9f;
    a_pThis->m_pUnk68->SetDimensions(a_pThis->m_fUnk80 + fGrowX, a_pThis->m_fUnk84 + fGrowY);
    fGrowX = (Unk7F312518(a_pThis->m_fUnkE4) - 0.9f) * a_pThis->m_fUnk78 * 0.9f;
    fGrowY = (Unk7F312518(a_pThis->m_fUnkE4) - 0.9f) * a_pThis->m_fUnk7C * 0.9f;
    a_pThis->m_pUnk50->SetDimensions(a_pThis->m_fUnk78 + fGrowX, a_pThis->m_fUnk7C + fGrowY);
}

// Built when the game starts (fn_7F1D06AC).
TFLOAT g_fUnk80197494 __asm__("lbl_80197494") = lbl_801984C8 - 0.9f;

TUnk7F1CF054::TUnk7F1CF054(AWeaponUpgradeState *a_pState)
    : TUnk7F1CEFE4(a_pState), m_iUnk64(13), m_pUnk8C(TNULL), m_fUnkE8(0.0f), m_pUnk50(TNULL),
      m_ppUnk54(TNULL), m_iUnk5C(0), m_iUnk60(0), m_pUnk68(TNULL), m_pUnk6C(TNULL), m_pUnk70(TNULL),
      m_iUnk88(0), m_fUnkE4(0.0f)
{
    Unk7F1CF844();
    Unk7F1CFB28();
}

TUnk7F1CF054::~TUnk7F1CF054()
{
    m_pUnk8C->RemoveFromParent();
    delete m_pUnk8C;
    m_pUnk6C->RemoveFromParent();
    delete m_pUnk6C;
    m_pUnk70->RemoveFromParent();
    delete m_pUnk70;
    m_pUnk68->RemoveFromParent();
    delete m_pUnk68;
    m_pUnk74->RemoveFromParent();
    delete m_pUnk74;
    for (TINT i = 0; i < m_iUnk5C; i++) {
        m_ppUnk58[i]->RemoveFromParent();
        m_ppUnk54[i]->RemoveFromParent();
        delete m_ppUnk54[i];
        delete m_ppUnk58[i];
    }
    delete[] m_ppUnk54;
    delete[] m_ppUnk58;
    m_pUnk50->RemoveFromParent();
    delete m_pUnk50;
}

void TUnk7F1CF054::Tick(TFLOAT a_fDeltaTime)
{
    Unk7F1CFEBC();
    switch (m_iUnk88) {
    case 0:
        m_fUnkE4 += a_fDeltaTime * 8.0f;
        if (!(m_fUnkE4 <= g_fUnk80197494)) {
            m_fUnkE4 = g_fUnk80197494;
            m_iUnk88 = 1;
            m_fUnkE8 = 0.0f;
            m_pUnk68->SetDimensions(m_fUnk80, m_fUnk84);
            m_pUnk50->SetDimensions(m_fUnk78, m_fUnk7C);
        } else {
            TUnk7F1CF054_Resize(this);
            m_pUnk68->m_uiFlags |= 1;
            m_pUnk50->m_uiFlags |= 1;
        }
        break;
    case 1:
        m_fUnkE8 += a_fDeltaTime * 4.0f;
        if (!(m_fUnkE8 <= 1.0f)) {
            m_fUnkE8 = 1.0f;
            m_iUnk88 = 2;
            m_fUnkE4 = 0.0f;
        }
        Unk7F1CFF98(m_fUnkE8);
        break;
    case 2:
        break;
    case 3:
        m_fUnkE8 -= a_fDeltaTime * 4.0f;
        if (!(m_fUnkE8 >= 0.0f)) {
            m_fUnkE8 = 0.0f;
            m_iUnk88 = 4;
            m_fUnkE4 = g_fUnk80197494;
        }
        Unk7F1CFF98(m_fUnkE8);
        break;
    case 4:
        m_fUnkE4 -= a_fDeltaTime * 8.0f;
        if (!(m_fUnkE4 >= 0.0f)) {
            m_fUnkE4 = 0.0f;
            m_iUnk88 = 5;
            m_fUnkE8 = 1.0f;
        }
        TUnk7F1CF054_Resize(this);
        break;
    case 5:
        break;
    }
    TUnkGUIElement::Tick(a_fDeltaTime);
}

// 6 instructions differ: the original sets up the update's constant before
// the loop counter in each case (lis, then li).
TBOOL TUnk7F1CF054::Unk11(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    const TFLOAT fDt = 0.01f;
    if (a_pEvent->m_eEventType == 0 && m_iUnk88 == 2) {
        switch (a_iCommand) {
        case 0x10:
        case 0x22: {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            TINT iCount = 1;
            do {
                ASoundManager::ms_pSingleton->Update(fDt);
            } while (--iCount);
            m_iUnk60--;
            if (m_iUnk60 < 0)
                m_iUnk60 = m_iUnk5C - 1;
            return TTRUE;
        }
        case 0x11:
        case 0x23: {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            TINT iCount = 1;
            do {
                ASoundManager::ms_pSingleton->Update(fDt);
            } while (--iCount);
            m_iUnk60++;
            if (m_iUnk60 >= m_iUnk5C)
                m_iUnk60 = 0;
            return TTRUE;
        }
        case 0xA: {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(5);
            TINT iCount = 1;
            m_iUnk64 = Unk14(m_iUnk60);
            do {
                ASoundManager::ms_pSingleton->Update(fDt);
            } while (--iCount);
            return TTRUE;
        }
        }
    }
    return TFALSE;
}

void TUnk7F1CF054::Unk7F1CF844()
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    m_pUnk68 = new TUnk7F21A4EC(0x646464FF, 0x053C41FF, 1, 0, (const TCHAR **)lbl_800A5004);
    pRoot->AddChildTail(m_pUnk68);
    m_pUnk68->m_iUnk30 = m_pUnk68->m_iUnk2C = 4;

    TFLOAT fMaxWidth = 0.0f;
    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(0x14B);
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956CC->GetWidth(wszText, 1.3f);
    fMaxWidth = TMath::Max(fMaxWidth, fWidth);
    m_pUnk6C = new TUnk7F2AE940();
    m_pUnk6C->SetFont(TUnk801956C0::ms_pUnk801956CC, fWidth);
    m_pUnk6C->SetText(wszText);
    m_pUnk6C->SetScale(1.3f);
    TFLOAT fTextWidth, fTextHeight;
    m_pUnk6C->GetDimensions(fTextWidth, fTextHeight);
    m_pUnk6C->SetColour(0x0BD87BFF);
    m_pUnk6C->m_iUnk30 = m_pUnk6C->m_iUnk2C = 1;
    m_pUnk68->m_pUnk9C->AddChildTail(m_pUnk6C);
    TFLOAT fHeight = TUnk801956C0::ms_pUnk801956CC->GetLineHeight() * 1.3f;
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnk6C);

    wszText = T2Locale::ms_pSingleton->GetString(0x14C);
    fWidth = TUnk801956C0::ms_pUnk801956C4->GetWidth(wszText, 0.75f);
    fMaxWidth = TMath::Max(fMaxWidth, fWidth);
    m_pUnk70 = new TUnk7F2AE940();
    m_pUnk70->SetFont(TUnk801956C0::ms_pUnk801956C4, fWidth);
    m_pUnk70->SetText(wszText);
    m_pUnk70->SetScale(0.75f);
    m_pUnk70->GetDimensions(fTextWidth, fTextHeight);
    m_pUnk70->SetColour(0x0BD87BFF);
    m_pUnk70->m_iUnk30 = m_pUnk70->m_iUnk2C = 7;
    m_pUnk68->m_pUnk9C->AddChildTail(m_pUnk70);
    fHeight += TUnk801956C0::ms_pUnk801956C4->GetLineHeight() * 0.75f;
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnk70);

    m_pUnk68->SetDimensions(fMaxWidth * 1.25f, fHeight * 2.3f);
}

void TUnk7F1CF054::Unk7F1CFB28()
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fX = 0.0f;
    m_pUnk50 = new TUnk7F21A4EC(0x646464FF, 0xFF, 1, 0, (const TCHAR **)lbl_800A5004);
    pRoot->AddChildTail(m_pUnk50);
    m_pUnk50->m_iUnk30 = m_pUnk50->m_iUnk2C = 4;
    TFLOAT fWidth, fHeight;
    m_pUnk68->GetDimensions(fWidth, fHeight);
    m_pUnk50->Unk7F2AC944(fX, fHeight + 25.0f, fX);
    pRoot->GetDimensions(fWidth, fHeight);
    m_pUnk50->SetDimensions(fWidth * 0.75f, 300.0f);

    TUnk7F2AECAC *pSection = T2GUITextureSectionManager::GetTextureSection("HighlightBar");
    m_pUnk74 = new TUnk7F2AE5C0();
    m_pUnk74->Unk7F2AE640(pSection->GetWidth(), pSection->GetHeight());
    m_pUnk74->Unk7F2AE710(pSection);
    m_pUnk74->m_iUnk30 = m_pUnk74->m_iUnk2C = 4;
    m_pUnk74->SetColour(0x1950557F);
}

void TUnk7F1CF054::Unk12()
{
    Unk7F1CFEBC();
    m_pUnk50->GetDimensions(m_fUnk78, m_fUnk7C);
    m_pUnk68->GetDimensions(m_fUnk80, m_fUnk84);
    TFLOAT fTotal = m_fUnk84 + m_fUnk7C;
    TFLOAT fBottom = 1.0f - m_fUnk84 / fTotal;
    TFLOAT fTop = 1.0f - m_fUnk7C / fTotal;
    TFLOAT fHalf = fTotal * 0.5f;
    m_pUnk68->Unk7F2AC944(0.0f, -fHalf * fBottom - 15.0f, 0.0f);
    m_pUnk50->Unk7F2AC944(0.0f, fHalf * fTop + 15.0f, 0.0f);
    m_pUnk68->m_uiFlags &= ~1;
    m_pUnk50->m_uiFlags &= ~1;
    TUnk7F203B2C *pPrompt = new TUnk7F203B2C(10, T2Locale::ms_pSingleton->GetString(0x60), 1.0f);
    m_pUnk8C = pPrompt;
    pPrompt->Unk7F203D2C();
    m_pUnk8C->m_iUnk30 = m_pUnk8C->m_iUnk2C = 7;
    m_pUnk8C->Unk7F2AC944(0.0f, 25.0f, 0.0f);
    m_pUnk50->AddChildTail(m_pUnk8C);
    m_oStack.Push(&m_pUnk8C);
    Unk7F1CFF98(0.0f);
}

void TUnk7F1CF054::Unk7F1CFEBC()
{
    if (m_iUnk88 == 2) {
        m_pUnk74->m_uiFlags |= 1;
        TFLOAT fWidth, fHeight;
        m_pUnk50->GetDimensions(fWidth, fHeight);
        m_pUnk74->RemoveFromParent();
        m_pUnk74->SetDimensions(fWidth * 0.8f, 40.0f);
        m_ppUnk58[m_iUnk60]->AddChildHead(m_pUnk74);
    } else {
        m_pUnk74->m_uiFlags &= ~1;
    }
}

void TUnk7F1CF054::Unk7F1CFF98(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < m_oStack.GetCount(); i++) {
        TUINT32 uiColour = (*m_oStack.At(i))->m_iUnk3C;
        TUINT32 uiR = uiColour >> 24;
        TUINT32 uiG = (uiColour >> 16) & 0xFF;
        TUINT32 uiB = (uiColour >> 8) & 0xFF;
        TINT iAlpha = TMath::Round(a_fAlpha * 255.0f);
        (*m_oStack.At(i))->m_iUnk3C = (uiR << 24) | (uiG << 16) | (uiB << 8) | iAlpha;
    }
}

// Included here, after TUnk7F1CF054's functions: the original's .rodata has
// its L"" (and a 1.0f, from an inline the linker stripped) only at this point.
#include "game/TUnk7F20EFA4.h"

static TSTRIPPED TFLOAT TUnk7F1CF054_StrippedOne() { return 1.0f; }

// The rows of upgrade texts in the frame (the two variants have the same
// code, each with its own table). fWidth's dead 0.0f start value puts 0.0f
// first in the constants and keeps its address in r16 for the loop's
// 0.0f. 5 instructions differ: two li's swap and one add's operands.
void TUnk7F1D06E4::Unk12()
{
    static const TINT s_aiTexts[4] = { 0x14D, 0x150, 0x14E, 0x14F };

    m_iUnk5C = 4;
    m_ppUnk54 = new TUnk7F2AE940 *[4];
    m_ppUnk58 = new TUnkGUIElement *[4];
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C8;
    TFLOAT fWidth = 0.0f;
    const TFLOAT fBorder = 4.0f;
    TFLOAT fY = 2.0f;
    TFLOAT fHeight = fBorder;
    TFLOAT fStep = 44.0f;
    for (TINT i = 0; i < m_iUnk5C; i++) {
        const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(s_aiTexts[i]);
        fWidth = pFont->GetWidth(wszText, 0.7f);
        m_ppUnk58[i] = new TUnkGUIElement();
        m_ppUnk58[i]->m_iUnk30 = m_ppUnk58[i]->m_iUnk2C = 1;
        m_ppUnk58[i]->Unk7F2AC944(0.0f, fY, 0.0f);
        m_ppUnk58[i]->SetDimensions(fWidth, fStep);
        m_pUnk50->m_pUnk9C->AddChildTail(m_ppUnk58[i]);
        m_ppUnk54[i] = new TUnk7F2AE940();
        m_ppUnk54[i]->SetFont(pFont, fWidth);
        m_ppUnk54[i]->SetText(wszText);
        m_ppUnk54[i]->SetScale(0.7f);
        m_ppUnk54[i]->SetColour(0x15E28FFF);
        m_ppUnk54[i]->m_iUnk30 = m_ppUnk54[i]->m_iUnk2C = 4;
        m_ppUnk58[i]->AddChildTail(m_ppUnk54[i]);
        m_oStack.Push((TUnkGUIElement *const *)&m_ppUnk54[i]);
        fY += fStep;
        fHeight += fStep;
    }
    TFLOAT fFrameWidth, fFrameHeight;
    m_pUnk50->Unk7F21AF44(fFrameWidth, fFrameHeight);
    TFLOAT fMenuWidth, fOldHeight;
    m_pUnk50->GetDimensions(fMenuWidth, fOldHeight);
    m_pUnk50->SetDimensions(fMenuWidth, fHeight + 2.0f + (fFrameHeight + fFrameHeight));
    TUnk7F1CF054::Unk12();
}

void TUnk7F1D0704::Unk12()
{
    static const TINT s_aiTexts[4] = { 0x14D, 0x150, 0x14E, 0x14F };

    m_iUnk5C = 4;
    m_ppUnk54 = new TUnk7F2AE940 *[4];
    m_ppUnk58 = new TUnkGUIElement *[4];
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C8;
    TFLOAT fWidth = 0.0f;
    const TFLOAT fBorder = 4.0f;
    TFLOAT fY = 2.0f;
    TFLOAT fHeight = fBorder;
    TFLOAT fStep = 44.0f;
    for (TINT i = 0; i < m_iUnk5C; i++) {
        const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(s_aiTexts[i]);
        fWidth = pFont->GetWidth(wszText, 0.7f);
        m_ppUnk58[i] = new TUnkGUIElement();
        m_ppUnk58[i]->m_iUnk30 = m_ppUnk58[i]->m_iUnk2C = 1;
        m_ppUnk58[i]->Unk7F2AC944(0.0f, fY, 0.0f);
        m_ppUnk58[i]->SetDimensions(fWidth, fStep);
        m_pUnk50->m_pUnk9C->AddChildTail(m_ppUnk58[i]);
        m_ppUnk54[i] = new TUnk7F2AE940();
        m_ppUnk54[i]->SetFont(pFont, fWidth);
        m_ppUnk54[i]->SetText(wszText);
        m_ppUnk54[i]->SetScale(0.7f);
        m_ppUnk54[i]->SetColour(0x15E28FFF);
        m_ppUnk54[i]->m_iUnk30 = m_ppUnk54[i]->m_iUnk2C = 4;
        m_ppUnk58[i]->AddChildTail(m_ppUnk54[i]);
        m_oStack.Push((TUnkGUIElement *const *)&m_ppUnk54[i]);
        fY += fStep;
        fHeight += fStep;
    }
    TFLOAT fFrameWidth, fFrameHeight;
    m_pUnk50->Unk7F21AF44(fFrameWidth, fFrameHeight);
    TFLOAT fMenuWidth, fOldHeight;
    m_pUnk50->GetDimensions(fMenuWidth, fOldHeight);
    m_pUnk50->SetDimensions(fMenuWidth, fHeight + 2.0f + (fFrameHeight + fFrameHeight));
    TUnk7F1CF054::Unk12();
}

TINT TUnk7F1D06E4::Unk14(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return 2;
    case 1:
        return 5;
    case 2:
        return 3;
    case 3:
        return 4;
    default:
        return 13;
    }
}

TINT TUnk7F1D0704::Unk14(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return 2;
    case 1:
        return 5;
    case 2:
        return 3;
    case 3:
        return 4;
    default:
        return 13;
    }
}

void TUnk7F1D0668::Push(TUnkGUIElement *const *a_ppElement)
{
    TINT iIndex = ++m_iLast;
    if (iIndex > 19)
        return;
    m_apElements[iIndex] = *a_ppElement;
}

TINT TUnk7F1D0668::GetCount()
{
    return m_iLast + 1;
}

TUnkGUIElement **TUnk7F1D0668::At(TINT a_iIndex)
{
    return &m_apElements[a_iIndex];
}

TINT TUnk7F1CF054::Unk13()
{
    return m_iUnk64;
}

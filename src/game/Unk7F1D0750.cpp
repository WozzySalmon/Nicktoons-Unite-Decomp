// Unit 0x7F1D0750-0x7F1D3A94: the upgrade prompt TUnk7F1D0750 and the weapon
// upgrade menu's lists (the class declarations are in
// include/game/AWeaponUpgradeInfoState.h and include/game/TUnk7F1D08E0.h).

#include <new>
#include "game/TUnk7F1D08E0.h"
#include "game/AWeaponUpgradeState.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D1C.h"
#include "toshi/TMath.h"

extern TCHAR lbl_800A5004[];

// The easing function the lists slide with (the cosine?).
TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");

static const TWCHAR ms_wszPercentD[] = { '%', 'd', 0 };
static const TWCHAR ms_wszDash[] = { '-', 0 };

// The colours (0xRRGGBBAA) and the float the lists share, built when the
// game starts.
TUINT32 g_uiUnk801974B8 __asm__("lbl_801974B8") = 0x808080FF;
TUINT32 g_uiUnk801974BC __asm__("lbl_801974BC") = 0x043B3EBF;
TFLOAT g_fUnk801974C0 __asm__("lbl_801974C0") = 0.0f;
TUINT32 g_uiUnk801974C4 __asm__("lbl_801974C4") = 0xFFFF00FF;
TUINT32 g_uiUnk801974C8 __asm__("lbl_801974C8") = 0xFFFF004C;

// --- TUnk7F1D0750 ---

TUnk7F1D0750::TUnk7F1D0750(AWeaponUpgradeState *a_pState, TINT a_iUnk)
    : TUnk7F1CEFE4(a_pState), m_iUnk50(13), m_iUnk90(g_oTheApp.m_unk70), m_iUnk94(0), m_iUnk98(a_iUnk),
      m_pUnk9C(TNULL), m_iUnkA0(0)
{
    Unk7F1D0874();
}

TUnk7F1D0750::~TUnk7F1D0750()
{
}

void TUnk7F1D0750::Unk7F1D07F8(TINT a_iUnk)
{
    if (a_iUnk != 0)
        m_iUnkA0 = 1;
    else
        m_iUnkA0 = 2;
}

void TUnk7F1D0750::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnkA0 != 0) {
        if (m_iUnkA0 == 1) {
            m_pUnk4C->Unk7F1D6B78(7);
        } else {
            m_pUnk4C->Unk7F1D6B78(m_iUnk98 != 0 ? 6 : 7);
        }
    }
}

void TUnk7F1D0750::Unk7F1D0874()
{
    AGoddardSaveState *pState = new AGoddardSaveState();
    m_pUnk9C = pState;
    pState->Unk7F1D77BC((TINT)this);
    TUnk7F0115C4::ms_pSingleton->Unk7F011918(m_pUnk9C);
}

TBOOL TUnk7F1D0750::Unk11()
{
    return TFALSE;
}

TINT TUnk7F1D0750::Unk13()
{
    return m_iUnk50;
}

// --- TUnk7F1D08E0 ---

TUnk7F1D08E0::TUnk7F1D08E0(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60,
                           TFLOAT a_fWidth, TFLOAT a_fHeight)
    : m_ppItems(TNULL), m_iCount(0), m_iUnk5C(a_iUnk5C), m_iUnk60(a_iUnk60), m_fWidth(a_fWidth),
      m_fHeight(a_fHeight), m_iUnk6C(a_iUnk6C), m_iUnk70(a_iUnk70), m_pUnk74(TNULL), m_pUnk78(TNULL),
      m_pUnk7C(TNULL), m_pUnk80(TNULL), m_pUnk84(TNULL), m_pUnk88(TNULL), m_pUnk8C(TNULL),
      m_pUnk98(TNULL), m_iUnk9C(0), m_pUnkA0(TNULL), m_iUnkB0(0), m_iUnkB4(0), m_iUnkB8(0),
      m_fUnkBC(0.0f), m_fUnkC0(0.0f), m_iUnkC4(0)
{
    for (TINT i = 1; i >= 0; i--)
        m_apUnk90[i] = TNULL;
}

TUnk7F1D08E0::~TUnk7F1D08E0()
{
    m_oStack.Clear();
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_ppItems[i])
            delete m_ppItems[i];
    }
    delete[] m_ppItems;

    if (m_pUnk84) {
        m_pUnk84->RemoveFromParent();
        delete m_pUnk84;
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_apUnk90[i]) {
            m_apUnk90[i]->RemoveFromParent();
            delete m_apUnk90[i];
        }
    }
    if (m_pUnk98) {
        m_pUnk98->RemoveFromParent();
        delete m_pUnk98;
    }
    if (m_pUnk88) {
        m_pUnk88->RemoveFromParent();
        delete m_pUnk88;
    }
    if (m_pUnk8C) {
        m_pUnk8C->RemoveFromParent();
        delete m_pUnk8C;
    }
    if (m_pUnkA0) {
        m_pUnkA0->RemoveFromParent();
        delete m_pUnkA0;
    }
    if (m_pUnk7C) {
        m_pUnk7C->RemoveFromParent();
        delete m_pUnk7C;
    }
    if (m_pUnk80) {
        m_pUnk80->RemoveFromParent();
        delete m_pUnk80;
    }
    if (m_pUnk74) {
        m_pUnk74->RemoveFromParent();
        delete m_pUnk74;
    }
    if (m_pUnk78) {
        m_pUnk78->RemoveFromParent();
        delete m_pUnk78;
    }
}


void TUnk7F1D08E0::SetTitle(const TWCHAR *a_wszText)
{
    TUnk7F2AE940 *pText = m_pUnk88;
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_iUnk5C = 1;
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C8->GetWidth(a_wszText, 0.6f);
    TUnk7F2AE940 *pText2 = m_pUnk88;
    pText2->m_fUnk34 = fWidth;
    pText2->m_iUnk5C = 1;
}

void TUnk7F1D08E0::SetHint(const TWCHAR *a_wszText)
{
    TUnk7F2AE940 *pText = m_pUnk8C;
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_iUnk5C = 1;
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C8->GetWidth(a_wszText, 0.6f);
    TUnk7F2AE940 *pText2 = m_pUnk8C;
    pText2->m_fUnk34 = fWidth;
    pText2->m_iUnk5C = 1;
}

void TUnk7F1D08E0::SetCaption(const TWCHAR *a_wszText)
{
    TUnk7F2AE940 *pText = m_pUnkA0;
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_iUnk5C = 1;
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C8->GetWidth(a_wszText, 0.6f);
    TUnk7F2AE940 *pText2 = m_pUnkA0;
    pText2->m_fUnk34 = fWidth;
    pText2->m_iUnk5C = 1;
}

TINT TUnk7F1D08E0::Unk7F1D16D0()
{
    if (Unk7F1D2654() != 4)
        return TUnk80195D1C::ms_pSingleton->Unk7F1C77F8(Unk7F1D2654());
    return 0;
}

void TUnk7F1D08E0::Unk7F1D1720()
{
    if (m_iUnkB8 == 5) {
        m_iUnkB8 = 3;
        m_fUnkBC = 0.0f;
        m_fUnkC0 = Unk7F1D2754();
        Unk7F1D1C88(1.0f);
    }
}

void TUnk7F1D1780::SetAlpha(TFLOAT a_fAlpha)
{
    TUINT32 uiColour = m_uiValue;
    TUINT32 uiR = uiColour >> 24;
    TUINT32 uiG = (uiColour >> 16) & 0xFF;
    TUINT32 uiB = (uiColour >> 8) & 0xFF;
    TINT iAlpha = TMath::Round(a_fAlpha * 255.0f);
    m_uiValue = (uiR << 24) | (uiG << 16) | (uiB << 8) | iAlpha;
}

void TUnk7F1D08E0::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk9C == 1) {
        TINT iLevel = Unk7F1D16D0();
        m_strUnkA4.Format(ms_wszPercentD, iLevel);
        SetCaption(m_strUnkA4.GetString(0));
        if (iLevel <= 0) {
            m_pUnkA0->m_iUnk3C = (TINT)(m_fUnkC0 * 255.0f) | 0xE5333300;
        } else {
            m_pUnkA0->m_iUnk3C = (TINT)(m_fUnkC0 * 255.0f) | 0xFFFF0000;
        }
        TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
        Unk7F1D260C(-1, pPlayers->Unk7F1C7440(Unk7F1D2654()));
        for (TINT i = 0; i < 2; i++)
            m_apUnk90[i]->Show();
    } else {
        SetCaption(TNULL);
        SetHint(ms_wszDash);
        m_pUnkA0->m_iUnk3C = 0xE53333FF;
        Unk7F1D260C(g_uiUnk801974B8, g_uiUnk801974BC);
        for (TINT i = 0; i < 2; i++)
            m_apUnk90[i]->m_uiFlags &= ~1;
    }
    m_pUnk98->m_uiFlags &= ~1;
    m_pUnk74->SetColourA(m_iUnk5C);
    m_pUnk74->SetColourB(m_iUnk60);
    TUnk7F1D1780 oColour;
    oColour.m_uiValue = m_iUnk60;
    oColour.SetAlpha(m_fUnkC0);
    for (TINT i = 0; i < m_iCount; i++)
        ((TUnkGUIElement *)m_ppItems[i])->m_iUnk3C = oColour.m_uiValue;
    if (m_iUnkC4 >= 0 && m_iUnkC4 < m_iCount)
        Unk7F1D20F0(m_iUnkC4);

    switch (m_iUnkB8) {
    case 0:
        m_fUnkBC += a_fDeltaTime * 8.0f;
        if (!(m_fUnkBC <= g_fUnk801974C0)) {
            m_fUnkBC = g_fUnk801974C0;
            m_iUnkB8 = 2;
            m_fUnkC0 = 0.0f;
            m_pUnk78->SetDimensions(m_fWidth, m_fHeight);
        } else {
            TFLOAT fOffset = (Unk7F312518(m_fUnkBC) - 0.9f) * m_fWidth * 0.75f;
            m_pUnk78->SetDimensions(m_fWidth + fOffset, m_fHeight + fOffset);
        }
        break;
    case 1:
        m_fUnkBC -= a_fDeltaTime * 8.0f;
        if (!(m_fUnkBC >= 0.0f)) {
            m_fUnkBC = 0.0f;
            m_iUnkB8 = 4;
            m_fUnkC0 = Unk7F1D2754();
        }
        {
            TFLOAT fOffset = (Unk7F312518(m_fUnkBC) - 0.9f) * m_fWidth * 0.75f;
            m_pUnk78->SetDimensions(m_fWidth + fOffset, m_fHeight + fOffset);
        }
        break;
    case 2:
        m_fUnkC0 += a_fDeltaTime * 4.0f;
        if (!(m_fUnkC0 <= Unk7F1D2754())) {
            m_fUnkC0 = Unk7F1D2754();
            m_iUnkB8 = 5;
            m_fUnkBC = 0.0f;
        }
        Unk7F1D1C88(m_fUnkC0);
        break;
    case 3:
        m_fUnkC0 -= a_fDeltaTime * 4.0f;
        if (!(m_fUnkC0 >= 0.0f)) {
            m_fUnkC0 = 0.0f;
            m_iUnkB8 = 1;
            m_fUnkBC = g_fUnk801974C0;
        }
        Unk7F1D1C88(m_fUnkC0);
        break;
    case 5:
        m_fUnkC0 = Unk7F1D2754();
        Unk7F1D1C88(m_fUnkC0);
        break;
    }
    for (TINT i = 0; i < m_iCount; i++)
        ((TUnkGUIElement *)m_ppItems[i])->Tick(a_fDeltaTime);
}

void TUnk7F1D08E0::Unk7F1D1C88(TFLOAT a_fAlpha)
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

void TUnk7F1D08E0::Unk7F1D20F0(TINT a_iIndex)
{
    TUINT32 uiColour = m_iUnk60;
    TUINT32 uiR = uiColour >> 24;
    TUINT32 uiG = (uiColour >> 16) & 0xFF;
    TUINT32 uiB = (uiColour >> 8) & 0xFF;
    TUINT32 uiA = uiColour & 0xFF;
    m_ppItems[a_iIndex]->Unk7F1D3588(TTRUE, ((uiR + 20) << 24) | ((uiG + 20) << 16) | ((uiB + 20) << 8) | uiA);
}

TBOOL TUnk7F1D08E0::IsOwner(const TInputInterface::InputEvent *a_pEvent)
{
    return m_iUnkB0 == (TINT)a_pEvent->m_pSource;
}

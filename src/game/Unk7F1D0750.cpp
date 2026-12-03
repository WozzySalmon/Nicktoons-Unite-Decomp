// Unit 0x7F1D0750-0x7F1D3A94: the upgrade prompt TUnk7F1D0750 and the weapon
// upgrade menu's lists (the class declarations are in
// include/game/AWeaponUpgradeInfoState.h and include/game/TUnk7F1D08E0.h).

#include <new>
#include "game/TUnk7F1D08E0.h"
#include "game/AWeaponUpgradeState.h"
#include "game/TUnk80195C40.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D1C.h"
#include "game/AWeaponGhostFist.h"
#include "game/ASoundManager.h"
#include "toshi/TMath.h"

extern TCHAR lbl_800A5004[];

// The easing function the lists slide with (the cosine?).
TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");

// A colour from its channels, as 0xRRGGBBAA.
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// The colours (0xRRGGBBAA) and the float the lists share, built when the
// game starts.
TUINT32 g_uiUnk801974B8 __asm__("lbl_801974B8") = MakeColour(0x80, 0x80, 0x80, 0xFF);
TUINT32 g_uiUnk801974BC __asm__("lbl_801974BC") = MakeColour(0x04, 0x3B, 0x3E, 0xBF);
TFLOAT g_fUnk801974C0 __asm__("lbl_801974C0") = lbl_801984C8 - 0.9f;
const TUINT32 g_uiUnk801974C4 __asm__("lbl_801974C4") = MakeColour(0xFF, 0xFF, 0x00, 0xFF);
const TUINT32 g_uiUnk801974C8 __asm__("lbl_801974C8") = MakeColour(0xFF, 0xFF, 0x00, 0x4C);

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

TBOOL TUnk7F1D0750::Unk11(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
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


extern TWCHAR lbl_80198208[];

void TUnk7F1D08E0::Unk7F1D0D3C(TUnkGUIElement *a_pParent, TBOOL a_bUnk)
{
    TINT iColourA = m_iUnk5C;
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    TINT iCharacter = pPlayers->GetPlayer(GetPlayerIndex())->m_iUnk314;
    TINT iColourB;
    if (iCharacter == 4) {
        iColourA = g_uiUnk801974B8;
        iColourB = g_uiUnk801974BC;
        m_iUnkB0 = 0;
        m_iUnk9C = 0;
    } else {
        pPlayers = TUnk80195D14::ms_pSingleton;
        m_iUnkB0 = pPlayers->m_aiControllers[GetPlayerIndex()];
        iColourB = pPlayers->Unk7F1C7440(iCharacter);
        m_iUnk9C = 1;
        m_iUnkB4 = 1;
    }

    m_pUnk78 = new TUnkGUIElement();
    a_pParent->AddChildTail(m_pUnk78);
    m_pUnk78->SetDimensions(m_fWidth, m_fHeight);
    m_pUnk78->m_iUnk30 = m_iUnk70;
    m_pUnk78->m_iUnk2C = m_iUnk6C;

    TUnk7F21A4EC_NoScale *pPicture = (TUnk7F21A4EC_NoScale *)TMalloc(sizeof(TUnk7F21A4EC));
    pPicture->Create(iColourA, iColourB, 0, 1, lbl_800A5004);
    m_pUnk74 = pPicture;
    m_pUnk78->AddChildTail(m_pUnk74);

    TUnk7F2AECAC *pEntry = Unk7F2AECAC(GetPictureName());
    m_pUnk84 = new TUnk7F2AE5C0();
    m_pUnk84->Unk7F2AE640((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    Unk7F2AE710(m_pUnk84, pEntry);
    m_pUnk84->m_iUnk30 = m_pUnk84->m_iUnk2C = 0;
    m_pUnk84->Unk7F2AC944(0.0f, -(TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C) * 0.25f, 0.0f);
    m_pUnk78->AddChildTail(m_pUnk84);

    m_pUnk7C = new TUnkGUIElement();
    m_pUnk7C->SetDimensions(m_fWidth - (TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08) - 20.0f, 80.0f);
    m_pUnk7C->m_iUnk30 = m_pUnk7C->m_iUnk2C = 2;
    m_pUnk7C->Unk7F2AC944(-13.0f, -7.0f, 0.0f);
    m_pUnk78->AddChildTail(m_pUnk7C);
    TFLOAT fWidth, fHeight;
    m_pUnk7C->GetDimensions(fWidth, fHeight);
    TFLOAT fListWidth = m_fWidth * 0.9f;

    m_pUnk80 = new TUnkGUIElement();
    m_pUnk80->SetDimensions(fListWidth, m_fHeight - fHeight);
    m_pUnk80->m_iUnk30 = m_pUnk80->m_iUnk2C = 1;
    TFLOAT fOffset = 15.0f;
    m_pUnk80->Unk7F2AC944(0.0f, fHeight - fOffset, 0.0f);
    m_pUnk78->AddChildTail(m_pUnk80);

    static const TWCHAR *s_wszUnk65 = T2Locale::ms_pSingleton->GetString(0x65);

    m_pUnk88 = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk88, TUnk801956C0::ms_pUnk801956C8, 10.0f);
    m_pUnk88->m_iUnk5C = 1;
    m_pUnk88->m_fUnk54 = 0.6f;
    m_pUnk88->m_iUnk30 = m_pUnk88->m_iUnk2C = 0;
    m_pUnk88->Unk7F2AC944(0.0f, fOffset, 0.0f);
    m_pUnk7C->AddChildTail(m_pUnk88);
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnk88);

    static const TWCHAR *s_wszUnk174 = T2Locale::ms_pSingleton->GetString(0x174);

    m_pUnk8C = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk8C, TUnk801956C0::ms_pUnk801956C8, 10.0f);
    m_pUnk8C->m_iUnk5C = 1;
    m_pUnk8C->m_fUnk54 = 0.6f;
    m_pUnk8C->m_iUnk30 = m_pUnk8C->m_iUnk2C = 6;
    m_pUnk8C->Unk7F2AC944(0.0f, -10.0f, 0.0f);
    m_pUnk8C->m_iUnk3C = MakeColour(0xFF, 0xFF, 0x00, 0xFF);
    m_pUnk7C->AddChildTail(m_pUnk8C);
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnk8C);

    m_strUnkA4.Format(TS16_LITERAL("\000%\000d\000"), 200);

    m_pUnkA0 = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnkA0, TUnk801956C0::ms_pUnk801956C8, 10.0f);
    m_pUnkA0->m_iUnk5C = 1;
    m_pUnkA0->m_fUnk54 = 0.6f;
    m_pUnkA0->m_iUnk30 = m_pUnkA0->m_iUnk2C = 8;
    m_pUnkA0->Unk7F2AC944(0.0f, -10.0f, 0.0f);
    m_pUnkA0->m_iUnk3C = MakeColour(0xFF, 0xFF, 0x00, 0xFF);
    m_pUnk7C->AddChildTail(m_pUnkA0);
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnkA0);

    TINT iAnchorA, iAnchorB;
    if (a_bUnk) {
        iAnchorA = 3;
        iAnchorB = 5;
    } else {
        iAnchorA = 5;
        iAnchorB = 3;
    }
    TUnk7F2AECAC *pIcon = Unk7F2AECAC("LocationIcon");
    TVector2 vUV0, vUV1, vUV2, vUV3;

    m_apUnk90[0] = new TUnk7F2AE5C0();
    m_apUnk90[0]->Unk7F2AE640((TFLOAT)(pIcon->m_iUnk10 - pIcon->m_iUnk08), (TFLOAT)(pIcon->m_iUnk14 - pIcon->m_iUnk0C));
    Unk7F2AE710(m_apUnk90[0], pIcon);
    m_apUnk90[0]->m_iUnk30 = iAnchorB;
    m_apUnk90[0]->m_iUnk2C = iAnchorA;
    m_pUnk78->AddChildTail(m_apUnk90[0]);
    m_oStack.Push((TUnkGUIElement *const *)&m_apUnk90[0]);
    m_apUnk90[0]->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    m_apUnk90[0]->Unk7F2AE6CC(&vUV2, &vUV3, &vUV0, &vUV1);

    m_apUnk90[1] = new TUnk7F2AE5C0();
    m_apUnk90[1]->Unk7F2AE640((TFLOAT)(pIcon->m_iUnk10 - pIcon->m_iUnk08), (TFLOAT)(pIcon->m_iUnk14 - pIcon->m_iUnk0C));
    Unk7F2AE710(m_apUnk90[1], pIcon);
    m_apUnk90[1]->m_iUnk30 = iAnchorB;
    m_apUnk90[1]->m_iUnk2C = iAnchorA;
    m_pUnk78->AddChildTail(m_apUnk90[1]);
    m_oStack.Push((TUnkGUIElement *const *)&m_apUnk90[1]);

    m_pUnk98 = new TUnk7F2AE940();
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C4;
    Unk7F2AE9D0(m_pUnk98, pFont, pFont->GetWidth(lbl_80198208, 1.0f));
    m_pUnk98->m_iUnk5C = 1;
    m_pUnk98->m_pUnk4C = lbl_80198208;
    m_pUnk98->m_iUnk30 = iAnchorB;
    m_pUnk98->m_iUnk2C = iAnchorA;
    m_pUnk78->AddChildTail(m_pUnk98);
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnk98);

    Unk5();
    Unk7F1D1D40(m_iUnkC4);
    Unk7F1D1C88(0.0f);
    SetTitle(GetTitle());
    SetHint(Unk7F1D2688());
    SetCaption(m_strUnkA4.GetString(0));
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
        m_strUnkA4.Format(TS16_LITERAL("\000%\000d\000"), iLevel);
        SetCaption(m_strUnkA4.GetString(0));
        if (iLevel <= 0) {
            m_pUnkA0->m_iUnk3C = MakeColour(0xE5, 0x33, 0x33, (TINT)(m_fUnkC0 * 255.0f));
        } else {
            m_pUnkA0->m_iUnk3C = MakeColour(0xFF, 0xFF, 0, (TINT)(m_fUnkC0 * 255.0f));
        }
        TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
        Unk7F1D260C(-1, pPlayers->Unk7F1C7440(Unk7F1D2654()));
        for (TINT i = 0; i < 2; i++)
            m_apUnk90[i]->Show();
    } else {
        SetCaption(TNULL);
        SetHint(TS16_LITERAL("\000-\000"));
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
    case 2:
        m_fUnkC0 += a_fDeltaTime * 4.0f;
        if (!(m_fUnkC0 <= Unk7F1D2754())) {
            m_fUnkC0 = Unk7F1D2754();
            m_iUnkB8 = 5;
            m_fUnkBC = 0.0f;
        }
        Unk7F1D1C88(m_fUnkC0);
        break;
    case 5:
        m_fUnkC0 = Unk7F1D2754();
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
    case 4:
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

void TUnk7F1D08E0::Unk7F1D1D40(TINT a_iSelected)
{
    for (TINT i = 0; i < m_iCount; i++) {
        TUnkGUIElement *pItem = (TUnkGUIElement *)m_ppItems[i];
        pItem->RemoveFromParent();
        m_ppItems[i]->Unk7F1D3588(TFALSE, 0);
    }

    TINT iSelected = a_iSelected;
    if (iSelected >= m_iCount - 1)
        a_iSelected = m_iCount - 2;
    TFLOAT fWidth, fHeight;
    m_pUnk80->GetDimensions(fWidth, fHeight);
    fHeight = 0.0f;
    TFLOAT fY = -8.0f;
    TFLOAT fArrowWidth, fArrowHeight;
    m_pUnk98->GetDimensions(fArrowWidth, fArrowHeight);
    const TFLOAT fStep = 50.0f;
    TINT k = 0;
    for (TINT j = a_iSelected; j <= a_iSelected + 1 && j < m_iCount; j++, k++) {
        TUnkGUIElement *pItem = (TUnkGUIElement *)m_ppItems[j];
        pItem->m_iUnk30 = pItem->m_iUnk2C = 0;
        ((TUnkGUIElement *)m_ppItems[j])->SetDimensions(fWidth, 48.0f);
        ((TUnkGUIElement *)m_ppItems[j])->Unk7F2AC944(0.0f, fHeight, 0.0f);
        m_pUnk80->AddChildTail((TUnkGUIElement *)m_ppItems[j]);
        m_apUnk90[k]->Unk7F2AC944(0.0f, fY, 0.0f);
        fHeight += fStep;
        fY += fArrowHeight + fStep;
    }
    const TFLOAT *pfRect = (const TFLOAT *)&m_apUnk90[0]->m_oTransform;
    fWidth = pfRect[4];
    fHeight = pfRect[5];
    fY = m_apUnk90[1]->m_oTransform.m_aVectors[2].y;
    m_pUnk98->Unk7F2AC944(0.0f, fY - (fHeight + fY) * 0.5f - fArrowHeight, 0.0f);
    m_pUnk98->m_iUnk58 = 1;

    static TUINT32 s_uiColourA = MakeColour(0xFF, 0xFF, 0xFF, 0xFF);
    static TUINT32 s_uiColourB = MakeColour(0x33, 0x33, 0x33, 0x7F);

    if (a_iSelected == 0) {
        TBOOL bFound = TFALSE;
        for (TINT i = 1; i < m_iCount; i++) {
            if (m_ppItems[i]->Unk7F1D39B8()) {
                bFound = TTRUE;
                break;
            }
        }
        TUINT32 uiColour = s_uiColourB;
        m_apUnk90[0]->m_iUnk3C = s_uiColourB;
        if (bFound)
            uiColour = s_uiColourA;
        m_apUnk90[1]->m_iUnk3C = uiColour;
    } else if (a_iSelected == m_iCount - 1 || a_iSelected == m_iCount - 2) {
        TBOOL bFound = TFALSE;
        for (TINT i = m_iCount - 1; i >= 0; i--) {
            if (m_ppItems[i]->Unk7F1D39B8()) {
                bFound = TTRUE;
                break;
            }
        }
        TUINT32 uiColour = s_uiColourB;
        m_apUnk90[1]->m_iUnk3C = s_uiColourB;
        if (bFound)
            uiColour = s_uiColourA;
        m_apUnk90[0]->m_iUnk3C = uiColour;
    } else {
        m_apUnk90[1]->m_iUnk3C = s_uiColourA;
        m_apUnk90[0]->m_iUnk3C = s_uiColourA;
    }
    m_pUnk98->m_iUnk3C = -1;
    Unk7F1D20F0(iSelected);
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
    TINT iSource = (TINT)a_pEvent->m_pSource;
    return m_iUnkB0 == iSource;
}

TBOOL TUnk7F1D08E0::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (IsOwner(a_pEvent)) {
        if (a_pEvent->m_eEventType == 0 || a_pEvent->m_eEventType == 2) {
            if (m_iUnk9C == 1 && m_iUnkB8 == 5) {
                switch (a_iCommand) {
                case 0x11: {
                    TBOOL bMoved = TFALSE;
                    TINT iOld = m_iUnkC4;
                    if (iOld < m_iCount - 1) {
                        while (TTRUE) {
                            m_iUnkC4++;
                            if (m_iUnkC4 >= m_iCount) {
                                m_iUnkC4 = iOld;
                                break;
                            }
                            if (m_ppItems[m_iUnkC4]->Unk7F1D39B8()) {
                                bMoved = TTRUE;
                                break;
                            }
                        }
                        Unk7F1D1D40(m_iUnkC4);
                    }
                    if (bMoved)
                        ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
                    else
                        ASoundManager::ms_pSingleton->Unk7F03CBE8(1);
                    return TTRUE;
                }
                case 0x10: {
                    TBOOL bMoved = TFALSE;
                    TINT iOld = m_iUnkC4;
                    if (iOld > 0) {
                        while (TTRUE) {
                            m_iUnkC4--;
                            if (m_iUnkC4 < 0) {
                                m_iUnkC4 = iOld;
                                break;
                            }
                            if (m_ppItems[m_iUnkC4]->Unk7F1D39B8()) {
                                bMoved = TTRUE;
                                break;
                            }
                        }
                        Unk7F1D1D40(m_iUnkC4);
                    }
                    if (bMoved)
                        ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
                    else
                        ASoundManager::ms_pSingleton->Unk7F03CBE8(1);
                    return TTRUE;
                }
                case 0xA: {
                    if (!m_ppItems[m_iUnkC4]->Unk7F1D3094(0xA)) {
                        ASoundManager::ms_pSingleton->Unk7F03CBE8(1);
                        return TTRUE;
                    }
                    TFLOAT fRepeat = 0.1f;
                    a_pEvent->StartRepeat(0.5f, fRepeat);
                    ASoundManager::ms_pSingleton->Unk7F03CBE8(5);
                    for (TINT i = 0; i < m_iCount; i++)
                        m_ppItems[i]->Unk7F1D3274();
                    return TTRUE;
                }
                case 7:
                    Unk7F1D243C();
                    ASoundManager::ms_pSingleton->Unk7F03CBE8(5);
                    return TTRUE;
                case 0x3F: {
                    TUnk7F1D2778 *pItem = m_ppItems[m_iUnkC4];
                    TINT iWeapon = pItem->m_iUnk9C;
                    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
                    if (pManager->Unk7F196290(TUnk80195C40::Unk7F196500(iWeapon), iWeapon) != 2) {
                        AWeaponUpgradeInfoState *pInfo = new AWeaponUpgradeInfoState();
                        pInfo->Unk7F1D5854(iWeapon, m_ppItems[m_iUnkC4]->m_strUnkA8.m_pBuffer);
                        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pInfo);
                        return TTRUE;
                    }
                    break;
                }
                }
            }
        }
    }
    return TFALSE;
}

void TUnk7F1D08E0::Unk7F1D243C()
{
    m_pUnk74->SetColourA(g_uiUnk801974B8);
    m_pUnk74->SetColourB(g_uiUnk801974BC);
    m_ppItems[m_iUnkC4]->Unk7F1D3588(TFALSE, 0);
    m_iUnkB0 = 0;
    m_iUnkB4 = 0;
    m_iUnk9C = 2;
    for (TINT i = 0; i < m_iCount; i++) {
        m_ppItems[i]->m_iUnkA0 = 1;
        m_ppItems[i]->Unk7F1D3274();
    }
}

void TUnk7F1D08E0::Unk7F1D24F0(TINT a_iController)
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    m_iUnkB0 = a_iController;
    m_iUnkB4 = 1;
    m_iUnk9C = 1;
    TINT iCharacter = pPlayers->Unk7F1C6990(a_iController);
    m_pUnk74->SetColourA(m_iUnk5C);
    m_pUnk74->SetColourB(pPlayers->Unk7F1C7440(iCharacter));
    m_iUnkC4 = 0;
    for (TINT i = 0; i < m_iCount; i++) {
        m_ppItems[i]->m_iUnkA0 = 0;
        m_ppItems[i]->Unk7F1D3274();
    }
    Unk7F1D1D40(m_iUnkC4);
    SetTitle(GetTitle());
    SetHint(Unk7F1D2688());
    SetCaption(m_strUnkA4.GetString(0));
}

void TUnk7F1D08E0::Unk7F1D260C(TINT a_iColourA, TINT a_iColourB)
{
    m_iUnk60 = a_iColourB;
    m_iUnk5C = a_iColourA;
    m_pUnk74->SetColourA(m_iUnk5C);
    m_pUnk74->SetColourB(m_iUnk60);
}

TINT TUnk7F1D08E0::Unk7F1D2654()
{
    if (m_iUnkB0 != 0)
        return TUnk80195D14::ms_pSingleton->Unk7F1C6990(m_iUnkB0);
    return 4;
}

const TWCHAR *TUnk7F1D08E0::Unk7F1D2688()
{
    switch (Unk7F1D2654()) {
    case 0:
        return T2Locale::ms_pSingleton->GetString(0x174);
    case 1:
        return T2Locale::ms_pSingleton->GetString(0x175);
    case 2:
        return T2Locale::ms_pSingleton->GetString(0x176);
    case 3:
        return T2Locale::ms_pSingleton->GetString(0x177);
    case 4:
    default:
        return TS16_LITERAL("\000-\000");
    }
}

TBOOL TUnk7F1D08E0::Unk7F1D271C()
{
    return m_ppItems[m_iUnkC4]->Unk7F1D2A54() == 0;
}

TFLOAT TUnk7F1D08E0::Unk7F1D2754()
{
    if (m_iUnk9C == 1)
        return 1.0f;
    return 0.5f;
}

// --- TUnk7F1D2778 ---

TUnk7F1D2778::TUnk7F1D2778(TUnk7F1D08E0 *a_pOwner)
    : m_pUnk4C(TNULL), m_pUnk50(TNULL), m_pUnk54(TNULL), m_pUnk58(TNULL), m_fUnk8C(0.0f),
      m_iUnkA0(0), m_pUnkA4(a_pOwner), m_iUnkB4(0), m_iUnkB8(0)
{
    for (TINT i = 0; i < 3; i++) {
        m_apUnk5C[i] = TNULL;
        m_apUnk68[i] = TNULL;
    }
}

TUnk7F1D2778::~TUnk7F1D2778()
{
    if (m_pUnk4C) {
        m_pUnk4C->RemoveFromParent();
        delete m_pUnk4C;
    }
    if (m_pUnk54) {
        m_pUnk54->RemoveFromParent();
        delete m_pUnk54;
    }
    if (m_pUnk50) {
        m_pUnk50->RemoveFromParent();
        delete m_pUnk50;
    }
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        delete m_pUnk58;
    }
    for (TINT i = 0; i < 3; i++) {
        if (m_apUnk5C[i]) {
            m_apUnk5C[i]->RemoveFromParent();
            delete m_apUnk5C[i];
        }
        if (m_apUnk68[i]) {
            m_apUnk68[i]->RemoveFromParent();
            delete m_apUnk68[i];
        }
    }
}

TBOOL TUnk7F1D2778::Unk7F1D2A54()
{
    return m_iUnkB8 > 2;
}

extern const TWCHAR *g_pwszUnk80195D20 __asm__("lbl_80195D20");
extern const TWCHAR *g_pwszUnk80195D24 __asm__("lbl_80195D24");

void TUnk7F1D2778::Create(TINT a_iText, const TCHAR *a_szName, TINT a_iUnk9C, TINT a_iUnkA0)
{
    m_iUnkA0 = a_iUnkA0;
    m_iUnk9C = a_iUnk9C;
    m_strUnkA8 = a_szName;
    TUnk7F2AECAC *pEntry = Unk7F2AECAC(a_szName);

    m_pUnk54 = new TUnk7F2AE5C0();
    m_pUnk54->Unk7F2AE640((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnk54->m_iUnk30 = m_pUnk54->m_iUnk2C = 3;
    Unk7F2AE710(m_pUnk54, pEntry);
    AddChildTail(m_pUnk54);

    const TWCHAR *wszName = T2Locale::ms_pSingleton->GetString(a_iText);
    m_pUnk4C = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk4C, TUnk801956C0::ms_pSingleton, 10.0f);
    m_pUnk4C->m_iUnk5C = 1;
    m_pUnk4C->m_fUnk54 = 0.75f;
    m_pUnk4C->m_iUnk30 = 6;
    m_pUnk4C->m_iUnk2C = 3;
    m_pUnk4C->Unk7F2AC944((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08) * 0.5f, 0.0f, 0.0f);
    m_pUnk4C->m_iUnk3C = -1;
    if (Unk7F1D39B8()) {
        m_pUnk4C->m_iUnk5C = 1;
        m_pUnk4C->m_pUnk4C = (void *)wszName;
    } else {
        m_pUnk4C->m_iUnk5C = 1;
        m_pUnk4C->m_pUnk4C = (void *)g_pwszUnk80195D24;
    }
    m_pUnk4C->m_iUnk58 = 0;
    TFLOAT fWidth = TUnk801956C0::ms_pSingleton->GetWidth(wszName, 0.75f);
    TFLOAT fWidthB = TUnk801956C0::ms_pSingleton->GetWidth(g_pwszUnk80195D20, 0.75f);
    m_pUnk4C->m_iUnk5C = 1;
    m_pUnk4C->m_fUnk34 = TMath::Min(fWidth, fWidthB);
    AddChildTail(m_pUnk4C);

    TUnk7F2AECAC *pBar = Unk7F2AECAC("WeaponProgressBar");
    TFLOAT fX = (TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08) + 8.0f;
    TFLOAT fLeft = 0.0f;
    for (TINT i = 0; i < 3; i++) {
        m_apUnk5C[i] = new TUnk7F2AE5C0();
        m_apUnk5C[i]->Unk7F2AE640(40.0f, 12.0f);
        Unk7F2AE710(m_apUnk5C[i], pBar);
        m_apUnk5C[i]->m_iUnk30 = m_apUnk5C[i]->m_iUnk2C = 3;
        m_apUnk5C[i]->Unk7F2AC944(fX + 2.0f, 8.0f, 0.0f);
        m_apUnk5C[i]->m_iUnk3C = g_uiUnk801974C4;
        m_aUnk74[i].x = 40.0f;
        m_aUnk74[i].y = 12.0f;

        m_apUnk68[i] = new TUnk7F2AE5C0();
        m_apUnk68[i]->Unk7F2AE640(44.0f, 16.0f);
        Unk7F2AE710(m_apUnk68[i], pBar);
        m_apUnk68[i]->m_iUnk30 = m_apUnk68[i]->m_iUnk2C = 3;
        m_apUnk68[i]->Unk7F2AC944(fX, 8.0f, 0.0f);
        m_apUnk68[i]->m_iUnk3C = g_uiUnk801974C8;
        fX += 46.0f;
        AddChildTail(m_apUnk5C[i]);
        AddChildTail(m_apUnk68[i]);
    }
    m_strUnk90.Format(TS16_LITERAL("\000-\000"));

    m_pUnk50 = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk50, TUnk801956C0::ms_pUnk801956C8, 10.0f);
    m_pUnk50->m_iUnk5C = 1;
    m_pUnk50->m_fUnk54 = 0.75f;
    m_pUnk50->m_iUnk30 = 5;
    m_pUnk50->m_iUnk2C = 5;
    m_pUnk50->m_iUnk3C = -1;
    m_pUnk50->m_iUnk58 = 1;
    m_pUnk50->m_pUnk4C = (void *)m_strUnk90.GetString(0);
    m_pUnk50->m_iUnk5C = 1;
    TFLOAT fTextWidth = TUnk801956C0::ms_pUnk801956C8->GetWidth(m_strUnk90.GetString(0), 0.75f);
    m_pUnk50->m_fUnk34 = fTextWidth;
    m_pUnk50->m_iUnk5C = 1;
    AddChildTail(m_pUnk50);

    TINT iWeapon = m_iUnk9C;
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    m_iUnkB8 = pManager->Unk7F196290(TUnk80195C40::Unk7F196500(iWeapon), iWeapon) + 1;
    m_iUnkB4 = m_iUnkB8;
    Unk7F1D3274();

    TUnk7F2AECAC *pHighlight = Unk7F2AECAC("HighlightBar");
    m_pUnk58 = new TUnk7F2AE5C0();
    m_pUnk58->Unk7F2AE640((TFLOAT)(pHighlight->m_iUnk10 - pHighlight->m_iUnk08), (TFLOAT)(pHighlight->m_iUnk14 - pHighlight->m_iUnk0C));
    Unk7F2AE710(m_pUnk58, pHighlight);
    m_pUnk58->m_iUnk30 = m_pUnk58->m_iUnk2C = 4;
    if (m_iUnkA0 == 0)
        m_pUnk58->m_uiFlags |= 1;
    else
        m_pUnk58->m_uiFlags &= ~1;
    AddChildHead(m_pUnk58);
    TFLOAT fW, fH;
    GetDimensions(fW, fH);
    SetDimensions(fW, 48.0f);
}

TBOOL TUnk7F1D2778::Unk7F1D3094(TINT a_iAmount)
{
    if (m_iUnkB8 <= 2) {
        TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
        TINT iTotal = pManager->Unk7F196594(m_iUnk9C, m_iUnkB8);
        TINT iWeapon = m_iUnk9C;
        TUnk80195C40 *pManager2 = TUnk80195C40::ms_pSingleton;
        TINT iHave = pManager2->Unk7F19624C(TUnk80195C40::Unk7F196500(iWeapon), iWeapon);
        a_iAmount = TMath::Min(a_iAmount, iTotal - iHave);
        TINT iAvailable = m_pUnkA4->Unk7F1D16D0();
        a_iAmount = TMath::Min(a_iAmount, iAvailable);
        if (a_iAmount > 0) {
            TUnk80195C40 *pManager3 = TUnk80195C40::ms_pSingleton;
            TINT iNow = pManager3->Unk7F19643C(m_pUnkA4->GetPlayerIndex(), m_iUnk9C, a_iAmount);
            TUnk80195D1C *pCoins = TUnk80195D1C::ms_pSingleton;
            pCoins->Unk7F1C779C(m_pUnkA4->Unk7F1D2654(), a_iAmount);
            if (iNow >= iTotal) {
                TUnk80195C40 *pManager4 = TUnk80195C40::ms_pSingleton;
                pManager4->Unk7F1963E8(m_pUnkA4->GetPlayerIndex(), m_iUnk9C, 0);
                TUnk80195C40 *pManager5 = TUnk80195C40::ms_pSingleton;
                pManager5->Unk7F1964AC(m_pUnkA4->GetPlayerIndex(), m_iUnk9C, m_iUnkB8);
                m_iUnkB8 = m_iUnkB8 + 1;
                ASoundManager::ms_pSingleton->Unk7F03CBE8(0xAA);
                TInputDevice *pDevice = (TInputDevice *)m_pUnkA4->m_iUnkB0;
                if (pDevice)
                    pDevice->StopAllRepeats();
            }
            Unk7F1D3274();
            return TTRUE;
        }
    }
    return TFALSE;
}

void TUnk7F1D2778::Unk7F1D3274()
{
    const TWCHAR *pText;
    TINT iShown;
    if ((TUINT32)m_iUnkB8 <= 2) {
        TINT i = 0;
        for (i = 0; i < m_iUnkB8; i++) {
            m_apUnk5C[i]->SetDimensions(m_aUnk74[i].x, m_aUnk74[i].y);
            m_apUnk5C[i]->m_iUnk3C = g_uiUnk801974C4;
            m_apUnk68[i]->m_iUnk3C = g_uiUnk801974C8;
        }
        TINT iTotal = TUnk80195C40::ms_pSingleton->Unk7F196594(m_iUnk9C, m_iUnkB8);
        TINT iHave = TUnk80195C40::ms_pSingleton->Unk7F19624C(m_pUnkA4->GetPlayerIndex(), m_iUnk9C);
        TFLOAT fRatio = (TFLOAT)iHave / (TFLOAT)iTotal;
        if (i <= 2) {
            m_apUnk5C[i]->SetDimensions(m_aUnk74[i].x * fRatio, m_aUnk74[i].y);
            TUnk7F1D1780 oColour;
            oColour.m_uiValue = g_uiUnk801974C4;
            oColour.SetAlpha(0.5f);
            m_apUnk5C[i]->m_iUnk3C = oColour.m_uiValue;
            m_apUnk68[i]->m_iUnk3C = g_uiUnk801974C8;
        }
        TINT iRemaining = iTotal - iHave;
        for (i++; i <= 2; i++) {
            m_apUnk5C[i]->SetDimensions(0.0f, m_aUnk74[i].y);
            m_apUnk68[i]->m_iUnk3C = g_uiUnk801974C8;
        }
        if (Unk7F1D39B8())
            m_strUnk90.Format(TS16_LITERAL("\000%\000d\000"), iRemaining);
        else
            m_strUnk90.Format(TS16_LITERAL("\000?\000?\000?\000"));
        pText = m_strUnk90.GetString(0);
        iShown = 1;
    } else {
        for (TINT i = 0; i <= 2; i++)
            m_apUnk5C[i]->SetDimensions(m_aUnk74[i].x, m_aUnk74[i].y);
        m_strUnk90.Format(TS16_LITERAL("\000\000"));
        pText = m_strUnk90.GetString(0);
        iShown = 1;
    }
    TUnk7F2AE940 *pLabel = m_pUnk50;
    pLabel->m_pUnk4C = (void *)pText;
    pLabel->m_iUnk5C = iShown;
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C8->GetWidth(m_strUnk90.GetString(0), 0.75f);
    pLabel = m_pUnk50;
    pLabel->m_iUnk5C = iShown;
    pLabel->m_fUnk34 = fWidth;
}

void TUnk7F1D2778::Unk7F1D3588(TBOOL a_bSelected, TUINT32 a_uiColour)
{
    if (m_pUnk58) {
        TBOOL bShow = TFALSE;
        if (a_bSelected)
            bShow = m_iUnkA0 == 0;
        m_pUnk58->SetFlag(1, bShow);
        if (a_bSelected && m_iUnkA0 == 0) {
            TFLOAT fWidth, fHeight;
            GetDimensions(fWidth, fHeight);
            m_pUnk58->SetDimensions(fWidth, fHeight);
            m_pUnk58->m_iUnk3C = a_uiColour;
            m_fUnk8C = 0.0f;
        } else {
            m_fUnk8C = 0.0f;
        }
    }
}

// Pack the channels into 0xRRGGBBAA (they are passed by reference, so the
// locals sit in memory and are read back a byte at a time).
static inline TUINT32 PackColour(const TINT &a_riR, const TINT &a_riG, const TINT &a_riB, TINT a_iA)
{
    return ((TUINT8)a_riR << 24) | ((TUINT8)a_riG << 16) | ((TUINT8)a_riB << 8) | a_iA;
}

static inline TUINT32 PackColourRef(const TINT &a_riR, const TINT &a_riG, const TINT &a_riB, const TINT &a_riA)
{
    return ((TUINT8)a_riR << 24) | ((TUINT8)a_riG << 16) | ((TUINT8)a_riB << 8) | (TUINT8)a_riA;
}

void TUnk7F1D2778::Render()
{
    TINT iR, iG, iB, iAlphaChild, iAlpha;
    TUINT32 uiColour = m_iUnk3C;
    iR = uiColour >> 24;
    iG = (uiColour >> 16) & 0xFF;
    iB = (uiColour >> 8) & 0xFF;
    iAlpha = uiColour & 0xFF;
    if (!Unk7F1D39B8())
        iAlpha >>= 2;

    for (TUnkGUIElement *pChild = GetFirstChild(); pChild; pChild = GetNextChild(pChild)) {
        TUINT32 uiChild = pChild->m_iUnk3C;
        iR = uiChild >> 24;
        iG = (uiChild >> 16) & 0xFF;
        iB = (uiChild >> 8) & 0xFF;
        iAlphaChild = uiChild & 0xFF;
        pChild->m_iUnk3C = PackColour(iR, iG, iB, iAlpha);
    }
    Unk7F1D3274();
    for (TINT i = 0; i < 3; i++) {
        TUINT32 uiA = m_apUnk5C[i]->m_iUnk3C;
        iR = uiA >> 24;
        iG = (uiA >> 16) & 0xFF;
        iB = (uiA >> 8) & 0xFF;
        iAlphaChild = uiA & 0xFF;
        m_apUnk5C[i]->m_iUnk3C = PackColourRef(iR, iG, iB, TMath::Min(iAlphaChild, iAlpha));

        TUINT32 uiB = m_apUnk68[i]->m_iUnk3C;
        iR = uiB >> 24;
        iG = (uiB >> 16) & 0xFF;
        iB = (uiB >> 8) & 0xFF;
        iAlphaChild = uiB & 0xFF;
        m_apUnk68[i]->m_iUnk3C = PackColourRef(iR, iG, iB, TMath::Min(iAlphaChild, iAlpha));
    }
    TFLOAT fAlpha = iAlpha * 0.003921569f;
    if (m_iUnkA0 != 0)
        m_pUnk50->m_iUnk3C = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(fAlpha * 255.0f));
    else
        m_pUnk50->m_iUnk3C = MakeColour(0xFF, 0xFF, 0, (TINT)(fAlpha * 255.0f));
    TUnkGUIElement::Render();
}

void TUnk7F1D2778::Tick(TFLOAT a_fDeltaTime)
{
    TUnk7F2AE5C0 *pElement = m_pUnk58;
    if (pElement->IsVisible() && m_iUnkA0 == 0) {
        m_fUnk8C += a_fDeltaTime * 4.0f;
        TMath::NormaliseAngle(m_fUnk8C);
    } else {
        m_fUnk8C = 0.0f;
    }
    TUnkGUIElement::Tick(a_fDeltaTime);
}

TBOOL TUnk7F1D2778::Unk7F1D39B8()
{
    TINT iWeapon = m_iUnk9C;
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    return pManager->Unk7F19620C(TUnk80195C40::Unk7F196500(iWeapon), iWeapon);
}

void TUnk7F1D0668::Clear()
{
    m_iLast = -1;
}

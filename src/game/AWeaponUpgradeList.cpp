// Unit 0x7F1D08E0-0x7F1D3A94: the weapon upgrade menu's lists (the class
// declarations are in include/game/AWeaponUpgradeInfoState.h and
// include/game/AWeaponUpgradeList.h).
#include <new>
#include "toshi/TColor.h"
#include "toshi/TRenderName.h"
#include "game/AWeaponUpgradeList.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AWeaponManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerManager.h"
#include "game/ATokenManager.h"
#include "game/AWeaponGhostFist.h"
#include "game/ASoundManager.h"
#include "toshi/TMath.h"

extern TCHAR g_apszFrameStyle[];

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

TFLOAT g_fUnk801974C0 __asm__("lbl_801974C0") = g_fPi - 0.9f;

const TUINT32 g_uiUnk801974C4 __asm__("lbl_801974C4") = MakeColour(0xFF, 0xFF, 0x00, 0xFF);

const TUINT32 g_uiUnk801974C8 __asm__("lbl_801974C8") = MakeColour(0xFF, 0xFF, 0x00, 0x4C);

// The one-character string { 0x017D, 0 } in .sdata2: declared with its size,
// it is reached through r13 like the original.
extern TWCHAR lbl_80198208[2];

// Pack the channels into 0xRRGGBBAA (they are passed by reference, so the
// locals sit in memory and are read back a byte at a time).
static inline TUINT32 PackColour(const TINT &a_riR, const TINT &a_riG, const TINT &a_riB, TINT a_iA)
{
    return ((TUINT8)a_riR << 24) | ((TUINT8)a_riG << 16) | ((TUINT8)a_riB << 8) | a_iA;
}

// The same from bytes passed by value: each argument is read (a byte load)
// before the alpha's TMath::Min branch, and the blue one is copied into the
// parameter.
static inline TUINT32 PackColourBytes(TUINT8 a_uiR, TUINT8 a_uiG, TUINT8 a_uiB, TUINT8 a_uiA)
{
    return (a_uiR << 24) | (a_uiG << 16) | (a_uiB << 8) | a_uiA;
}

// --- AWeaponUpgradeList ---

AWeaponUpgradeList::AWeaponUpgradeList(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60,
                           TFLOAT a_fWidth, TFLOAT a_fHeight)
    : m_ppItems(TNULL), m_iCount(0), m_iColourA(a_iUnk5C), m_iColourB(a_iUnk60), m_fWidth(a_fWidth),
      m_fHeight(a_fHeight), m_iUnk6C(a_iUnk6C), m_iUnk70(a_iUnk70), m_pFrame(TNULL), m_pHolder(TNULL),
      m_pUnk7C(TNULL), m_pUnk80(TNULL), m_pUnk84(TNULL), m_pUnk88(TNULL), m_pUnk8C(TNULL),
      m_pUnk98(TNULL), m_iUnk9C(0), m_pUnkA0(TNULL), m_iController(0), m_iUnkB4(0), m_iUnkB8(0),
      m_fUnkBC(0.0f), m_fUnkC0(0.0f), m_iSelected(0)
{
    for (TINT i = 1; i >= 0; i--)
        m_apUnk90[i] = TNULL;
}

AWeaponUpgradeList::~AWeaponUpgradeList()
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
    if (m_pFrame) {
        m_pFrame->RemoveFromParent();
        delete m_pFrame;
    }
    if (m_pHolder) {
        m_pHolder->RemoveFromParent();
        delete m_pHolder;
    }
}

void AWeaponUpgradeList::CreatePanel(T2GUIElement *a_pParent, TBOOL a_bUnk)
{
    TINT iColourA = m_iColourA;
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    TINT iCharacter = pPlayers->GetPlayer(GetPlayerIndex())->m_iCharacterId;
    TINT iColourB;
    if (iCharacter == 4) {
        iColourA = g_uiUnk801974B8;
        iColourB = g_uiUnk801974BC;
        m_iUnk9C = 0;
        m_iController = 0;
    } else {
        // A second pointer to the manager (reusing pPlayers gives the
        // array address its own register).
        APlayerManager *pManager = APlayerManager::ms_pSingleton;
        m_iController = pManager->m_aiControllers[GetPlayerIndex()];
        iColourB = APlayerManager::ms_pSingleton->GetColour(iCharacter);
        m_iUnkB4 = 1;
        m_iUnk9C = 1;
    }

    m_pHolder = new T2GUIElement();
    a_pParent->AddChildTail(m_pHolder);
    m_pHolder->SetDimensions(m_fWidth, m_fHeight);
    m_pHolder->SetAttachment(m_iUnk6C, m_iUnk70);

    m_pFrame = new AGUIFrame(iColourA, iColourB, 0, 1, (const TCHAR **)g_apszFrameStyle);
    m_pHolder->AddChildTail(m_pFrame);

    T2GUITextureSection *pEntry = Unk7F2AECAC(GetPictureName());
    m_pUnk84 = new T2GUIRectangle();
    m_pUnk84->Create((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    SetMaterial(m_pUnk84, pEntry);
    m_pUnk84->m_iPivot = m_pUnk84->m_iAnchor = 0;
    m_pUnk84->SetTransform(0.0f, -(TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop) * 0.25f, 0.0f);
    m_pHolder->AddChildTail(m_pUnk84);

    m_pUnk7C = new T2GUIElement();
    m_pUnk7C->SetDimensions(m_fWidth - (TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft) - 20.0f, 80.0f);
    m_pUnk7C->m_iPivot = m_pUnk7C->m_iAnchor = 2;
    m_pUnk7C->SetTransform(-13.0f, -7.0f, 0.0f);
    m_pHolder->AddChildTail(m_pUnk7C);
    TFLOAT fWidth, fHeight;
    TFLOAT fListWidth = m_fWidth * 0.9f;
    m_pUnk7C->GetDimensions(fWidth, fHeight);

    m_pUnk80 = new T2GUIElement();
    m_pUnk80->SetDimensions(fListWidth, m_fHeight - fHeight);
    m_pUnk80->m_iPivot = m_pUnk80->m_iAnchor = 1;
    TFLOAT fOffset = 15.0f;
    m_pUnk80->SetTransform(0.0f, fHeight - fOffset, 0.0f);
    m_pHolder->AddChildTail(m_pUnk80);

    static const TWCHAR *s_wszUnk65 = T2Locale::ms_pSingleton->GetString(0x65);

    m_pUnk88 = new T2GUITextBox();
    Unk7F2AE9D0(m_pUnk88, AMenuFont::ms_pUnk801956C8, 10.0f);
    m_pUnk88->SetScale(0.6f);
    m_pUnk88->m_iPivot = m_pUnk88->m_iAnchor = 0;
    m_pUnk88->SetTransform(0.0f, fOffset, 0.0f);
    m_pUnk7C->AddChildTail(m_pUnk88);
    m_oStack.Push((T2GUIElement *const *)&m_pUnk88);

    static const TWCHAR *s_wszUnk174 = T2Locale::ms_pSingleton->GetString(0x174);

    m_pUnk8C = new T2GUITextBox();
    Unk7F2AE9D0(m_pUnk8C, AMenuFont::ms_pUnk801956C8, 10.0f);
    m_pUnk8C->SetScale(0.6f);
    m_pUnk8C->m_iPivot = m_pUnk8C->m_iAnchor = 6;
    m_pUnk8C->SetTransform(0.0f, -10.0f, 0.0f);
    // Yellow from floats: the inlined 0.0f argument stays in a register
    // (f31) that m_pUnkA0's position below reuses.
    m_pUnk8C->m_iColour = Unk7F211480Colour(1.0f, 1.0f, 0.0f, 1.0f);
    m_pUnk7C->AddChildTail(m_pUnk8C);
    m_oStack.Push((T2GUIElement *const *)&m_pUnk8C);

    m_strUnkA4.Format(TS16_LITERAL("\000%\000d\000"), 200);

    m_pUnkA0 = new T2GUITextBox();
    Unk7F2AE9D0(m_pUnkA0, AMenuFont::ms_pUnk801956C8, 10.0f);
    m_pUnkA0->SetScale(0.6f);
    m_pUnkA0->m_iPivot = m_pUnkA0->m_iAnchor = 8;
    m_pUnkA0->SetTransform(0.0f, -10.0f, 0.0f);
    m_pUnkA0->m_iColour = Unk7F211480Colour(1.0f, 1.0f, 0.0f, 1.0f);
    m_pUnk7C->AddChildTail(m_pUnkA0);
    m_oStack.Push((T2GUIElement *const *)&m_pUnkA0);

    TINT iAnchorA, iAnchorB;
    if (a_bUnk) {
        iAnchorA = 3;
        iAnchorB = 5;
    } else {
        iAnchorA = 5;
        iAnchorB = 3;
    }
    T2GUITextureSection *pIcon = Unk7F2AECAC("LocationIcon");
    TVector2 vUV0, vUV1, vUV2, vUV3;

    m_apUnk90[0] = new T2GUIRectangle();
    m_apUnk90[0]->Create((TFLOAT)(pIcon->m_iRight - pIcon->m_iLeft), (TFLOAT)(pIcon->m_iBottom - pIcon->m_iTop));
    SetMaterial(m_apUnk90[0], pIcon);
    m_apUnk90[0]->SetAttachment(iAnchorA, iAnchorB);
    m_pHolder->AddChildTail(m_apUnk90[0]);
    m_oStack.Push((T2GUIElement *const *)&m_apUnk90[0]);
    m_apUnk90[0]->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    m_apUnk90[0]->SetUV(&vUV2, &vUV3, &vUV0, &vUV1);

    m_apUnk90[1] = new T2GUIRectangle();
    m_apUnk90[1]->Create((TFLOAT)(pIcon->m_iRight - pIcon->m_iLeft), (TFLOAT)(pIcon->m_iBottom - pIcon->m_iTop));
    SetMaterial(m_apUnk90[1], pIcon);
    m_apUnk90[1]->SetAttachment(iAnchorA, iAnchorB);
    m_pHolder->AddChildTail(m_apUnk90[1]);
    m_oStack.Push((T2GUIElement *const *)&m_apUnk90[1]);

    m_pUnk98 = new T2GUITextBox();
    AMenuFont *pFont = AMenuFont::ms_pUnk801956C4;
    Unk7F2AE9D0(m_pUnk98, pFont, pFont->GetWidth(lbl_80198208, 1.0f));
    m_pUnk98->SetText(lbl_80198208);
    m_pUnk98->SetAttachment(iAnchorA, iAnchorB);
    m_pHolder->AddChildTail(m_pUnk98);
    m_oStack.Push((T2GUIElement *const *)&m_pUnk98);

    CreateItems();
    ScrollTo(m_iSelected);
    SetPanelAlpha(0.0f);
    SetTitle(GetTitle());
    SetHint(GetCharacterTitle());
    SetCaption(m_strUnkA4.GetString(0));
}

void AWeaponUpgradeList::SetTitle(const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pUnk88;
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pUnk801956C8->GetWidth(a_wszText, 0.6f);
    T2GUITextBox *pText2 = m_pUnk88;
    pText2->m_fWidth = fWidth;
    pText2->m_iHeightDirty = 1;
}

void AWeaponUpgradeList::SetHint(const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pUnk8C;
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pUnk801956C8->GetWidth(a_wszText, 0.6f);
    T2GUITextBox *pText2 = m_pUnk8C;
    pText2->m_fWidth = fWidth;
    pText2->m_iHeightDirty = 1;
}

void AWeaponUpgradeList::SetCaption(const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pUnkA0;
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pUnk801956C8->GetWidth(a_wszText, 0.6f);
    T2GUITextBox *pText2 = m_pUnkA0;
    pText2->m_fWidth = fWidth;
    pText2->m_iHeightDirty = 1;
}

TINT AWeaponUpgradeList::GetTokenCount()
{
    if (GetCharacter() != 4)
        return ATokenManager::ms_pSingleton->GetTokens(GetCharacter());
    return 0;
}

void AWeaponUpgradeList::StartPanelFadeOut()
{
    if (m_iUnkB8 == 5) {
        m_iUnkB8 = 3;
        m_fUnkBC = 0.0f;
        m_fUnkC0 = GetWantedAlpha();
        SetPanelAlpha(1.0f);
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

void AWeaponUpgradeList::Tick(TFLOAT a_fDeltaTime)
{
    const TFLOAT fPulseBase = 0.9f;
    if (m_iUnk9C == 1) {
        TINT iLevel = GetTokenCount();
        m_strUnkA4.Format(TS16_LITERAL("\000%\000d\000"), iLevel);
        SetCaption(m_strUnkA4.GetString(0));
        if (iLevel <= 0) {
            m_pUnkA0->m_iColour = MakeColour(0xE5, 0x33, 0x33, (TINT)(m_fUnkC0 * 255.0f));
        } else {
            m_pUnkA0->m_iColour = MakeColour(0xFF, 0xFF, 0, (TINT)(m_fUnkC0 * 255.0f));
        }
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        SetPanelColours(-1, pPlayers->GetColour(GetCharacter()));
        for (TINT i = 0; i < 2; i++)
            m_apUnk90[i]->Show();
    } else {
        SetCaption(TNULL);
        SetHint(TS16_LITERAL("\000-\000"));
        m_pUnkA0->m_iColour = 0xE53333FF;
        SetPanelColours(g_uiUnk801974B8, g_uiUnk801974BC);
        for (TINT i = 0; i < 2; i++)
            m_apUnk90[i]->m_uiFlags &= ~1;
    }
    m_pUnk98->m_uiFlags &= ~1;
    m_pFrame->SetColourA(m_iColourA);
    m_pFrame->SetColourB(m_iColourB);
    TUnk7F1D1780 oColour;
    oColour.m_uiValue = m_iColourB;
    oColour.SetAlpha(m_fUnkC0);
    for (TINT i = 0; i < m_iCount; i++)
        ((T2GUIElement *)m_ppItems[i])->m_iColour = oColour.m_uiValue;
    const TFLOAT fZero = 0.0f;
    if (m_iSelected >= 0 && m_iSelected < m_iCount)
        SelectItem(m_iSelected);

    switch (m_iUnkB8) {
    case 0:
        m_fUnkBC += a_fDeltaTime * 8.0f;
        if (m_fUnkBC > g_fUnk801974C0) {
            m_fUnkBC = g_fUnk801974C0;
            m_iUnkB8 = 2;
            m_fUnkC0 = fZero;
            m_pHolder->SetDimensions(m_fWidth, m_fHeight);
        } else {
            TFLOAT fOffset = (Unk7F312518(m_fUnkBC) - fPulseBase) * m_fWidth * 0.75f;
            m_pHolder->SetDimensions(m_fWidth + fOffset, m_fHeight + fOffset);
        }
        break;
    case 2:
        m_fUnkC0 += a_fDeltaTime * 4.0f;
        if (m_fUnkC0 > GetWantedAlpha()) {
            m_fUnkC0 = GetWantedAlpha();
            m_iUnkB8 = 5;
            m_fUnkBC = fZero;
        }
        SetPanelAlpha(m_fUnkC0);
        break;
    case 5:
        m_fUnkC0 = GetWantedAlpha();
        SetPanelAlpha(m_fUnkC0);
        break;
    case 3:
        m_fUnkC0 -= a_fDeltaTime * 4.0f;
        if (m_fUnkC0 < fZero) {
            m_fUnkC0 = fZero;
            m_iUnkB8 = 1;
            m_fUnkBC = g_fUnk801974C0;
        }
        SetPanelAlpha(m_fUnkC0);
        break;
    case 1:
        m_fUnkBC -= a_fDeltaTime * 8.0f;
        if (m_fUnkBC < fZero) {
            m_fUnkBC = fZero;
            m_iUnkB8 = 4;
            m_fUnkC0 = GetWantedAlpha();
        }
        {
            TFLOAT fOffset = (Unk7F312518(m_fUnkBC) - fPulseBase) * m_fWidth * 0.75f;
            m_pHolder->SetDimensions(m_fWidth + fOffset, m_fHeight + fOffset);
        }
        break;
    case 4:
        break;
    }
    for (TINT i = 0; i < m_iCount; i++)
        ((T2GUIElement *)m_ppItems[i])->Tick(a_fDeltaTime);
}

void AWeaponUpgradeList::SetPanelAlpha(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < m_oStack.GetCount(); i++) {
        TUINT32 uiColour = (*m_oStack.At(i))->m_iColour;
        TUINT32 uiR = uiColour >> 24;
        TUINT32 uiG = (uiColour >> 16) & 0xFF;
        TUINT32 uiB = (uiColour >> 8) & 0xFF;
        TINT iAlpha = TMath::Round(a_fAlpha * 255.0f);
        (*m_oStack.At(i))->m_iColour = (uiR << 24) | (uiG << 16) | (uiB << 8) | iAlpha;
    }
}

void AWeaponUpgradeList::ScrollTo(TINT a_iSelected)
{
    for (TINT i = 0; i < m_iCount; i++) {
        T2GUIElement *pItem = (T2GUIElement *)m_ppItems[i];
        pItem->RemoveFromParent();
        m_ppItems[i]->SetSelected(TFALSE, 0);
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
    TINT k = 0;
    for (TINT j = a_iSelected; j <= a_iSelected + 1 && j < m_iCount; j++, k++) {
        T2GUIElement *pItem = (T2GUIElement *)m_ppItems[j];
        pItem->m_iPivot = pItem->m_iAnchor = 0;
        ((T2GUIElement *)m_ppItems[j])->SetDimensions(fWidth, 48.0f);
        ((T2GUIElement *)m_ppItems[j])->SetTransform(0.0f, fHeight, 0.0f);
        m_pUnk80->AddChildTail((T2GUIElement *)m_ppItems[j]);
        m_apUnk90[k]->SetTransform(0.0f, fY, 0.0f);
        fHeight += 50.0f;
        fY += fArrowHeight + 50.0f;
    }
    const TFLOAT *pfRect = (const TFLOAT *)&m_apUnk90[0]->m_oTransform;
    fWidth = pfRect[4];
    fHeight = pfRect[5];
    fY = m_apUnk90[1]->m_oTransform.m_aVectors[2].y;
    m_pUnk98->SetTransform(0.0f, fY - (fHeight + fY) * 0.5f - fArrowHeight, 0.0f);
    m_pUnk98->m_iUnk58 = 1;

    static TUINT32 s_uiColourA = MakeColour(0xFF, 0xFF, 0xFF, 0xFF);
    static TUINT32 s_uiColourB = MakeColour(0x33, 0x33, 0x33, 0x7F);

    if (a_iSelected == 0) {
        TBOOL bFound = TFALSE;
        for (TINT i = 1; i < m_iCount; i++) {
            if (m_ppItems[i]->IsWeaponUnlocked()) {
                bFound = TTRUE;
                break;
            }
        }
        TUINT32 uiColour;
        m_apUnk90[0]->m_iColour = s_uiColourB;
        if (bFound)
            uiColour = s_uiColourA;
        else
            uiColour = s_uiColourB;
        m_apUnk90[1]->m_iColour = uiColour;
    } else if (a_iSelected == m_iCount - 1 || a_iSelected == m_iCount - 2) {
        TBOOL bFound = TFALSE;
        for (TINT i = m_iCount - 1; i >= 0; i--) {
            if (m_ppItems[i]->IsWeaponUnlocked()) {
                bFound = TTRUE;
                break;
            }
        }
        TUINT32 uiColour;
        m_apUnk90[1]->m_iColour = s_uiColourB;
        if (bFound)
            uiColour = s_uiColourA;
        else
            uiColour = s_uiColourB;
        m_apUnk90[0]->m_iColour = uiColour;
    } else {
        m_apUnk90[1]->m_iColour = s_uiColourA;
        m_apUnk90[0]->m_iColour = s_uiColourA;
    }
    m_pUnk98->m_iColour = -1;
    SelectItem(iSelected);
}

void AWeaponUpgradeList::SelectItem(TINT a_iIndex)
{
    TUINT32 uiColour = m_iColourB;
    TUINT32 uiR = uiColour >> 24;
    TUINT32 uiG = (uiColour >> 16) & 0xFF;
    TUINT32 uiB = (uiColour >> 8) & 0xFF;
    TUINT32 uiA = uiColour & 0xFF;
    m_ppItems[a_iIndex]->SetSelected(TTRUE, ((uiR + 20) << 24) | ((uiG + 20) << 16) | ((uiB + 20) << 8) | uiA);
}

TBOOL AWeaponUpgradeList::IsOwner(const TInputInterface::InputEvent *a_pEvent)
{
    TINT iSource = (TINT)a_pEvent->m_pSource;
    return m_iController == iSource;
}

TBOOL AWeaponUpgradeList::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (IsOwner(a_pEvent)) {
        if (a_pEvent->m_eEventType == 0 || a_pEvent->m_eEventType == 2) {
            if (m_iUnk9C == 1 && m_iUnkB8 == 5) {
                switch (a_iCommand) {
                case 0x11: {
                    TBOOL bMoved = TFALSE;
                    TINT iOld = m_iSelected;
                    if (iOld < m_iCount - 1) {
                        while (TTRUE) {
                            m_iSelected++;
                            if (m_iSelected >= m_iCount) {
                                m_iSelected = iOld;
                                break;
                            }
                            if (m_ppItems[m_iSelected]->IsWeaponUnlocked()) {
                                bMoved = TTRUE;
                                break;
                            }
                        }
                        ScrollTo(m_iSelected);
                    }
                    if (bMoved)
                        ASoundManager::ms_pSingleton->PlayCue(7);
                    else
                        ASoundManager::ms_pSingleton->PlayCue(1);
                    return TTRUE;
                }
                case 0x10: {
                    TBOOL bMoved = TFALSE;
                    TINT iOld = m_iSelected;
                    if (iOld > 0) {
                        while (TTRUE) {
                            m_iSelected--;
                            if (m_iSelected < 0) {
                                m_iSelected = iOld;
                                break;
                            }
                            if (m_ppItems[m_iSelected]->IsWeaponUnlocked()) {
                                bMoved = TTRUE;
                                break;
                            }
                        }
                        ScrollTo(m_iSelected);
                    }
                    if (bMoved)
                        ASoundManager::ms_pSingleton->PlayCue(7);
                    else
                        ASoundManager::ms_pSingleton->PlayCue(1);
                    return TTRUE;
                }
                case 0xA: {
                    const TFLOAT fDelay = 0.5f;
                    if (!m_ppItems[m_iSelected]->AddUpgradeTokens(0xA)) {
                        ASoundManager::ms_pSingleton->PlayCue(1);
                        return TTRUE;
                    }
                    TFLOAT fRepeat = 0.1f;
                    a_pEvent->StartRepeat(fDelay, fRepeat);
                    ASoundManager::ms_pSingleton->PlayCue(5);
                    for (TINT i = 0; i < m_iCount; i++)
                        m_ppItems[i]->UpdateUpgradeBars();
                    return TTRUE;
                }
                case 7:
                    ClearPlayer();
                    ASoundManager::ms_pSingleton->PlayCue(5);
                    return TTRUE;
                case 0x3F: {
                    AWeaponUpgradeItem *pItem = m_ppItems[m_iSelected];
                    TINT iWeapon = pItem->m_iWeapon;
                    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
                    if (pManager->GetLevel(AWeaponManager::GetWeaponOwner(iWeapon), iWeapon) != 2) {
                        AWeaponUpgradeInfoState *pInfo = new AWeaponUpgradeInfoState();
                        pInfo->SetWeapon(iWeapon, m_ppItems[m_iSelected]->m_strUnkA8.m_pBuffer);
                        AGameStateController::ms_pSingleton->Unk7F011918(pInfo);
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

void AWeaponUpgradeList::ClearPlayer()
{
    m_pFrame->SetColourA(g_uiUnk801974B8);
    m_pFrame->SetColourB(g_uiUnk801974BC);
    m_ppItems[m_iSelected]->SetSelected(TFALSE, 0);
    m_iController = 0;
    m_iUnkB4 = 0;
    m_iUnk9C = 2;
    for (TINT i = 0; i < m_iCount; i++) {
        m_ppItems[i]->m_iUnkA0 = 1;
        m_ppItems[i]->UpdateUpgradeBars();
    }
}

void AWeaponUpgradeList::SetPlayer(TINT a_iController)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    m_iController = a_iController;
    m_iUnkB4 = 1;
    m_iUnk9C = 1;
    TINT iCharacter = pPlayers->GetCharacterOfController(a_iController);
    m_pFrame->SetColourA(m_iColourA);
    m_pFrame->SetColourB(pPlayers->GetColour(iCharacter));
    m_iSelected = 0;
    for (TINT i = 0; i < m_iCount; i++) {
        m_ppItems[i]->m_iUnkA0 = 0;
        m_ppItems[i]->UpdateUpgradeBars();
    }
    ScrollTo(m_iSelected);
    SetTitle(GetTitle());
    SetHint(GetCharacterTitle());
    SetCaption(m_strUnkA4.GetString(0));
}

void AWeaponUpgradeList::SetPanelColours(TINT a_iColourA, TINT a_iColourB)
{
    m_iColourB = a_iColourB;
    m_iColourA = a_iColourA;
    m_pFrame->SetColourA(m_iColourA);
    m_pFrame->SetColourB(m_iColourB);
}

TINT AWeaponUpgradeList::GetCharacter()
{
    if (m_iController != 0)
        return APlayerManager::ms_pSingleton->GetCharacterOfController(m_iController);
    return 4;
}

const TWCHAR *AWeaponUpgradeList::GetCharacterTitle()
{
    switch (GetCharacter()) {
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

TBOOL AWeaponUpgradeList::CanUpgradeSelected()
{
    return m_ppItems[m_iSelected]->IsFullyUpgraded() == 0;
}

TFLOAT AWeaponUpgradeList::GetWantedAlpha()
{
    if (m_iUnk9C == 1)
        return 1.0f;
    return 0.5f;
}

// --- AWeaponUpgradeItem ---

AWeaponUpgradeItem::AWeaponUpgradeItem(AWeaponUpgradeList *a_pOwner)
    : m_pName(TNULL), m_pLevel(TNULL), m_pPicture(TNULL), m_pUnk58(TNULL), m_fUnk8C(0.0f),
      m_iUnkA0(0), m_pList(a_pOwner), m_iUnkB4(0), m_iUnkB8(0)
{
    for (TINT i = 0; i < 3; i++) {
        m_apUnk5C[i] = TNULL;
        m_apUnk68[i] = TNULL;
    }
}

AWeaponUpgradeItem::~AWeaponUpgradeItem()
{
    if (m_pName) {
        m_pName->RemoveFromParent();
        delete m_pName;
    }
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        delete m_pPicture;
    }
    if (m_pLevel) {
        m_pLevel->RemoveFromParent();
        delete m_pLevel;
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

TBOOL AWeaponUpgradeItem::IsFullyUpgraded()
{
    return m_iUnkB8 > 2;
}

// Two pointers in .sdata; their strings sit here in .rodata.
const TWCHAR *g_pwszUnk80195D20 __asm__("lbl_80195D20") = TS16_LITERAL("\000M\000a\000x\000i\000m\000u\000m\000 \000w\000e\000a\000p\000o\000n\000 \000n\000a\000m\000e\000 \000w\000i\000d\000t\000h\000");

const TWCHAR *g_pwszUnk80195D24 __asm__("lbl_80195D24") = TS16_LITERAL("\000?\000?\000?\000");

// Shows the level string in the level text and sets the text's width to
// fit it. Each branch of UpdateUpgradeBars calls it: the original has the code
// twice before the compiler merged the two copies' ends (cross-jumping runs
// after scheduling, so each copy's argument setup is scheduled with the
// rest of its copy). It is file-local: the original has no out-of-line
// copy (an inline member of a class whose vtable this unit writes gets
// one after the static initialiser, with its 0.75f).
static inline void UpdateLevelText(AWeaponUpgradeItem *a_pThis)
{
    const TWCHAR *pText = a_pThis->m_strUnk90.GetString(0);
    T2GUITextBox *pLabel = a_pThis->m_pLevel;
    pLabel->m_wszText = (void *)pText;
    pLabel->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pUnk801956C8->GetWidth(a_pThis->m_strUnk90.GetString(0), 0.75f);
    pLabel = a_pThis->m_pLevel;
    pLabel->m_fWidth = fWidth;
    pLabel->m_iHeightDirty = 1;
}

void AWeaponUpgradeItem::Create(TINT a_iText, const TCHAR *a_szName, TINT a_iUnk9C, TINT a_iUnkA0)
{
    m_iUnkA0 = a_iUnkA0;
    m_iWeapon = a_iUnk9C;
    m_strUnkA8 = a_szName;
    T2GUITextureSection *pEntry = Unk7F2AECAC(a_szName);

    m_pPicture = new T2GUIRectangle();
    m_pPicture->Create((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPicture->m_iPivot = m_pPicture->m_iAnchor = 3;
    SetMaterial(m_pPicture, pEntry);
    AddChildTail(m_pPicture);

    const TWCHAR *wszName = T2Locale::ms_pSingleton->GetString(a_iText);
    m_pName = new T2GUITextBox();
    Unk7F2AE9D0(m_pName, AMenuFont::ms_pSingleton, 10.0f);
    m_pName->SetScale(0.75f);
    m_pName->SetAttachment(3, 6);
    m_pName->SetTransform((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft) * 0.5f, 0.0f, 0.0f);
    m_pName->m_iColour = -1;
    if (IsWeaponUnlocked())
        m_pName->SetText(wszName);
    else
        m_pName->SetText(g_pwszUnk80195D24);
    m_pName->m_iUnk58 = 0;
    TFLOAT fWidth = AMenuFont::ms_pSingleton->GetWidth(wszName, 0.75f);
    m_pName->SetLayoutWidth(TMath::Min(fWidth, AMenuFont::ms_pSingleton->GetWidth(g_pwszUnk80195D20, 0.75f)));
    AddChildTail(m_pName);

    T2GUITextureSection *pBar = Unk7F2AECAC("WeaponProgressBar");
    TFLOAT fY = 8.0f;
    TFLOAT fX = (TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft) + fY;
    for (TINT i = 0; i < 3; i++) {
        const TFLOAT fFrameWidth = 44.0f;
        const TFLOAT fFrameHeight = 16.0f;
        const TFLOAT fBarWidth = 40.0f;
        const TFLOAT fBarHeight = 12.0f;
        m_apUnk5C[i] = new T2GUIRectangle();
        m_apUnk5C[i]->Create(fBarWidth, fBarHeight);
        SetMaterial(m_apUnk5C[i], pBar);
        m_apUnk5C[i]->m_iPivot = m_apUnk5C[i]->m_iAnchor = 3;
        m_apUnk5C[i]->SetTransform(fX + 2.0f, fY, 0.0f);
        m_apUnk5C[i]->SetColour(g_uiUnk801974C4);
        m_aUnk74[i].Set(fBarWidth, fBarHeight);

        m_apUnk68[i] = new T2GUIRectangle();
        m_apUnk68[i]->Create(fFrameWidth, fFrameHeight);
        SetMaterial(m_apUnk68[i], pBar);
        m_apUnk68[i]->m_iPivot = m_apUnk68[i]->m_iAnchor = 3;
        m_apUnk68[i]->SetTransform(fX, fY, 0.0f);
        m_apUnk68[i]->SetColour(g_uiUnk801974C8);
        fX += 46.0f;
        AddChildTail(m_apUnk5C[i]);
        AddChildTail(m_apUnk68[i]);
    }
    m_strUnk90.Format(TS16_LITERAL("\000-\000"));

    m_pLevel = new T2GUITextBox();
    Unk7F2AE9D0(m_pLevel, AMenuFont::ms_pUnk801956C8, 10.0f);
    m_pLevel->SetScale(0.75f);
    m_pLevel->SetAttachment(5, 5);
    m_pLevel->m_iColour = -1;
    m_pLevel->m_iUnk58 = 1;
    UpdateLevelText(this);
    AddChildTail(m_pLevel);

    TINT iWeapon = m_iWeapon;
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    m_iUnkB8 = m_iUnkB4 = pManager->GetLevel(AWeaponManager::GetWeaponOwner(iWeapon), iWeapon) + 1;
    UpdateUpgradeBars();

    T2GUITextureSection *pHighlight = Unk7F2AECAC("HighlightBar");
    m_pUnk58 = new T2GUIRectangle();
    m_pUnk58->Create((TFLOAT)(pHighlight->m_iRight - pHighlight->m_iLeft), (TFLOAT)(pHighlight->m_iBottom - pHighlight->m_iTop));
    SetMaterial(m_pUnk58, pHighlight);
    m_pUnk58->m_iPivot = m_pUnk58->m_iAnchor = 4;
    m_pUnk58->SetFlag(1, m_iUnkA0 == 0);
    AddChildHead(m_pUnk58);
    TFLOAT fW, fH;
    GetDimensions(fW, fH);
    SetDimensions(fW, 48.0f);
}

TBOOL AWeaponUpgradeItem::AddUpgradeTokens(TINT a_iAmount)
{
    if (m_iUnkB8 <= 2) {
        AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
        TINT iTotal = pManager->GetPhaseShiftValue(m_iWeapon, m_iUnkB8);
        TINT iWeapon = m_iWeapon;
        AWeaponManager *pManager2 = AWeaponManager::ms_pSingleton;
        TINT iHave = pManager2->GetUses(AWeaponManager::GetWeaponOwner(iWeapon), iWeapon);
        TINT iAmount = TMath::Min(a_iAmount, iTotal - iHave);
        a_iAmount = iAmount;
        TINT iAvailable = m_pList->GetTokenCount();
        a_iAmount = TMath::Min(a_iAmount, iAvailable);
        if (a_iAmount > 0) {
            AWeaponManager *pManager3 = AWeaponManager::ms_pSingleton;
            TINT iNow = pManager3->AddUses(m_pList->GetPlayerIndex(), m_iWeapon, a_iAmount);
            ATokenManager *pCoins = ATokenManager::ms_pSingleton;
            pCoins->RemoveTokens(m_pList->GetCharacter(), a_iAmount);
            if (iNow >= iTotal) {
                AWeaponManager *pManager4 = AWeaponManager::ms_pSingleton;
                pManager4->SetUses(m_pList->GetPlayerIndex(), m_iWeapon, 0);
                AWeaponManager *pManager5 = AWeaponManager::ms_pSingleton;
                pManager5->SetLevel(m_pList->GetPlayerIndex(), m_iWeapon, m_iUnkB8);
                m_iUnkB8 = m_iUnkB8 + 1;
                ASoundManager::ms_pSingleton->PlayCue(0xAA);
                TInputDevice *pDevice = (TInputDevice *)m_pList->m_iController;
                if (pDevice)
                    pDevice->StopAllRepeats();
            }
            UpdateUpgradeBars();
            return TTRUE;
        }
    }
    return TFALSE;
}

void AWeaponUpgradeItem::UpdateUpgradeBars()
{
    if ((TUINT32)m_iUnkB8 <= 2) {
        TINT i = 0;
        for (i = 0; i < m_iUnkB8; i++) {
            m_apUnk5C[i]->SetDimensions(m_aUnk74[i].x, m_aUnk74[i].y);
            m_apUnk5C[i]->m_iColour = g_uiUnk801974C4;
            m_apUnk68[i]->m_iColour = g_uiUnk801974C8;
        }
        TINT iTotal = AWeaponManager::ms_pSingleton->GetPhaseShiftValue(m_iWeapon, m_iUnkB8);
        TINT iHave = AWeaponManager::ms_pSingleton->GetUses(m_pList->GetPlayerIndex(), m_iWeapon);
        TFLOAT fRatio = (TFLOAT)iHave / (TFLOAT)iTotal;
        if (i <= 2) {
            m_apUnk5C[i]->SetDimensions(m_aUnk74[i].x * fRatio, m_aUnk74[i].y);
            TUnk7F1D1780 oColour;
            oColour.m_uiValue = g_uiUnk801974C4;
            oColour.SetAlpha(0.5f);
            m_apUnk5C[i]->m_iColour = oColour.m_uiValue;
            m_apUnk68[i]->m_iColour = g_uiUnk801974C8;
        }
        TINT iRemaining = iTotal - iHave;
        for (i++; i <= 2; i++) {
            m_apUnk5C[i]->SetDimensions(0.0f, m_aUnk74[i].y);
            m_apUnk68[i]->m_iColour = g_uiUnk801974C8;
        }
        if (IsWeaponUnlocked())
            m_strUnk90.Format(TS16_LITERAL("\000%\000d\000"), iRemaining);
        else
            m_strUnk90.Format(TS16_LITERAL("\000?\000?\000?\000"));
        UpdateLevelText(this);
    } else {
        for (TINT i = 0; i <= 2; i++)
            m_apUnk5C[i]->SetDimensions(m_aUnk74[i].x, m_aUnk74[i].y);
        m_strUnk90.Format(TS16_LITERAL("\000\000"));
        UpdateLevelText(this);
    }
}

void AWeaponUpgradeItem::SetSelected(TBOOL a_bSelected, TUINT32 a_uiColour)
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
            m_pUnk58->m_iColour = a_uiColour;
            m_fUnk8C = 0.0f;
        } else {
            m_fUnk8C = 0.0f;
        }
    }
}

void AWeaponUpgradeItem::Render()
{
    TINT iR, iG, iB, iAlphaChild, iAlpha;
    TUINT32 uiColour = m_iColour;
    iR = uiColour >> 24;
    iG = (uiColour >> 16) & 0xFF;
    iB = (uiColour >> 8) & 0xFF;
    iAlpha = uiColour & 0xFF;
    if (!IsWeaponUnlocked())
        iAlpha >>= 2;

    for (T2GUIElement *pChild = GetFirstChild(); pChild; pChild = GetNextChild(pChild)) {
        TUINT32 uiChild = pChild->m_iColour;
        iR = uiChild >> 24;
        iG = (uiChild >> 16) & 0xFF;
        iB = (uiChild >> 8) & 0xFF;
        iAlphaChild = uiChild & 0xFF;
        pChild->m_iColour = PackColour(iR, iG, iB, iAlpha);
    }
    UpdateUpgradeBars();
    for (TINT i = 0; i < 3; i++) {
        TUINT32 uiA = m_apUnk5C[i]->m_iColour;
        iR = uiA >> 24;
        iG = (uiA >> 16) & 0xFF;
        iB = (uiA >> 8) & 0xFF;
        iAlphaChild = uiA & 0xFF;
        m_apUnk5C[i]->m_iColour = PackColourBytes(iR, iG, iB, TMath::Min(iAlphaChild, iAlpha));

        TUINT32 uiB = m_apUnk68[i]->m_iColour;
        iR = uiB >> 24;
        iG = (uiB >> 16) & 0xFF;
        iB = (uiB >> 8) & 0xFF;
        iAlphaChild = uiB & 0xFF;
        m_apUnk68[i]->m_iColour = PackColourBytes(iR, iG, iB, TMath::Min(iAlphaChild, iAlpha));
    }
    TFLOAT fAlpha = iAlpha * 0.003921569f;
    if (m_iUnkA0 != 0)
        m_pLevel->m_iColour = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(fAlpha * 255.0f));
    else
        m_pLevel->m_iColour = MakeColour(0xFF, 0xFF, 0, (TINT)(fAlpha * 255.0f));
    T2GUIElement::Render();
}

void AWeaponUpgradeItem::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIRectangle *pElement = m_pUnk58;
    if (pElement->IsVisible() && m_iUnkA0 == 0) {
        m_fUnk8C += a_fDeltaTime * 4.0f;
        TMath::NormaliseAngle(m_fUnk8C);
    } else {
        m_fUnk8C = 0.0f;
    }
    T2GUIElement::Tick(a_fDeltaTime);
}

TBOOL AWeaponUpgradeItem::IsWeaponUnlocked()
{
    TINT iWeapon = m_iWeapon;
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    return pManager->IsUnlocked(AWeaponManager::GetWeaponOwner(iWeapon), iWeapon);
}

void AGUIElementStack::Clear()
{
    m_iLast = -1;
}

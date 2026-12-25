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
TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf");

// A colour from its channels, as 0xRRGGBBAA.
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// The colours (0xRRGGBBAA) and the float the lists share, built when the
// game starts.
TUINT32 g_uiPanelIdleColour __asm__("g_uiPanelIdleColour") = MakeColour(0x80, 0x80, 0x80, 0xFF);

TUINT32 g_uiPanelIdleBackColour __asm__("g_uiPanelIdleBackColour") = MakeColour(0x04, 0x3B, 0x3E, 0xBF);

TFLOAT g_fListFadeEnd __asm__("g_fListFadeEnd") = g_fPi - 0.9f;

const TUINT32 g_uiBarFullColour __asm__("g_uiBarFullColour") = MakeColour(0xFF, 0xFF, 0x00, 0xFF);

const TUINT32 g_uiBarFrameColour __asm__("g_uiBarFrameColour") = MakeColour(0xFF, 0xFF, 0x00, 0x4C);

// The one-character string { 0x017D, 0 } in .sdata2: declared with its size,
// it is reached through r13 like the original.
extern TWCHAR g_wszEmptyCursorText[2];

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
      m_fHeight(a_fHeight), m_iAnchor(a_iUnk6C), m_iPivot(a_iUnk70), m_pFrame(TNULL), m_pHolder(TNULL),
      m_pHeader(TNULL), m_pItemHolder(TNULL), m_pCharacterPicture(TNULL), m_pTitleText(TNULL), m_pHintText(TNULL),
      m_pCursorText(TNULL), m_iHasPlayer(0), m_pTokensText(TNULL), m_iController(0), m_iActive(0), m_iFadeState(0),
      m_fFadeTime(0.0f), m_fAlpha(0.0f), m_iSelected(0)
{
    for (TINT i = 1; i >= 0; i--)
        m_apArrows[i] = TNULL;
}

AWeaponUpgradeList::~AWeaponUpgradeList()
{
    m_oStack.Clear();
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_ppItems[i])
            delete m_ppItems[i];
    }
    delete[] m_ppItems;

    if (m_pCharacterPicture) {
        m_pCharacterPicture->RemoveFromParent();
        delete m_pCharacterPicture;
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_apArrows[i]) {
            m_apArrows[i]->RemoveFromParent();
            delete m_apArrows[i];
        }
    }
    if (m_pCursorText) {
        m_pCursorText->RemoveFromParent();
        delete m_pCursorText;
    }
    if (m_pTitleText) {
        m_pTitleText->RemoveFromParent();
        delete m_pTitleText;
    }
    if (m_pHintText) {
        m_pHintText->RemoveFromParent();
        delete m_pHintText;
    }
    if (m_pTokensText) {
        m_pTokensText->RemoveFromParent();
        delete m_pTokensText;
    }
    if (m_pHeader) {
        m_pHeader->RemoveFromParent();
        delete m_pHeader;
    }
    if (m_pItemHolder) {
        m_pItemHolder->RemoveFromParent();
        delete m_pItemHolder;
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
        iColourA = g_uiPanelIdleColour;
        iColourB = g_uiPanelIdleBackColour;
        m_iHasPlayer = 0;
        m_iController = 0;
    } else {
        // A second pointer to the manager (reusing pPlayers gives the
        // array address its own register).
        APlayerManager *pManager = APlayerManager::ms_pSingleton;
        m_iController = pManager->m_aiControllers[GetPlayerIndex()];
        iColourB = APlayerManager::ms_pSingleton->GetColour(iCharacter);
        m_iActive = 1;
        m_iHasPlayer = 1;
    }

    m_pHolder = new T2GUIElement();
    a_pParent->AddChildTail(m_pHolder);
    m_pHolder->SetDimensions(m_fWidth, m_fHeight);
    m_pHolder->SetAttachment(m_iAnchor, m_iPivot);

    m_pFrame = new AGUIFrame(iColourA, iColourB, 0, 1, (const TCHAR **)g_apszFrameStyle);
    m_pHolder->AddChildTail(m_pFrame);

    T2GUITextureSection *pEntry = T2GUITextureSectionManager_GetTextureSection(GetPictureName());
    m_pCharacterPicture = new T2GUIRectangle();
    m_pCharacterPicture->Create((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    SetMaterial(m_pCharacterPicture, pEntry);
    m_pCharacterPicture->m_iPivot = m_pCharacterPicture->m_iAnchor = 0;
    m_pCharacterPicture->SetTransform(0.0f, -(TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop) * 0.25f, 0.0f);
    m_pHolder->AddChildTail(m_pCharacterPicture);

    m_pHeader = new T2GUIElement();
    m_pHeader->SetDimensions(m_fWidth - (TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft) - 20.0f, 80.0f);
    m_pHeader->m_iPivot = m_pHeader->m_iAnchor = 2;
    m_pHeader->SetTransform(-13.0f, -7.0f, 0.0f);
    m_pHolder->AddChildTail(m_pHeader);
    TFLOAT fWidth, fHeight;
    TFLOAT fListWidth = m_fWidth * 0.9f;
    m_pHeader->GetDimensions(fWidth, fHeight);

    m_pItemHolder = new T2GUIElement();
    m_pItemHolder->SetDimensions(fListWidth, m_fHeight - fHeight);
    m_pItemHolder->m_iPivot = m_pItemHolder->m_iAnchor = 1;
    TFLOAT fOffset = 15.0f;
    m_pItemHolder->SetTransform(0.0f, fHeight - fOffset, 0.0f);
    m_pHolder->AddChildTail(m_pItemHolder);

    static const TWCHAR *s_wszUnk65 = T2Locale::ms_pSingleton->GetString(0x65);

    m_pTitleText = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pTitleText, AMenuFont::ms_pElektronFont, 10.0f);
    m_pTitleText->SetScale(0.6f);
    m_pTitleText->m_iPivot = m_pTitleText->m_iAnchor = 0;
    m_pTitleText->SetTransform(0.0f, fOffset, 0.0f);
    m_pHeader->AddChildTail(m_pTitleText);
    m_oStack.Push((T2GUIElement *const *)&m_pTitleText);

    static const TWCHAR *s_wszUnk174 = T2Locale::ms_pSingleton->GetString(0x174);

    m_pHintText = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pHintText, AMenuFont::ms_pElektronFont, 10.0f);
    m_pHintText->SetScale(0.6f);
    m_pHintText->m_iPivot = m_pHintText->m_iAnchor = 6;
    m_pHintText->SetTransform(0.0f, -10.0f, 0.0f);
    // Yellow from floats: the inlined 0.0f argument stays in a register
    // (f31) that m_pUnkA0's position below reuses.
    m_pHintText->m_iColour = Unk7F211480Colour(1.0f, 1.0f, 0.0f, 1.0f);
    m_pHeader->AddChildTail(m_pHintText);
    m_oStack.Push((T2GUIElement *const *)&m_pHintText);

    m_strTokensString.Format(TS16_LITERAL("\000%\000d\000"), 200);

    m_pTokensText = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pTokensText, AMenuFont::ms_pElektronFont, 10.0f);
    m_pTokensText->SetScale(0.6f);
    m_pTokensText->m_iPivot = m_pTokensText->m_iAnchor = 8;
    m_pTokensText->SetTransform(0.0f, -10.0f, 0.0f);
    m_pTokensText->m_iColour = Unk7F211480Colour(1.0f, 1.0f, 0.0f, 1.0f);
    m_pHeader->AddChildTail(m_pTokensText);
    m_oStack.Push((T2GUIElement *const *)&m_pTokensText);

    TINT iAnchorA, iAnchorB;
    if (a_bUnk) {
        iAnchorA = 3;
        iAnchorB = 5;
    } else {
        iAnchorA = 5;
        iAnchorB = 3;
    }
    T2GUITextureSection *pIcon = T2GUITextureSectionManager_GetTextureSection("LocationIcon");
    TVector2 vUV0, vUV1, vUV2, vUV3;

    m_apArrows[0] = new T2GUIRectangle();
    m_apArrows[0]->Create((TFLOAT)(pIcon->m_iRight - pIcon->m_iLeft), (TFLOAT)(pIcon->m_iBottom - pIcon->m_iTop));
    SetMaterial(m_apArrows[0], pIcon);
    m_apArrows[0]->SetAttachment(iAnchorA, iAnchorB);
    m_pHolder->AddChildTail(m_apArrows[0]);
    m_oStack.Push((T2GUIElement *const *)&m_apArrows[0]);
    m_apArrows[0]->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    m_apArrows[0]->SetUV(&vUV2, &vUV3, &vUV0, &vUV1);

    m_apArrows[1] = new T2GUIRectangle();
    m_apArrows[1]->Create((TFLOAT)(pIcon->m_iRight - pIcon->m_iLeft), (TFLOAT)(pIcon->m_iBottom - pIcon->m_iTop));
    SetMaterial(m_apArrows[1], pIcon);
    m_apArrows[1]->SetAttachment(iAnchorA, iAnchorB);
    m_pHolder->AddChildTail(m_apArrows[1]);
    m_oStack.Push((T2GUIElement *const *)&m_apArrows[1]);

    m_pCursorText = new T2GUITextBox();
    AMenuFont *pFont = AMenuFont::ms_pMediumFont;
    T2GUITextBox_SetFont(m_pCursorText, pFont, pFont->GetWidth(g_wszEmptyCursorText, 1.0f));
    m_pCursorText->SetText(g_wszEmptyCursorText);
    m_pCursorText->SetAttachment(iAnchorA, iAnchorB);
    m_pHolder->AddChildTail(m_pCursorText);
    m_oStack.Push((T2GUIElement *const *)&m_pCursorText);

    CreateItems();
    ScrollTo(m_iSelected);
    SetPanelAlpha(0.0f);
    SetTitle(GetTitle());
    SetHint(GetCharacterTitle());
    SetCaption(m_strTokensString.GetString(0));
}

void AWeaponUpgradeList::SetTitle(const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pTitleText;
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pElektronFont->GetWidth(a_wszText, 0.6f);
    T2GUITextBox *pText2 = m_pTitleText;
    pText2->m_fWidth = fWidth;
    pText2->m_iHeightDirty = 1;
}

void AWeaponUpgradeList::SetHint(const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pHintText;
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pElektronFont->GetWidth(a_wszText, 0.6f);
    T2GUITextBox *pText2 = m_pHintText;
    pText2->m_fWidth = fWidth;
    pText2->m_iHeightDirty = 1;
}

void AWeaponUpgradeList::SetCaption(const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = m_pTokensText;
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pElektronFont->GetWidth(a_wszText, 0.6f);
    T2GUITextBox *pText2 = m_pTokensText;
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
    if (m_iFadeState == 5) {
        m_iFadeState = 3;
        m_fFadeTime = 0.0f;
        m_fAlpha = GetWantedAlpha();
        SetPanelAlpha(1.0f);
    }
}

void APackedColour::SetAlpha(TFLOAT a_fAlpha)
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
    if (m_iHasPlayer == 1) {
        TINT iLevel = GetTokenCount();
        m_strTokensString.Format(TS16_LITERAL("\000%\000d\000"), iLevel);
        SetCaption(m_strTokensString.GetString(0));
        if (iLevel <= 0) {
            m_pTokensText->m_iColour = MakeColour(0xE5, 0x33, 0x33, (TINT)(m_fAlpha * 255.0f));
        } else {
            m_pTokensText->m_iColour = MakeColour(0xFF, 0xFF, 0, (TINT)(m_fAlpha * 255.0f));
        }
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        SetPanelColours(-1, pPlayers->GetColour(GetCharacter()));
        for (TINT i = 0; i < 2; i++)
            m_apArrows[i]->Show();
    } else {
        SetCaption(TNULL);
        SetHint(TS16_LITERAL("\000-\000"));
        m_pTokensText->m_iColour = 0xE53333FF;
        SetPanelColours(g_uiPanelIdleColour, g_uiPanelIdleBackColour);
        for (TINT i = 0; i < 2; i++)
            m_apArrows[i]->m_uiFlags &= ~1;
    }
    m_pCursorText->m_uiFlags &= ~1;
    m_pFrame->SetColourA(m_iColourA);
    m_pFrame->SetColourB(m_iColourB);
    APackedColour oColour;
    oColour.m_uiValue = m_iColourB;
    oColour.SetAlpha(m_fAlpha);
    for (TINT i = 0; i < m_iCount; i++)
        ((T2GUIElement *)m_ppItems[i])->m_iColour = oColour.m_uiValue;
    const TFLOAT fZero = 0.0f;
    if (m_iSelected >= 0 && m_iSelected < m_iCount)
        SelectItem(m_iSelected);

    switch (m_iFadeState) {
    case 0:
        m_fFadeTime += a_fDeltaTime * 8.0f;
        if (m_fFadeTime > g_fListFadeEnd) {
            m_fFadeTime = g_fListFadeEnd;
            m_iFadeState = 2;
            m_fAlpha = fZero;
            m_pHolder->SetDimensions(m_fWidth, m_fHeight);
        } else {
            TFLOAT fOffset = (sinf(m_fFadeTime) - fPulseBase) * m_fWidth * 0.75f;
            m_pHolder->SetDimensions(m_fWidth + fOffset, m_fHeight + fOffset);
        }
        break;
    case 2:
        m_fAlpha += a_fDeltaTime * 4.0f;
        if (m_fAlpha > GetWantedAlpha()) {
            m_fAlpha = GetWantedAlpha();
            m_iFadeState = 5;
            m_fFadeTime = fZero;
        }
        SetPanelAlpha(m_fAlpha);
        break;
    case 5:
        m_fAlpha = GetWantedAlpha();
        SetPanelAlpha(m_fAlpha);
        break;
    case 3:
        m_fAlpha -= a_fDeltaTime * 4.0f;
        if (m_fAlpha < fZero) {
            m_fAlpha = fZero;
            m_iFadeState = 1;
            m_fFadeTime = g_fListFadeEnd;
        }
        SetPanelAlpha(m_fAlpha);
        break;
    case 1:
        m_fFadeTime -= a_fDeltaTime * 8.0f;
        if (m_fFadeTime < fZero) {
            m_fFadeTime = fZero;
            m_iFadeState = 4;
            m_fAlpha = GetWantedAlpha();
        }
        {
            TFLOAT fOffset = (sinf(m_fFadeTime) - fPulseBase) * m_fWidth * 0.75f;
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
    m_pItemHolder->GetDimensions(fWidth, fHeight);
    fHeight = 0.0f;
    TFLOAT fY = -8.0f;
    TFLOAT fArrowWidth, fArrowHeight;
    m_pCursorText->GetDimensions(fArrowWidth, fArrowHeight);
    TINT k = 0;
    for (TINT j = a_iSelected; j <= a_iSelected + 1 && j < m_iCount; j++, k++) {
        T2GUIElement *pItem = (T2GUIElement *)m_ppItems[j];
        pItem->m_iPivot = pItem->m_iAnchor = 0;
        ((T2GUIElement *)m_ppItems[j])->SetDimensions(fWidth, 48.0f);
        ((T2GUIElement *)m_ppItems[j])->SetTransform(0.0f, fHeight, 0.0f);
        m_pItemHolder->AddChildTail((T2GUIElement *)m_ppItems[j]);
        m_apArrows[k]->SetTransform(0.0f, fY, 0.0f);
        fHeight += 50.0f;
        fY += fArrowHeight + 50.0f;
    }
    const TFLOAT *pfRect = (const TFLOAT *)&m_apArrows[0]->m_oTransform;
    fWidth = pfRect[4];
    fHeight = pfRect[5];
    fY = m_apArrows[1]->m_oTransform.m_aVectors[2].y;
    m_pCursorText->SetTransform(0.0f, fY - (fHeight + fY) * 0.5f - fArrowHeight, 0.0f);
    m_pCursorText->m_iAlignment = 1;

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
        m_apArrows[0]->m_iColour = s_uiColourB;
        if (bFound)
            uiColour = s_uiColourA;
        else
            uiColour = s_uiColourB;
        m_apArrows[1]->m_iColour = uiColour;
    } else if (a_iSelected == m_iCount - 1 || a_iSelected == m_iCount - 2) {
        TBOOL bFound = TFALSE;
        for (TINT i = m_iCount - 1; i >= 0; i--) {
            if (m_ppItems[i]->IsWeaponUnlocked()) {
                bFound = TTRUE;
                break;
            }
        }
        TUINT32 uiColour;
        m_apArrows[1]->m_iColour = s_uiColourB;
        if (bFound)
            uiColour = s_uiColourA;
        else
            uiColour = s_uiColourB;
        m_apArrows[0]->m_iColour = uiColour;
    } else {
        m_apArrows[1]->m_iColour = s_uiColourA;
        m_apArrows[0]->m_iColour = s_uiColourA;
    }
    m_pCursorText->m_iColour = -1;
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
            if (m_iHasPlayer == 1 && m_iFadeState == 5) {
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
                        pInfo->SetWeapon(iWeapon, m_ppItems[m_iSelected]->m_strPictureName.m_pBuffer);
                        AGameStateController::ms_pSingleton->PushState(pInfo);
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
    m_pFrame->SetColourA(g_uiPanelIdleColour);
    m_pFrame->SetColourB(g_uiPanelIdleBackColour);
    m_ppItems[m_iSelected]->SetSelected(TFALSE, 0);
    m_iController = 0;
    m_iActive = 0;
    m_iHasPlayer = 2;
    for (TINT i = 0; i < m_iCount; i++) {
        m_ppItems[i]->m_iDisabled = 1;
        m_ppItems[i]->UpdateUpgradeBars();
    }
}

void AWeaponUpgradeList::SetPlayer(TINT a_iController)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    m_iController = a_iController;
    m_iActive = 1;
    m_iHasPlayer = 1;
    TINT iCharacter = pPlayers->GetCharacterOfController(a_iController);
    m_pFrame->SetColourA(m_iColourA);
    m_pFrame->SetColourB(pPlayers->GetColour(iCharacter));
    m_iSelected = 0;
    for (TINT i = 0; i < m_iCount; i++) {
        m_ppItems[i]->m_iDisabled = 0;
        m_ppItems[i]->UpdateUpgradeBars();
    }
    ScrollTo(m_iSelected);
    SetTitle(GetTitle());
    SetHint(GetCharacterTitle());
    SetCaption(m_strTokensString.GetString(0));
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
    if (m_iHasPlayer == 1)
        return 1.0f;
    return 0.5f;
}

// --- AWeaponUpgradeItem ---

AWeaponUpgradeItem::AWeaponUpgradeItem(AWeaponUpgradeList *a_pOwner)
    : m_pName(TNULL), m_pLevel(TNULL), m_pPicture(TNULL), m_pHighlightBar(TNULL), m_fPulseAngle(0.0f),
      m_iDisabled(0), m_pList(a_pOwner), m_iStartLevel(0), m_iLevel(0)
{
    for (TINT i = 0; i < 3; i++) {
        m_apProgressBars[i] = TNULL;
        m_apBarFrames[i] = TNULL;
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
    if (m_pHighlightBar) {
        m_pHighlightBar->RemoveFromParent();
        delete m_pHighlightBar;
    }
    for (TINT i = 0; i < 3; i++) {
        if (m_apProgressBars[i]) {
            m_apProgressBars[i]->RemoveFromParent();
            delete m_apProgressBars[i];
        }
        if (m_apBarFrames[i]) {
            m_apBarFrames[i]->RemoveFromParent();
            delete m_apBarFrames[i];
        }
    }
}

TBOOL AWeaponUpgradeItem::IsFullyUpgraded()
{
    return m_iLevel > 2;
}

// Two pointers in .sdata; their strings sit here in .rodata.
const TWCHAR *g_pwszMaximumWeaponName __asm__("g_pwszMaximumWeaponName") = TS16_LITERAL("\000M\000a\000x\000i\000m\000u\000m\000 \000w\000e\000a\000p\000o\000n\000 \000n\000a\000m\000e\000 \000w\000i\000d\000t\000h\000");

const TWCHAR *g_pwszUnknownWeapon __asm__("g_pwszUnknownWeapon") = TS16_LITERAL("\000?\000?\000?\000");

// Shows the level string in the level text and sets the text's width to
// fit it. Each branch of UpdateUpgradeBars calls it: the original has the code
// twice before the compiler merged the two copies' ends (cross-jumping runs
// after scheduling, so each copy's argument setup is scheduled with the
// rest of its copy). It is file-local: the original has no out-of-line
// copy (an inline member of a class whose vtable this unit writes gets
// one after the static initialiser, with its 0.75f).
static inline void UpdateLevelText(AWeaponUpgradeItem *a_pThis)
{
    const TWCHAR *pText = a_pThis->m_strLevelString.GetString(0);
    T2GUITextBox *pLabel = a_pThis->m_pLevel;
    pLabel->m_wszText = (void *)pText;
    pLabel->m_iHeightDirty = 1;
    TFLOAT fWidth = AMenuFont::ms_pElektronFont->GetWidth(a_pThis->m_strLevelString.GetString(0), 0.75f);
    pLabel = a_pThis->m_pLevel;
    pLabel->m_fWidth = fWidth;
    pLabel->m_iHeightDirty = 1;
}

void AWeaponUpgradeItem::Create(TINT a_iText, const TCHAR *a_szName, TINT a_iUnk9C, TINT a_iUnkA0)
{
    m_iDisabled = a_iUnkA0;
    m_iWeapon = a_iUnk9C;
    m_strPictureName = a_szName;
    T2GUITextureSection *pEntry = T2GUITextureSectionManager_GetTextureSection(a_szName);

    m_pPicture = new T2GUIRectangle();
    m_pPicture->Create((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pPicture->m_iPivot = m_pPicture->m_iAnchor = 3;
    SetMaterial(m_pPicture, pEntry);
    AddChildTail(m_pPicture);

    const TWCHAR *wszName = T2Locale::ms_pSingleton->GetString(a_iText);
    m_pName = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pName, AMenuFont::ms_pSingleton, 10.0f);
    m_pName->SetScale(0.75f);
    m_pName->SetAttachment(3, 6);
    m_pName->SetTransform((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft) * 0.5f, 0.0f, 0.0f);
    m_pName->m_iColour = -1;
    if (IsWeaponUnlocked())
        m_pName->SetText(wszName);
    else
        m_pName->SetText(g_pwszUnknownWeapon);
    m_pName->m_iAlignment = 0;
    TFLOAT fWidth = AMenuFont::ms_pSingleton->GetWidth(wszName, 0.75f);
    m_pName->SetLayoutWidth(TMath::Min(fWidth, AMenuFont::ms_pSingleton->GetWidth(g_pwszMaximumWeaponName, 0.75f)));
    AddChildTail(m_pName);

    T2GUITextureSection *pBar = T2GUITextureSectionManager_GetTextureSection("WeaponProgressBar");
    TFLOAT fY = 8.0f;
    TFLOAT fX = (TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft) + fY;
    for (TINT i = 0; i < 3; i++) {
        const TFLOAT fFrameWidth = 44.0f;
        const TFLOAT fFrameHeight = 16.0f;
        const TFLOAT fBarWidth = 40.0f;
        const TFLOAT fBarHeight = 12.0f;
        m_apProgressBars[i] = new T2GUIRectangle();
        m_apProgressBars[i]->Create(fBarWidth, fBarHeight);
        SetMaterial(m_apProgressBars[i], pBar);
        m_apProgressBars[i]->m_iPivot = m_apProgressBars[i]->m_iAnchor = 3;
        m_apProgressBars[i]->SetTransform(fX + 2.0f, fY, 0.0f);
        m_apProgressBars[i]->SetColour(g_uiBarFullColour);
        m_aBarSizes[i].Set(fBarWidth, fBarHeight);

        m_apBarFrames[i] = new T2GUIRectangle();
        m_apBarFrames[i]->Create(fFrameWidth, fFrameHeight);
        SetMaterial(m_apBarFrames[i], pBar);
        m_apBarFrames[i]->m_iPivot = m_apBarFrames[i]->m_iAnchor = 3;
        m_apBarFrames[i]->SetTransform(fX, fY, 0.0f);
        m_apBarFrames[i]->SetColour(g_uiBarFrameColour);
        fX += 46.0f;
        AddChildTail(m_apProgressBars[i]);
        AddChildTail(m_apBarFrames[i]);
    }
    m_strLevelString.Format(TS16_LITERAL("\000-\000"));

    m_pLevel = new T2GUITextBox();
    T2GUITextBox_SetFont(m_pLevel, AMenuFont::ms_pElektronFont, 10.0f);
    m_pLevel->SetScale(0.75f);
    m_pLevel->SetAttachment(5, 5);
    m_pLevel->m_iColour = -1;
    m_pLevel->m_iAlignment = 1;
    UpdateLevelText(this);
    AddChildTail(m_pLevel);

    TINT iWeapon = m_iWeapon;
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    m_iLevel = m_iStartLevel = pManager->GetLevel(AWeaponManager::GetWeaponOwner(iWeapon), iWeapon) + 1;
    UpdateUpgradeBars();

    T2GUITextureSection *pHighlight = T2GUITextureSectionManager_GetTextureSection("HighlightBar");
    m_pHighlightBar = new T2GUIRectangle();
    m_pHighlightBar->Create((TFLOAT)(pHighlight->m_iRight - pHighlight->m_iLeft), (TFLOAT)(pHighlight->m_iBottom - pHighlight->m_iTop));
    SetMaterial(m_pHighlightBar, pHighlight);
    m_pHighlightBar->m_iPivot = m_pHighlightBar->m_iAnchor = 4;
    m_pHighlightBar->SetFlag(1, m_iDisabled == 0);
    AddChildHead(m_pHighlightBar);
    TFLOAT fW, fH;
    GetDimensions(fW, fH);
    SetDimensions(fW, 48.0f);
}

TBOOL AWeaponUpgradeItem::AddUpgradeTokens(TINT a_iAmount)
{
    if (m_iLevel <= 2) {
        AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
        TINT iTotal = pManager->GetPhaseShiftValue(m_iWeapon, m_iLevel);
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
                pManager5->SetLevel(m_pList->GetPlayerIndex(), m_iWeapon, m_iLevel);
                m_iLevel = m_iLevel + 1;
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
    if ((TUINT32)m_iLevel <= 2) {
        TINT i = 0;
        for (i = 0; i < m_iLevel; i++) {
            m_apProgressBars[i]->SetDimensions(m_aBarSizes[i].x, m_aBarSizes[i].y);
            m_apProgressBars[i]->m_iColour = g_uiBarFullColour;
            m_apBarFrames[i]->m_iColour = g_uiBarFrameColour;
        }
        TINT iTotal = AWeaponManager::ms_pSingleton->GetPhaseShiftValue(m_iWeapon, m_iLevel);
        TINT iHave = AWeaponManager::ms_pSingleton->GetUses(m_pList->GetPlayerIndex(), m_iWeapon);
        TFLOAT fRatio = (TFLOAT)iHave / (TFLOAT)iTotal;
        if (i <= 2) {
            m_apProgressBars[i]->SetDimensions(m_aBarSizes[i].x * fRatio, m_aBarSizes[i].y);
            APackedColour oColour;
            oColour.m_uiValue = g_uiBarFullColour;
            oColour.SetAlpha(0.5f);
            m_apProgressBars[i]->m_iColour = oColour.m_uiValue;
            m_apBarFrames[i]->m_iColour = g_uiBarFrameColour;
        }
        TINT iRemaining = iTotal - iHave;
        for (i++; i <= 2; i++) {
            m_apProgressBars[i]->SetDimensions(0.0f, m_aBarSizes[i].y);
            m_apBarFrames[i]->m_iColour = g_uiBarFrameColour;
        }
        if (IsWeaponUnlocked())
            m_strLevelString.Format(TS16_LITERAL("\000%\000d\000"), iRemaining);
        else
            m_strLevelString.Format(TS16_LITERAL("\000?\000?\000?\000"));
        UpdateLevelText(this);
    } else {
        for (TINT i = 0; i <= 2; i++)
            m_apProgressBars[i]->SetDimensions(m_aBarSizes[i].x, m_aBarSizes[i].y);
        m_strLevelString.Format(TS16_LITERAL("\000\000"));
        UpdateLevelText(this);
    }
}

void AWeaponUpgradeItem::SetSelected(TBOOL a_bSelected, TUINT32 a_uiColour)
{
    if (m_pHighlightBar) {
        TBOOL bShow = TFALSE;
        if (a_bSelected)
            bShow = m_iDisabled == 0;
        m_pHighlightBar->SetFlag(1, bShow);
        if (a_bSelected && m_iDisabled == 0) {
            TFLOAT fWidth, fHeight;
            GetDimensions(fWidth, fHeight);
            m_pHighlightBar->SetDimensions(fWidth, fHeight);
            m_pHighlightBar->m_iColour = a_uiColour;
            m_fPulseAngle = 0.0f;
        } else {
            m_fPulseAngle = 0.0f;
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
        TUINT32 uiA = m_apProgressBars[i]->m_iColour;
        iR = uiA >> 24;
        iG = (uiA >> 16) & 0xFF;
        iB = (uiA >> 8) & 0xFF;
        iAlphaChild = uiA & 0xFF;
        m_apProgressBars[i]->m_iColour = PackColourBytes(iR, iG, iB, TMath::Min(iAlphaChild, iAlpha));

        TUINT32 uiB = m_apBarFrames[i]->m_iColour;
        iR = uiB >> 24;
        iG = (uiB >> 16) & 0xFF;
        iB = (uiB >> 8) & 0xFF;
        iAlphaChild = uiB & 0xFF;
        m_apBarFrames[i]->m_iColour = PackColourBytes(iR, iG, iB, TMath::Min(iAlphaChild, iAlpha));
    }
    TFLOAT fAlpha = iAlpha * 0.003921569f;
    if (m_iDisabled != 0)
        m_pLevel->m_iColour = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(fAlpha * 255.0f));
    else
        m_pLevel->m_iColour = MakeColour(0xFF, 0xFF, 0, (TINT)(fAlpha * 255.0f));
    T2GUIElement::Render();
}

void AWeaponUpgradeItem::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIRectangle *pElement = m_pHighlightBar;
    if (pElement->IsVisible() && m_iDisabled == 0) {
        m_fPulseAngle += a_fDeltaTime * 4.0f;
        TMath::NormaliseAngle(m_fPulseAngle);
    } else {
        m_fPulseAngle = 0.0f;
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

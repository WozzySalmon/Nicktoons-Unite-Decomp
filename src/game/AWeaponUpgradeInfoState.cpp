// Unit 0x7F1D56A0-0x7F1D5DCC: AWeaponUpgradeInfoState.
#include <new>
#include "toshi/TColor.h"
// Its "[ERROR] %s is to long..." is the second string of this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AWeaponManager.h"
#include "game/T2GUITextureSectionManager.h"

TDEFINE_CLASS(AWeaponUpgradeInfoState, ANTGameState, 0x0, 4);

AWeaponUpgradeInfoState::AWeaponUpgradeInfoState()
    : m_iCloseRequested(0), m_pText(TNULL), m_pTextHolder(TNULL), m_pFrame(TNULL)
{
    // Stored after the string is released: a local.
    AInputMap *pInputMap = AInputMapManager::ms_pSingleton->FindMap(TPString8::Create(TStringPools::GetTPString8Pool(), "GoddardInterfaceMap"));
    m_pInputMap = pInputMap;
}

// The text ids of the 16 upgrades (include/game/TUnk8009A1E8.h); the second
// pair is used when the upgrade belongs to a character the player has.
extern const TUpgradeText ms_aUpgradeText[16] = {
    { 0x403, 0x77, 0x139, 0x77 }, { 0x13A, 0x76, 0x13B, 0x76 },
    { 0x13C, 0x76, 0x13D, 0x76 }, { 0x13E, 0x77, 0x13F, 0x76 },
    { 0x402, 0x78, 0x140, 0x77 }, { 0x141, 0x78, 0x142, 0x78 },
    { 0x401, 0x78, 0x143, 0x78 }, { 0x400, 0x77, 0x144, 0x76 },
    { 0x3F9, 0x77, 0x3FA, 0x77 }, { 0x3FB, 0x78, 0x145, 0x77 },
    { 0x3FC, 0x78, 0x3FD, 0x78 }, { 0x3FE, 0x77, 0x3FF, 0x76 },
    { 0x404, 0x77, 0x146, 0x77 }, { 0x147, 0x77, 0x148, 0x77 },
    { 0x406, 0x77, 0x149, 0x76 }, { 0x405, 0x78, 0x14A, 0x77 },
};

extern TCHAR g_apszFrameStyle[];

// The format of the wide text: "%s\n%s" as 16-bit characters.
extern const TWCHAR ms_wszFormat[] = { '%', 's', '\n', '%', 's', 0 };

AWeaponUpgradeInfoState::~AWeaponUpgradeInfoState()
{
}

TBOOL AWeaponUpgradeInfoState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iCloseRequested != 0) {
        RemoveSelf();
        return TTRUE;
    }

    return AGameState::OnUpdate(a_fDeltaTime);
}

void AWeaponUpgradeInfoState::SetWeapon(TINT a_iIndex, const TCHAR *a_szName)
{
    m_iUpgrade = a_iIndex;
    m_strPictureName = a_szName;
}

void AWeaponUpgradeInfoState::OnInsertion()
{
    AGameState::OnInsertion();

    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pText = new T2GUITextBox();
    TINT iIndex = m_iUpgrade;
    T2GUIFont *pFont = g_pMenuFont;
    AWeaponManager *pManager = AWeaponManager::ms_pSingleton;
    TINT iId, iName;
    if (pManager->GetLevel(AWeaponManager::GetWeaponOwner(iIndex), iIndex) == 1) {
        iId = ms_aUpgradeText[m_iUpgrade].m_iId2;
        iName = ms_aUpgradeText[m_iUpgrade].m_iName2;
    } else {
        iId = ms_aUpgradeText[m_iUpgrade].m_iId1;
        iName = ms_aUpgradeText[m_iUpgrade].m_iName1;
    }
    T2Locale *pLocale = T2Locale::ms_pSingleton;
    const TWCHAR *pText1 = pLocale->GetString(iId);
    const TWCHAR *pText2 = pLocale->GetString(iName);
    TStringManager::String16Format(m_wszText, 0x12C, ms_wszFormat, pText1, pText2);

    m_pText->SetFont(pFont, fWidth * 0.7f);
    m_pText->SetText(m_wszText);
    m_pText->SetAttachment(4, 4);
    m_pText->SetTransform(0.0f, 15.0f, 0.0f);

    TFLOAT fWidth2, fHeight2;
    m_pText->GetDimensions(fWidth2, fHeight2);
    m_pTextHolder = new T2GUIRectangle();
    m_pTextHolder->Create(fWidth * 0.85f, fHeight2 + 116.0f);
    m_pTextHolder->SetAttachment(4, 4);
    m_pTextHolder->SetColour(MakeColourFromFloats(1.0f, 1.0f, 1.0f, 0.0f));
    m_pTextHolder->m_uiFlags |= 1;

    m_pFrame = new AGUIFrame(MakeColourFromFloats(1.0f, 1.0f, 1.0f, 1.0f), MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f), 1, 1, (const TCHAR **)g_apszFrameStyle);
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(m_strPictureName.m_pBuffer);
    m_pPicture = new T2GUIRectangle();
    m_pPicture->Create(48.0f, 48.0f);
    m_pPicture->SetAttachment(1, 1);
    m_pPicture->SetMaterial(pSection);
    m_pPicture->SetTransform(0.0f, 15.0f, 0.0f);

    m_pTextHolder->AddChildTail(m_pFrame);
    m_pTextHolder->AddChildTail(m_pText);
    m_pTextHolder->AddChildTail(m_pPicture);
    pRoot->AddChildTail(m_pTextHolder);
    m_pFrame->HideText();
}

void AWeaponUpgradeInfoState::OnRemoval()
{
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        delete m_pPicture;
        m_pPicture = TNULL;
    }
    if (m_pText) {
        m_pText->RemoveFromParent();
        delete m_pText;
        m_pText = TNULL;
    }
    if (m_pFrame) {
        m_pFrame->RemoveFromParent();
        delete m_pFrame;
        m_pFrame = TNULL;
    }
    if (m_pTextHolder) {
        m_pTextHolder->RemoveFromParent();
        delete m_pTextHolder;
        m_pTextHolder = TNULL;
    }
    AGameState::OnRemoval();
}

void AWeaponUpgradeInfoState::OnActivate()
{
}

void AWeaponUpgradeInfoState::OnDeactivate()
{
}

TBOOL AWeaponUpgradeInfoState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType == 0) {
        m_iCloseRequested = TTRUE;
        return TTRUE;
    }

    return TFALSE;
}

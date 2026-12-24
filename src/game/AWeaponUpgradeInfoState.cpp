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

TDEFINE_CLASS(AWeaponUpgradeInfoState, ANTGameState, 0x0, 4);

AWeaponUpgradeInfoState::AWeaponUpgradeInfoState()
    : m_iUnk58(0), m_pUnk5C(TNULL), m_pUnk60(TNULL), m_pUnk68(TNULL)
{
    // Stored after the string is released: a local.
    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(TPString8::Create(TStringPools::GetTPString8Pool(), "GoddardInterfaceMap"));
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

extern TCHAR lbl_800A5004[];

// The format of the wide text: "%s\n%s" as 16-bit characters.
extern const TWCHAR ms_wszFormat[] = { '%', 's', '\n', '%', 's', 0 };

AWeaponUpgradeInfoState::~AWeaponUpgradeInfoState()
{
}

TBOOL AWeaponUpgradeInfoState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iUnk58 != 0) {
        RemoveSelf();
        return TTRUE;
    }

    return AGameState::OnUpdate(a_fDeltaTime);
}

void AWeaponUpgradeInfoState::SetWeapon(TINT a_iIndex, const TCHAR *a_szName)
{
    m_iUpgrade = a_iIndex;
    m_strUnk2C8 = a_szName;
}

void AWeaponUpgradeInfoState::OnInsertion()
{
    AGameState::OnInsertion();

    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(fWidth, fHeight);

    m_pUnk5C = new T2GUITextBox();
    TINT iIndex = m_iUpgrade;
    AMenuFont *pFont = AMenuFont::ms_pSingleton;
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

    Unk7F2AE9D0(m_pUnk5C, pFont, fWidth * 0.7f);
    m_pUnk5C->SetText(m_wszText);
    m_pUnk5C->SetAttachment(4, 4);
    m_pUnk5C->SetTransform(0.0f, 15.0f, 0.0f);

    TFLOAT fWidth2, fHeight2;
    m_pUnk5C->GetDimensions(fWidth2, fHeight2);
    m_pUnk60 = new T2GUIRectangle();
    Create(m_pUnk60, fWidth * 0.85f, fHeight2 + 116.0f);
    m_pUnk60->SetAttachment(4, 4);
    m_pUnk60->SetColour(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 0.0f));
    m_pUnk60->m_uiFlags |= 1;

    m_pUnk68 = new AGUIFrame(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f), Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f), 1, 1, (const TCHAR **)lbl_800A5004);
    T2GUITextureSection *pSection = Unk7F2AECAC(m_strUnk2C8.m_pBuffer);
    m_pUnk64 = new T2GUIRectangle();
    Create(m_pUnk64, 48.0f, 48.0f);
    m_pUnk64->SetAttachment(1, 1);
    SetMaterial(m_pUnk64, pSection);
    m_pUnk64->SetTransform(0.0f, 15.0f, 0.0f);

    m_pUnk60->AddChildTail(m_pUnk68);
    m_pUnk60->AddChildTail(m_pUnk5C);
    m_pUnk60->AddChildTail(m_pUnk64);
    pRoot->AddChildTail(m_pUnk60);
    m_pUnk68->HideText();
}

void AWeaponUpgradeInfoState::OnRemoval()
{
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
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
        m_iUnk58 = TTRUE;
        return TTRUE;
    }

    return TFALSE;
}

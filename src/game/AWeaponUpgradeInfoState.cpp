// Unit 0x7F1D56A0-0x7F1D5DCC: AWeaponUpgradeInfoState.
#include <new>
#include "toshi/TColor.h"
// Its "[ERROR] %s is to long..." is the second string of this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/AGameplayData.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AWeaponManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ALocaleString.h"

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
    { ALocaleString::MENU_GHOSTPUNCH_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_GHOSTPUNCH_UPGRADE2, ALocaleString::Weapon_PowerUse_Medium },
    { ALocaleString::MENU_OVERSHADOW_UPGRADE1, ALocaleString::Weapon_PowerUse_Low,
      ALocaleString::MENU_OVERSHADOW_UPGRADE2, ALocaleString::Weapon_PowerUse_Low },
    { ALocaleString::MENU_PHASE_UPGRADE1, ALocaleString::Weapon_PowerUse_Low,
      ALocaleString::MENU_PHASE_UPGRADE2, ALocaleString::Weapon_PowerUse_Low },
    { ALocaleString::MENU_GHOSTWAIL_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_GHOSTWAIL_UPGRADE2, ALocaleString::Weapon_PowerUse_Low },
    { ALocaleString::MENU_BUBBLEBOMB_UPGRADE1, ALocaleString::Weapon_PowerUse_High,
      ALocaleString::MENU_BUBBLEBOMB_UPGRADE2, ALocaleString::Weapon_PowerUse_Medium },
    { ALocaleString::MENU_SOAKSPONGE_UPGRADE1, ALocaleString::Weapon_PowerUse_High,
      ALocaleString::MENU_SOAKSPONGE_UPGRADE2, ALocaleString::Weapon_PowerUse_High },
    { ALocaleString::MENU_DOODLEBOB_UPGRADE1, ALocaleString::Weapon_PowerUse_High,
      ALocaleString::MENU_DOODLEBOB_UPGRADE2, ALocaleString::Weapon_PowerUse_High },
    { ALocaleString::MENU_FOAMGLOVES_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_FOAMGLOVES_UPGRADE2, ALocaleString::Weapon_PowerUse_Low },
    { ALocaleString::MENU_TORNADO_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_TORNADO_UPGRADE2, ALocaleString::Weapon_PowerUse_Medium },
    { ALocaleString::MENU_SHRINK_UPGRADE1, ALocaleString::Weapon_PowerUse_High,
      ALocaleString::MENU_SHRINK_UPGRADE2, ALocaleString::Weapon_PowerUse_Medium },
    { ALocaleString::MENU_FLARE_UPGRADE1, ALocaleString::Weapon_PowerUse_High,
      ALocaleString::MENU_FLARE_UPGRADE2, ALocaleString::Weapon_PowerUse_High },
    { ALocaleString::MENU_QBACK_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_QBACK_UPGRADE2, ALocaleString::Weapon_PowerUse_Low },
    { ALocaleString::MENU_STARFLINGER_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_STARFLINGER_UPGRADE2, ALocaleString::Weapon_PowerUse_Medium },
    { ALocaleString::MENU_MEDICINAL_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_MEDICINAL_UPGRADE2, ALocaleString::Weapon_PowerUse_Medium },
    { ALocaleString::MENU_CLEFT_UPGRADE1, ALocaleString::Weapon_PowerUse_Medium,
      ALocaleString::MENU_CLEFT_UPGRADE2, ALocaleString::Weapon_PowerUse_Low },
    { ALocaleString::MENU_FREEZEGLOVE_UPGRADE1, ALocaleString::Weapon_PowerUse_High,
      ALocaleString::MENU_FREEZEGLOVE_UPGRADE2, ALocaleString::Weapon_PowerUse_Medium },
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
    TINT iText, iPowerUse;
    if (pManager->GetLevel(AWeaponManager::GetWeaponOwner(iIndex), iIndex) == 1) {
        iText = ms_aUpgradeText[m_iUpgrade].m_iText2;
        iPowerUse = ms_aUpgradeText[m_iUpgrade].m_iPowerUse2;
    } else {
        iText = ms_aUpgradeText[m_iUpgrade].m_iText1;
        iPowerUse = ms_aUpgradeText[m_iUpgrade].m_iPowerUse1;
    }
    T2Locale *pLocale = T2Locale::ms_pSingleton;
    const TWCHAR *pText1 = pLocale->GetString(iText);
    const TWCHAR *pText2 = pLocale->GetString(iPowerUse);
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

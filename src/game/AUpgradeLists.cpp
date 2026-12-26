// Unit 0x7F1D3A94-0x7F1D41B4: the four upgrade lists of the weapon upgrade
// screen, one per character (they derive from AWeaponUpgradeList,
// include/game/AWeaponUpgradeList.h).

#include <new>
#include "game/AJimmyUpgradeList.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

// --- The four lists ---

inline const TCHAR *ABobUpgradeList::UnkEmpty()
{
    return "";
}

AJimmyUpgradeList::AJimmyUpgradeList(TINT a_iAnchor, TINT a_iPivot, TINT a_iColourA, TINT a_iColourB, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : AWeaponUpgradeList(a_iAnchor, a_iPivot, a_iColourA, a_iColourB, a_fWidth, a_fHeight)
{
}

ATimmyUpgradeList::ATimmyUpgradeList(TINT a_iAnchor, TINT a_iPivot, TINT a_iColourA, TINT a_iColourB, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : AWeaponUpgradeList(a_iAnchor, a_iPivot, a_iColourA, a_iColourB, a_fWidth, a_fHeight)
{
}

ADannyUpgradeList::ADannyUpgradeList(TINT a_iAnchor, TINT a_iPivot, TINT a_iColourA, TINT a_iColourB, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : AWeaponUpgradeList(a_iAnchor, a_iPivot, a_iColourA, a_iColourB, a_fWidth, a_fHeight)
{
}

ABobUpgradeList::ABobUpgradeList(TINT a_iAnchor, TINT a_iPivot, TINT a_iColourA, TINT a_iColourB, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : AWeaponUpgradeList(a_iAnchor, a_iPivot, a_iColourA, a_iColourB, a_fWidth, a_fHeight)
{
}

const TWCHAR *ADannyUpgradeList::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Danny);
}

const TWCHAR *ATimmyUpgradeList::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Timmy);
}

const TWCHAR *ABobUpgradeList::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Bob);
}

const TWCHAR *AJimmyUpgradeList::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Jimmy);
}

// Each list builds four items: the text id, the picture's name, a slot and
// whether the player has no upgrade yet. (The base declares an int result;
// the original's code leaves r3 alone.)
// The item's address is Toshi's array-accessor form (index * size + base),
// which puts the offset first in the add.
TINT AJimmyUpgradeList::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new AWeaponUpgradeItem *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new AWeaponUpgradeItem(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(AWeaponUpgradeItem *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(ALocaleString::Weapon_VortexBlower_Text1, "AirBlaster", 8, m_iHasPlayer == 0);
    m_ppItems[1]->Create(ALocaleString::Weapon_ShrinkAScope_Text1, "ShrinkAScope", 9, m_iHasPlayer == 0);
    m_ppItems[2]->Create(ALocaleString::Weapon_NeutronFlare_Text1, "FlareGun", 10, m_iHasPlayer == 0);
    m_ppItems[3]->Create(ALocaleString::Weapon_QuarterBackGear_Text1, "Helmet", 11, m_iHasPlayer == 0);
}

TINT AJimmyUpgradeList::GetPlayerIndex()
{
    return 0;
}

TINT ABobUpgradeList::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new AWeaponUpgradeItem *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new AWeaponUpgradeItem(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(AWeaponUpgradeItem *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(ALocaleString::Weapon_FoamGlovesOfDoom_Text1, "KarateIcon", 7, m_iHasPlayer == 0);
    m_ppItems[1]->Create(ALocaleString::Weapon_SoakSponge_Text1, "Soak", 5, m_iHasPlayer == 0);
    m_ppItems[2]->Create(ALocaleString::Weapon_DoodleBobLureThrower_Text1, "DoodleBob", 6, m_iHasPlayer == 0);
    m_ppItems[3]->Create(ALocaleString::Weapon_BubbleBlower_Text1, "BubbleBomb", 4, m_iHasPlayer == 0);
}

TINT ABobUpgradeList::GetPlayerIndex()
{
    return 2;
}

TINT ATimmyUpgradeList::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new AWeaponUpgradeItem *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new AWeaponUpgradeItem(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(AWeaponUpgradeItem *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(ALocaleString::Weapon_PocketPoofer_Text1, "PocketPoofer", 12, m_iHasPlayer == 0);
    m_ppItems[1]->Create(ALocaleString::Weapon_FreezeRay_Text1, "FreezeRay", 15, m_iHasPlayer == 0);
    m_ppItems[2]->Create(ALocaleString::Weapon_CleftAttack_Text1, "CleftBoyWonder", 14, m_iHasPlayer == 0);
    m_ppItems[3]->Create(ALocaleString::Weapon_Remedy_Text1, "Remedy", 13, m_iHasPlayer == 0);
}

TINT ATimmyUpgradeList::GetPlayerIndex()
{
    return 1;
}

TINT ADannyUpgradeList::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new AWeaponUpgradeItem *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new AWeaponUpgradeItem(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(AWeaponUpgradeItem *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(ALocaleString::Weapon_GhostPunch_Text1, "GhostPunch", 0, m_iHasPlayer == 0);
    m_ppItems[1]->Create(ALocaleString::Weapon_OverShadow_Text1, "OverShadow", 1, m_iHasPlayer == 0);
    m_ppItems[2]->Create(ALocaleString::Weapon_PhaseShift_Text1, "GhostThingy", 2, m_iHasPlayer == 0);
    m_ppItems[3]->Create(ALocaleString::Weapon_GhostWail_Text1, "GhostWail", 3, m_iHasPlayer == 0);
}

TINT ADannyUpgradeList::GetPlayerIndex()
{
    return 3;
}

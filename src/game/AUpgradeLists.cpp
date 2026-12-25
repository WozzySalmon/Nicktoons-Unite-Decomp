// Unit 0x7F1D3A94-0x7F1D41B4: the four upgrade lists of the weapon upgrade
// screen, one per character (they derive from AWeaponUpgradeList,
// include/game/AWeaponUpgradeList.h).

#include <new>
#include "game/AJimmyUpgradeList.h"
#include "toshi/T2Locale.h"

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
    return T2Locale::ms_pSingleton->GetString(0x65);
}

const TWCHAR *ATimmyUpgradeList::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(0x63);
}

const TWCHAR *ABobUpgradeList::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(0x64);
}

const TWCHAR *AJimmyUpgradeList::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(0x62);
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
    m_ppItems[0]->Create(0x66, "AirBlaster", 8, m_iHasPlayer == 0);
    m_ppItems[1]->Create(0x67, "ShrinkAScope", 9, m_iHasPlayer == 0);
    m_ppItems[2]->Create(0x68, "FlareGun", 10, m_iHasPlayer == 0);
    m_ppItems[3]->Create(0x69, "Helmet", 11, m_iHasPlayer == 0);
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
    m_ppItems[0]->Create(0x71, "KarateIcon", 7, m_iHasPlayer == 0);
    m_ppItems[1]->Create(0x6F, "Soak", 5, m_iHasPlayer == 0);
    m_ppItems[2]->Create(0x70, "DoodleBob", 6, m_iHasPlayer == 0);
    m_ppItems[3]->Create(0x6E, "BubbleBomb", 4, m_iHasPlayer == 0);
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
    m_ppItems[0]->Create(0x6A, "PocketPoofer", 12, m_iHasPlayer == 0);
    m_ppItems[1]->Create(0x6D, "FreezeRay", 15, m_iHasPlayer == 0);
    m_ppItems[2]->Create(0x6C, "CleftBoyWonder", 14, m_iHasPlayer == 0);
    m_ppItems[3]->Create(0x6B, "Remedy", 13, m_iHasPlayer == 0);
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
    m_ppItems[0]->Create(0x72, "GhostPunch", 0, m_iHasPlayer == 0);
    m_ppItems[1]->Create(0x73, "OverShadow", 1, m_iHasPlayer == 0);
    m_ppItems[2]->Create(0x74, "GhostThingy", 2, m_iHasPlayer == 0);
    m_ppItems[3]->Create(0x75, "GhostWail", 3, m_iHasPlayer == 0);
}

TINT ADannyUpgradeList::GetPlayerIndex()
{
    return 3;
}

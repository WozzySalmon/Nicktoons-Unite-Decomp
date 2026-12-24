// Unit 0x7F1D3A94-0x7F1D41B4: the four upgrade lists of the weapon upgrade
// screen, one per character (they derive from TUnk7F1D08E0,
// include/game/TUnk7F1D08E0.h).

#include <new>
#include "game/TUnk7F1D3A94.h"
#include "toshi/T2Locale.h"

// --- The four lists ---

inline const TCHAR *TUnk7F1D3B48::UnkEmpty()
{
    return "";
}

TUnk7F1D3A94::TUnk7F1D3A94(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : TUnk7F1D08E0(a_iUnk6C, a_iUnk70, a_iUnk5C, a_iUnk60, a_fWidth, a_fHeight)
{
}

TUnk7F1D3AD0::TUnk7F1D3AD0(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : TUnk7F1D08E0(a_iUnk6C, a_iUnk70, a_iUnk5C, a_iUnk60, a_fWidth, a_fHeight)
{
}

TUnk7F1D3B0C::TUnk7F1D3B0C(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : TUnk7F1D08E0(a_iUnk6C, a_iUnk70, a_iUnk5C, a_iUnk60, a_fWidth, a_fHeight)
{
}

TUnk7F1D3B48::TUnk7F1D3B48(TINT a_iUnk6C, TINT a_iUnk70, TINT a_iUnk5C, TINT a_iUnk60, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : TUnk7F1D08E0(a_iUnk6C, a_iUnk70, a_iUnk5C, a_iUnk60, a_fWidth, a_fHeight)
{
}

const TWCHAR *TUnk7F1D3B0C::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(0x65);
}

const TWCHAR *TUnk7F1D3AD0::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(0x63);
}

const TWCHAR *TUnk7F1D3B48::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(0x64);
}

const TWCHAR *TUnk7F1D3A94::GetTitle()
{
    return T2Locale::ms_pSingleton->GetString(0x62);
}

// Each list builds four items: the text id, the picture's name, a slot and
// whether the player has no upgrade yet. (The base declares an int result;
// the original's code leaves r3 alone.)
// The item's address is Toshi's array-accessor form (index * size + base),
// which puts the offset first in the add.
TINT TUnk7F1D3A94::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new TUnk7F1D2778 *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new TUnk7F1D2778(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(TUnk7F1D2778 *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(0x66, "AirBlaster", 8, m_iUnk9C == 0);
    m_ppItems[1]->Create(0x67, "ShrinkAScope", 9, m_iUnk9C == 0);
    m_ppItems[2]->Create(0x68, "FlareGun", 10, m_iUnk9C == 0);
    m_ppItems[3]->Create(0x69, "Helmet", 11, m_iUnk9C == 0);
}

TINT TUnk7F1D3A94::GetPlayerIndex()
{
    return 0;
}

TINT TUnk7F1D3B48::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new TUnk7F1D2778 *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new TUnk7F1D2778(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(TUnk7F1D2778 *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(0x71, "KarateIcon", 7, m_iUnk9C == 0);
    m_ppItems[1]->Create(0x6F, "Soak", 5, m_iUnk9C == 0);
    m_ppItems[2]->Create(0x70, "DoodleBob", 6, m_iUnk9C == 0);
    m_ppItems[3]->Create(0x6E, "BubbleBomb", 4, m_iUnk9C == 0);
}

TINT TUnk7F1D3B48::GetPlayerIndex()
{
    return 2;
}

TINT TUnk7F1D3AD0::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new TUnk7F1D2778 *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new TUnk7F1D2778(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(TUnk7F1D2778 *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(0x6A, "PocketPoofer", 12, m_iUnk9C == 0);
    m_ppItems[1]->Create(0x6D, "FreezeRay", 15, m_iUnk9C == 0);
    m_ppItems[2]->Create(0x6C, "CleftBoyWonder", 14, m_iUnk9C == 0);
    m_ppItems[3]->Create(0x6B, "Remedy", 13, m_iUnk9C == 0);
}

TINT TUnk7F1D3AD0::GetPlayerIndex()
{
    return 1;
}

TINT TUnk7F1D3B0C::CreateItems()
{
    m_iCount = 4;
    m_ppItems = new TUnk7F1D2778 *[4];
    for (TINT i = 0; i < 4; i++) {
        m_ppItems[i] = new TUnk7F1D2778(this);
        m_oStack.Push((T2GUIElement *const *)(i * sizeof(TUnk7F1D2778 *) + (TUINT)m_ppItems));
    }
    m_ppItems[0]->Create(0x72, "GhostPunch", 0, m_iUnk9C == 0);
    m_ppItems[1]->Create(0x73, "OverShadow", 1, m_iUnk9C == 0);
    m_ppItems[2]->Create(0x74, "GhostThingy", 2, m_iUnk9C == 0);
    m_ppItems[3]->Create(0x75, "GhostWail", 3, m_iUnk9C == 0);
}

TINT TUnk7F1D3B0C::GetPlayerIndex()
{
    return 3;
}

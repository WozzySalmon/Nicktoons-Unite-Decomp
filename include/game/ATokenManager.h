#ifndef GAME_ATOKENMANAGER_H
#define GAME_ATOKENMANAGER_H

#include "toshi/Defines.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2Array.h"

class ATokenManager : public TStaticSingleton<ATokenManager> { // 0x28 bytes, vtable at 0x24
public:
    ATokenManager();
    virtual ~ATokenManager();

    TINT GetTokens(TINT a_iIndex);
    void RemoveTokens(TINT a_iIndex, TINT a_iAmount);
    void AddTokens(TINT a_iIndex, TINT a_iDelta);
    // Stores the 16-bit sum of the four counters in g_oTheApp's 0x6C object.
    void StoreToSave();
    // Shares counter a_iIndex out between the players that are there, then clears it.
    void ShareTokens(TINT a_iIndex);
    void LoadFromSave();
    // Inline: StoreToSave's sum loads the whole word through it (a direct
    // m_aiOld[i] is narrowed to an lhz before inlining).
    TINT GetOld(TINT a_iIndex) const TSTRIPPED;
    static TBOOL IsSingletonCreated() TSTRIPPED;
    static ATokenManager *ms_pSingleton __asm__("_13ATokenManager.ms_pSingleton");

    T2Array<TINT, 4> m_aiOld; // 0x4..0x13: copied to 0x14 by AWeaponUpgradeState::OnInsertion
    T2Array<TINT, 4> m_aiNew; // 0x14..0x23: the current four controller words
};

inline TINT ATokenManager::GetOld(TINT a_iIndex) const
{
    return m_aiOld[a_iIndex];
}

inline TBOOL ATokenManager::IsSingletonCreated()
{
    return ms_pSingleton != TNULL;
}

#endif

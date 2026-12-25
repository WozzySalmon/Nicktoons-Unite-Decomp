#ifndef GAME_AWEAPONMANAGER_H
#define GAME_AWEAPONMANAGER_H

#include "game/AWeaponSlot.h"
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"

class AGameProgress;

// The weapon-state manager (0x520 bytes), a TSingleton (pointer at
// lbl_80195C40).
// Its vtable pointer is at 0x51C, after the two blocks of data. Its functions
// keep their addresses' names; their code is in src/game/AWeaponPhaseShift.cpp.
class AWeaponManager : public TSingleton<AWeaponManager> {
public:
    AWeaponManager();
    virtual ~AWeaponManager();

    void SaveState();
    void RestoreState();
    void SetUnlocked(TINT a_iWeapon, TINT a_iGroup, TINT a_iValue);
    TINT GetCurrentSlot(TINT a_iPlayer);
    AWeaponSlot *GetWeapons(TINT a_iPlayer);
    TINT GetNextSlot(TINT a_iPlayer, TINT a_iGroup);
    TINT GetPreviousSlot(TINT a_iPlayer, TINT a_iGroup);
    void SelectNext(TINT a_iPlayer);
    void SelectPrevious(TINT a_iPlayer);
    void SelectFirst(TINT a_iPlayer);
    void InitWeapons();
    void InitNames();
    void UnlockAll();
    TINT SetAllLevels(TINT a_iValue);
    TINT GetSlot(TINT a_iPlayer, TINT a_iWeapon);
    TINT IsUnlocked(TINT a_iPlayer, TINT a_iWeapon);
    TINT GetUses(TINT a_iPlayer, TINT a_iWeapon);
    TINT GetLevel(TINT a_iPlayer, TINT a_iWeapon);
    TINT GetWeaponAt(TINT a_iPlayer, TINT a_iGroup);
    TINT GetWeaponBySlot(TINT a_iWeapon);
    TINT GetWeaponInSlot(TINT a_iPlayer, TINT a_iWeapon);
    void SetUses(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue);
    TINT AddUses(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue);
    void SetLevel(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue);
    static TINT GetWeaponOwner(TINT a_iWeapon);
    TINT GetPhaseShiftValue(TINT a_iGroup, TINT a_iIndex);
    TINT GetEnergyCost(TINT a_iWeapon, TINT a_iFlag);
    void StoreToSave();
    // Loads the weapons' state bytes and timers from save data.
    void LoadFromSave(const AGameProgress *a_pSave);
    void UpgradeWeapon(TINT a_iWeapon, TINT a_iValue);
    void SetUnlockAllCheat(TINT a_iValue);

    // 0x0: the empty TSingleton base still takes 4 bytes
    AWeaponSet m_oWeapons;     // 0x4..0x28C
    AWeaponSet m_oSavedWeapons;   // 0x28C..0x514
    TINT m_iLoading;           // 0x514
    TINT m_iUnlockAllCheat;           // 0x518
};

// The global flag read by AWeapon's entity checks.
extern TINT g_iInfinitePower __asm__("g_iInfinitePower");

#endif

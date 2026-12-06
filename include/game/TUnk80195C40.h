#ifndef GAME_TUNK80195C40_H
#define GAME_TUNK80195C40_H

#include "game/TUnk7F194E2C.h"
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"

class TUnk7F2402AC;

// The weapon-state manager (0x520 bytes), a TSingleton (pointer at
// lbl_80195C40).
// Its vtable pointer is at 0x51C, after the two blocks of data. Its functions
// keep their addresses' names; their code is in src/game/AWeaponPhaseShift.cpp.
class TUnk80195C40 : public TSingleton<TUnk80195C40> {
public:
    TUnk80195C40();
    virtual ~TUnk80195C40();

    void Unk7F194F14();
    void Unk7F194F3C();
    void Unk7F194F78(TINT a_iWeapon, TINT a_iGroup, TINT a_iValue);
    TINT Unk7F194FCC(TINT a_iPlayer);
    TUnk7F1948BC *Unk7F19501C(TINT a_iPlayer);
    TINT Unk7F195064(TINT a_iPlayer, TINT a_iGroup);
    TINT Unk7F195104(TINT a_iPlayer, TINT a_iGroup);
    void Unk7F19519C(TINT a_iPlayer);
    void Unk7F195204(TINT a_iPlayer);
    void Unk7F19526C(TINT a_iPlayer);
    void Unk7F1952B4();
    void Unk7F195E80();
    void Unk7F196138();
    TINT Unk7F196180(TINT a_iValue);
    TINT Unk7F1961C8(TINT a_iPlayer, TINT a_iWeapon);
    TINT Unk7F19620C(TINT a_iPlayer, TINT a_iWeapon);
    TINT Unk7F19624C(TINT a_iPlayer, TINT a_iWeapon);
    TINT Unk7F196290(TINT a_iPlayer, TINT a_iWeapon);
    TINT Unk7F1962EC(TINT a_iPlayer, TINT a_iGroup);
    TINT Unk7F196324(TINT a_iWeapon, TINT a_iUnused);
    TINT Unk7F196394(TINT a_iPlayer, TINT a_iWeapon);
    void Unk7F1963E8(TINT a_iPlayer, TINT a_iWeapon, TINT16 a_iValue);
    TINT Unk7F19643C(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue);
    void Unk7F1964AC(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue);
    static TINT Unk7F196500(TINT a_iWeapon);
    TINT Unk7F196594(TINT a_iGroup, TINT a_iIndex);
    TINT Unk7F1965B0(TINT a_iWeapon, TINT a_iFlag);
    void Unk7F1966F4();
    // Loads the weapons' state bytes and timers from save data.
    void Unk7F1967B8(const TUnk7F2402AC *a_pSave);
    void Unk7F19688C(TINT a_iWeapon, TINT a_iValue);
    void Unk7F1968F0(TINT a_iValue);

    // 0x0: the empty TSingleton base still takes 4 bytes
    TUnk7F194918 m_oUnk4;     // 0x4..0x28C
    TUnk7F194918 m_oUnk28C;   // 0x28C..0x514
    TINT m_iUnk514;           // 0x514
    TINT m_iUnk518;           // 0x518
};

// The global flag read by AWeapon's entity checks.
extern TINT lbl_80195A0C __asm__("lbl_80195A0C");

#endif

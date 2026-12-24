#ifndef GAME_AVIBRATIONMANAGER_H
#define GAME_AVIBRATIONMANAGER_H

#include "game/TUnk7F02F74CEntry.h"
#include "game/TUnk800B7048.h"
#include "toshi/T2Array.h"
#include "toshi/TSingleton.h"

// A TSingleton (pointer at lbl_801956B8). Its vtable is at 0x40C.
class AVibrationManager;

class AVibrationManager : public TSingleton<AVibrationManager> {
public:
    TINT Unk7F02F6F4(TINT a_iUnk, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4);

    AVibrationManager();
    virtual ~AVibrationManager();

    void Unk7F02F408(TFLOAT a_fDeltaTime);
    void Unk7F02F654();
    void Unk7F02F6A8(TINT a_iIndex);
    TINT Unk7F02F74C(TINT a_i0, TINT a_iSound, TINT a_i2, TINT a_i3);
    TBOOL Unk7F02F7FC(TINT a_i0, TINT a_i1);
    TINT Unk7F02F81C(const TUnk7F02F74CEntry &a_rEntry);
    TINT Unk7F02F8A8();
    TINT Unk7F02F90C(TINT a_i0, TINT a_i1);
    TFLOAT Unk7F02F9EC(TINT a_iIndex);
    TBOOL Unk7F02FA48(TINT a_iIndex, const TUnk800B7048Float **a_ppSounds, TINT *a_pCount);

    // 0x000: the empty TSingleton base still takes 4 bytes
    T2Array<TUnk7F02F74CEntry, 32> m_aEntries; // 0x004
    TINT m_i404;                      // 0x404
    TINT m_iUnk408;                   // 0x408: toggled by AFlyThroughState
};

#endif

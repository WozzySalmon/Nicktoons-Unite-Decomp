#ifndef GAME_APLAYERSCHEDULE_H
#define GAME_APLAYERSCHEDULE_H

#include "game/AAISchedule.h"
#include "game/TUnk7F1B4744.h"

class ANTWorldEntity;

// The players' schedule (0x60 bytes). Its unit, src/game/Unk7F0B2868.cpp, is
// not decompiled yet; its constructor is fn_7F0B2A40. Its vtable is
// _vt.15APlayerSchedule: the slots below are the ones whose function differs
// from AAISchedule's (tools/vtdecl.py); it adds none.
class APlayerSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    APlayerSchedule();
    virtual ~APlayerSchedule() {}

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    TBOOL Unk7F0B2C40();
    TBOOL Unk7F0B3E24(const TVector4 &a_rDirection, TFLOAT *a_pfRadius, TFLOAT a_fLimit);
    TBOOL Unk7F0B4024(const TVector4 &a_rFrom, ANTWorldEntity *a_pTarget, TVector4 *a_pOut);
    TBOOL Unk7F0B4350(TVector4 *a_pOut, ANTWorldEntity **a_ppTarget);
    TBOOL Unk7F0B4634(TUnk7F1B4744 *a_pUnk);

    TUnk7F1B4744 *m_pUnk40; // 0x40: steering node used by the see-saw task
    TUINT8 m_aUnk44[0xC];  // 0x44..0x4F
    TFLOAT m_fUnk50;       // 0x50: saved owner position
    TUINT8 m_aUnk54[0x4];  // 0x54..0x57
    TFLOAT m_fUnk58;       // 0x58: saved owner position
    TUINT8 m_aUnk5C[0x4];  // 0x5C..0x5F
};

#endif

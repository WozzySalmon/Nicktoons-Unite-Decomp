#ifndef GAME_TUNK7F1FFB9C_H
#define GAME_TUNK7F1FFB9C_H

#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "toshi/Defines.h"
#include "toshi/TNodeList.h"
#include "game/AWeaponWaterSprayImpl.h"

class ANTWorldEntity;
class TVector4;

// One of the fifteen (target, timer) pairs at 0xC of TUnk7F1FFB9C.
struct TUnk7F1FFB9CPair {
    AParticleEmitter *m_pTarget; // 0x0
    TFLOAT m_fTimer; // 0x4
};

// The 0x90-byte owner of fifteen timed targets. The singleton is
// lbl_80195DC0; the functions keep their addresses' names.
class TUnk7F1FFB9C {
public:
    TUnk7F1FFB9C();
    void Unk7F1FFBE8(TINT a_iUnk);
    void Unk7F1FFC58(TINT a_iType);
    void Unk7F1FFC94(TFLOAT a_fDeltaTime);
    void Unk7F1FFDC8();
    void Unk7F1FFE94();
    void Unk7F2002F0(const TVector4 &a_rPosition);

    TFLOAT m_fUnk00;      // 0x0
    TFLOAT m_fUnk04;      // 0x4
    TFLOAT m_fUnk08;      // 0x8
    TUnk7F1FFB9CPair m_aPair0C[15]; // 0xC..0x83
    TINT m_iUnk84;        // 0x84: active
    TINT m_iUnk88;        // 0x88: current type
    TUINT8 m_aUnk8C[0x4]; // 0x8C..0x8F

    static TUnk7F1FFB9C *ms_pSingleton __asm__("lbl_80195DC0");
};

#endif

#ifndef GAME_AENEMYTRIGGER_H
#define GAME_AENEMYTRIGGER_H

#include "toshi/T2Array.h"
#include "game/AEnemy.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F069A64.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F13ED24.h"
#include "game/ANTEntityManager.h"
#include "toshi/T2Allocator.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TPString8.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");

// One 0x50-byte entry of the waves vector. The first word holds the enemy
// type number (fn_7F0C877C) until the enemy is spawned, then its AEnemy
// pointer. The copy constructor is fn_7F0C84BC.
class TUnk7F0C84BC {
public:
    TUnk7F0C84BC()
        : m_iUnk00(-1)
        , m_vUnk10(TVector4::VEC_ZERO)
        , m_qUnk20(lbl_8012EEC0)
        , m_ucUnk30(1)
        , m_ucUnk31(1)
        , m_ucUnk32(2)
        , m_pUnk38(TNULL)
        , m_iUnk3C(0)
        , m_pUnk40(TNULL)
    {
    }
    TUnk7F0C84BC(const TUnk7F0C84BC &a_rOther);

    TINT m_iUnk00; // 0x00: enemy type number, then the spawned AEnemy
    TUINT8 m_aUnk04[0xC]; // 0x04
    TVector4 m_vUnk10; // 0x10
    TQuaternion m_qUnk20; // 0x20
    TINT8 m_ucUnk30; // 0x30
    TINT8 m_ucUnk31; // 0x31
    TINT8 m_ucUnk32; // 0x32
    TPString8 m_strUnk34; // 0x34
    ANTWorldEntity *m_pUnk38; // 0x38: entity pointer, or type number when m_strUnk34 gives an id
    TINT m_iUnk3C; // 0x3C: state (1 requested, 2 alive, 3 dead, 4 failed)
    void *m_pUnk40; // 0x40: name, then the entity it names
    TUINT8 m_aUnk44[0xC]; // 0x44
};

typedef T2DynamicVector<TUnk7F0C84BC> AEnemyTriggerWaveVector;

class TUnk7F0C7D64Pair {
public:
    AEnemy *m_pEnemy; // 0x0
    TUnk7F0C84BC *m_pWave; // 0x4
};

// A world entity that spawns enemy waves from its properties. Its main
// vtable is lbl_8005E058: vtdiff against ANTWorldEntity gives the overrides
// of slots 1, 11, 34, 35 and 43. The later base TUnk7F13ED24 is at 0xD0.
class AEnemyTrigger : public ANTWorldEntity, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    AEnemyTrigger();
    virtual ~AEnemyTrigger();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34 and TUnk7F13ED24 slot 2
    virtual void Unk7F084654(); // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    void Unk7F0C7B2C(TFLOAT a_fDeltaTime);
    void Unk7F0C7D64(TUnk7F0C7D64Pair *a_pPair, TUnk7F0C84BC *a_pWave);
    void Unk7F0C7E1C(AEnemy *a_pEnemy);
    void Unk7F0C8380();

    TUINT8 m_aUnkD8[8]; // 0xD8
    AEnemyTriggerWaveVector m_oWaves; // 0xE0
    TBOOL m_bUnkF8; // 0xF8
    TPString8 m_strUnkFC; // 0xFC
    TINT m_iUnk100; // 0x100
    TINT m_iUnk104; // 0x104
    TINT m_iUnk108; // 0x108
    TINT m_iUnk10C; // 0x10C
    TINT m_iUnk110; // 0x110
    TFLOAT m_fUnk114; // 0x114
    TINT m_iUnk118; // 0x118
    TINT m_iUnk11C; // 0x11C
    T2Array<TUnk7F0C7D64Pair, 20> m_aPairs; // 0x120
    const char *m_szUnk1C0; // 0x1C0
    TUINT8 m_aUnk1C4[0xC]; // 0x1C4
};

#endif

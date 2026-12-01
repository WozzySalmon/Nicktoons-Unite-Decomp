#ifndef GAME_AGHOSTPIRATE_H
#define GAME_AGHOSTPIRATE_H

#include "game/AGhost.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AGhostPirateSchedule.h"
#include "game/AWeaponGhostCutlass.h"
#include "game/TUnk7F074AB4.h"

class AProjectile;
class AGhostPirateBehaviour;
class TUnk7F16D7CC;
class TUnk7F0DDBACEntity;

// The ghost pirate (0x4B0 bytes, align 16; TClass parent AGhost). Its main
// vtable is lbl_80065530, the TUnk7F13ED24 base's lbl_80065510 and the
// TObject base's lbl_80065AF8. Its own data starts at 0x470: a trigger flag,
// a timer, and the swing/rage attack, with the last known target and its
// distance at 0x480. The code is in src/game/AGhostPirate.cpp.
class AGhostPirate : public AGhost {
public:

    TDECLARE_CLASS();

public:
    AGhostPirate();
    virtual ~AGhostPirate(); // slot 1: fn_7F0DCF54

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11: fn_7F0DD13C
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33: fn_7F0DDA9C
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43: fn_7F0DDB40
    virtual void Unk7F084708(); // slot 55: fn_7F0DD73C
    virtual TINT Unk7F08470C(); // slot 56: fn_7F0DDFCC
    virtual TINT Unk7F080484(); // slot 111: fn_7F0DE248
    virtual void Unk7F0804C4(); // slot 121: fn_7F0DE250
    virtual void Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut); // slot 126: fn_7F0DD2AC
    virtual void Unk7F07C2F0(TINT a_iUnk); // slot 133: fn_7F0DDD94
    virtual AGhostPirateBehaviour *Unk7F079730(); // slot 134: fn_7F0DD018
    virtual void Unk7F0797A4(); // slot 136: fn_7F0DD090
    virtual void Unk7F07C86C(TFLOAT a_fDeltaTime); // slot 141: fn_7F0DDE5C
    virtual TINT Unk145(); // slot 145: fn_7F0DE240
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147: fn_7F0DD104
    virtual void Unk7F0BE470(); // slot 166: fn_7F0DDBAC
    virtual void Unk7F0BEED0(); // slot 171: fn_7F0DDF6C
    virtual void Unk7F0C0908(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 174: fn_7F0DD624
    virtual void Unk7F0D6570(); // slot 182: fn_7F0DCFD8

    // Helpers before the static initialiser.
    void Unk7F0DD3C4();
    static void Unk7F0DD9AC(void *a_pArg);
    void Unk7F0DD9E4(TINT a_iUnk);
    void Unk7F0DDEF0(TINT a_iUnk);
    void UnkStripped() TSTRIPPED;
    void UnkStripped2() TSTRIPPED;
    void UnkStripped3() TSTRIPPED;

    TINT m_iUnk470;          // 0x470: set when a trigger counter is touched
    TFLOAT m_fUnk474;        // 0x474: attack timer
    TBOOL m_bUnk478;         // 0x478: whether the rage attack may be started
    AProjectile *m_pUnk47C;  // 0x47C: the current rage projectile
    TFLOAT m_fUnk480;        // 0x480: squared distance to the last target
    TUINT8 m_aUnk484[0xC];   // 0x484..0x48F
    TVector4 m_vUnk490;      // 0x490: the last target's position
    TINT m_iUnk4A0;          // 0x4A0: the target is a shield
    TUINT8 m_aUnk4A4[0xC];   // 0x4A4..0x4AF
};

// A target of the ghost pirate's attack: the pointer at 0x160 is compared
// with the behaviour's target (fn_7F0DD624). Its unit is still original code.
class TUnk7F0DDBACEntity : public ANTWorldEntityAnimated {
public:
    TUINT8 m_aUnk150[0x10]; // 0x150..0x15F
    void *m_pUnk160;        // 0x160
};

#endif

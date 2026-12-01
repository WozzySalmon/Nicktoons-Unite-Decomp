#ifndef GAME_ASHIELDTIMMY_H
#define GAME_ASHIELDTIMMY_H

#include "game/AParticle.h"
#include "game/AShield.h"
#include "game/AShieldDoomsday.h" // main declares lbl_80198384
#include "game/TUnk7F1F1AF4.h"     // main declares lbl_80198388 (a float: lfs)
#include "game/AWeaponWaterSprayImpl.h"
#include "game/TUnk7F1EE95C.h"
#include "toshi/T2DList.h"

extern TPString8 lbl_80197028 __asm__("lbl_80197028");
extern TPString8 lbl_80197208 __asm__("lbl_80197208");
extern TPString8 lbl_80197258 __asm__("lbl_80197258");

class TUnk7F1EFFE8;

// An entry on the shield's (and the shared pool's) list of small impact
// effects: the two list links, the particle, the offset from the shield, then
// its vtable pointer at 0x20. Its inline deleting destructor is fn_7F1EFFE8
// (it stores only this class's vtable). The object is 0x30 bytes: 0x24
// rounded up to 16-byte alignment, as in TUnk7F149AF8 (the original's
// TVector4 is probably 16-aligned).
class TUnk7F1EFFE8 : public T2DList<TUnk7F1EFFE8>::Node {
public:
    TUnk7F1EFFE8() {}
    virtual ~TUnk7F1EFFE8() {}

    AParticle *m_pUnk8;   // 0x8
    TUINT8 m_aUnkC[4];    // 0xC..0xF (the original stores the vector at 0x10)
    TVector4 m_vUnk10;    // 0x10..0x1F
} __attribute__((aligned(16)));

// The list the shield keeps at 0x188, and the process-wide pool of unused
// entries at g_oShieldTimmyFreeList. All of its functions are in the shield's unit.
class TUnk7F1EF680List : public T2DList<TUnk7F1EFFE8> {
public:
    static void Unk7F1EFD44();
    static void Unk7F1EFDAC();
};

extern TUnk7F1EF680List g_oShieldTimmyFreeList;

// Timmy's shield (0x190 bytes). Its main vtable is lbl_8009D710 and its
// TObject vtable lbl_8009D9D0; the six slots it replaces are 1, 11, 14,
// 81, 82 and 83 (tools/vtdiff.py against lbl_8009CC90).
class AShieldTimmy : public AShield {
    TDECLARE_CLASS();

public:
    AShieldTimmy(void *a_pOwner);
    virtual ~AShieldTimmy(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F1ECAC4(); // slot 81
    virtual void Unk7F1ECBF8(); // slot 82
    virtual void Unk7F1ECD24(const TVector4 &a_rPosition,
                             const TVector4 &a_rDirection); // slot 83

    void Unk7F1EF680();

    AParticleEmitter *m_pUnk180; // 0x180: the glow effect
    TFLOAT m_fUnk184;           // 0x184: time until the next impact
    TUnk7F1EF680List m_oList;   // 0x188
};

#endif

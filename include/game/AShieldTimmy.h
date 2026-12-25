#ifndef GAME_ASHIELDTIMMY_H
#define GAME_ASHIELDTIMMY_H

#include "game/AParticle.h"
#include "game/AShield.h"
#include "game/AShieldDoomsday.h" // main declares g_fShieldHeight
#include "game/ABobShieldImpact.h"     // main declares g_fShieldForwardOffset (a float: lfs)
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ATimmyShieldGlow.h"
#include "toshi/T2DList.h"

extern TPString8 g_strFxTtshield __asm__("g_strFxTtshield");
extern TPString8 g_strShieldBreakTimmy __asm__("g_strShieldBreakTimmy");
extern TPString8 g_strStarsShield __asm__("g_strStarsShield");

class ATimmyImpactSpark;

// An entry on the shield's (and the shared pool's) list of small impact
// effects: the two list links, the particle, the offset from the shield, then
// its vtable pointer at 0x20. Its inline deleting destructor is
// ATimmyImpactSpark::~ATimmyImpactSpark (it stores only this class's vtable). The object is 0x30
// bytes: 0x24 rounded up to 16-byte alignment, as in ADamageBoostEffect (the original's
// TVector4 is probably 16-aligned).
class ATimmyImpactSpark : public T2DList<ATimmyImpactSpark>::Node {
public:
    ATimmyImpactSpark() {}
    virtual ~ATimmyImpactSpark() {}

    AParticle *m_pParticle;   // 0x8
    TUINT8 m_aUnkC[4];    // 0xC..0xF (the original stores the vector at 0x10)
    TVector4 m_vOffset;    // 0x10..0x1F
} __attribute__((aligned(16)));

// The list the shield keeps at 0x188, and the process-wide pool of unused
// entries at g_oShieldTimmyFreeList. All of its functions are in the shield's unit.
class ATimmySparkList : public T2DList<ATimmyImpactSpark> {
public:
    static void CreatePool();
    static void DestroyPool();
};

extern ATimmySparkList g_oShieldTimmyFreeList;

// Timmy's shield (0x190 bytes). Its main vtable is _vt.12AShieldTimmy and its
// TObject vtable _vt.12AShieldTimmy.7TObject; the six slots it replaces are 1, 11, 14,
// 81, 82 and 83 (tools/vtdiff.py against _vt.7AShield).
class AShieldTimmy : public AShield {
    TDECLARE_CLASS();

public:
    AShieldTimmy(void *a_pOwner);
    virtual ~AShieldTimmy(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82
    virtual void OnShieldBroken(const TVector4 &a_rPosition,
                             const TVector4 &a_rDirection); // slot 83

    void ClearBolts();

    AParticleEmitter *m_pGlowEmitter; // 0x180: the glow effect
    TFLOAT m_fImpactTime;           // 0x184: time until the next impact
    ATimmySparkList m_oList;   // 0x188
};

#endif

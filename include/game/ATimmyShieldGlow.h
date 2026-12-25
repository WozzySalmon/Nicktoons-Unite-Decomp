#ifndef GAME_ATIMMYSHIELDGLOW_H
#define GAME_ATIMMYSHIELDGLOW_H

#include "game/AShieldEffect.h"
#include "toshi/T2DList.h"

class AParticle;
class AParticleEmitter;

// A spark on the effect's list (and on the unit's pool of sixteen): the
// list links, the particle, its offset from the model, then the vtable
// pointer at 0x20 (_vt.17ATimmyShieldSpark; its inline deleting destructor is
// ATimmyShieldSpark::~ATimmyShieldSpark). AShieldTimmy's unit has its own class of the same shape
// (ATimmyImpactSpark, with its own list functions).
class ATimmyShieldSpark : public T2DList<ATimmyShieldSpark>::Node {
public:
    ATimmyShieldSpark() {}
    virtual ~ATimmyShieldSpark() {}

    AParticle *m_pParticle;   // 0x8
    TUINT8 m_aUnkC[4];    // 0xC..0xF
    TVector4 m_vOffset;    // 0x10..0x1F
} __attribute__((aligned(16)));

// One of the three glow effects made by AShieldTimmy's constructor (0x70
// bytes, vtable lbl_8009D600 at 0x34). Its code is in game/ATimmyShieldGlow.cpp.
// Slots 1 to 5 replace the base's five virtuals.
class ATimmyShieldGlow : public AShieldEffect {
public:
    ATimmyShieldGlow();
    virtual ~ATimmyShieldGlow(); // slot 0

    virtual void Start(const TVector4 &a_rcPosition, TVector4 *a_pHitPosition, void *a_pAttacker);
    virtual void Stop();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void SetPosition(const TVector4 &a_rcPosition);

    // Gives the particle emitter back and empties the list of sparks.
    void ClearSparks();

    TUINT8 m_aUnk38[0x8];         // 0x38..0x3F
    TFLOAT m_fTimeLeft;              // 0x40: the time left
    AParticleEmitter *m_pSparkEmitter;   // 0x44: the sparks' emitter
    TUINT8 m_aUnk48[0x8];         // 0x48..0x4F
    TVector4 m_vSparkDirection;            // 0x50: the direction the sparks fly in
    TFLOAT m_fSparkTime;              // 0x60: the time since the last spark
    T2DList<ATimmyShieldSpark> m_oSparks; // 0x64
    TINT m_iUnk6C;                // 0x6C: the class is 0x70 bytes (AShieldTimmy allocates that)
};

#endif

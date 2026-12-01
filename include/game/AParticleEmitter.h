#ifndef GAME_APARTICLEEMITTER_H
#define GAME_APARTICLEEMITTER_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TNodeList.h"
#include "game/AParticle.h"
#include "game/AParticleEmitterType.h"
#include "game/AParticleSystemGeneric.h"

class AParticle;

// The game's three memory blocks (the particle block is the first).
extern TMemory::MemBlock *g_pUnk800E86D0[3] __asm__("lbl_800E86D0");

// The object the particle system passes to AParticleEmitStrategy::Unk5 as
// its first argument. Only the offsets the emit strategies and the mesh
// emitter read are known.
class TUnk7F2346A0 {
public:
    AParticleSystemGeneric *m_pUnk0; // 0x0: the system the emitter belongs to
    AParticleEmitterType *m_pUnk4;  // 0x4
    TUINT8 m_aUnk08[0x14 - 0x8];
    TINT m_iUnk14;                  // 0x14: nonzero: emit inside a box
    TUINT8 m_aUnk18[0x20 - 0x18];
    TVector4 m_vUnk20;              // 0x20: the emitter's position
    TUINT8 m_aUnk30[0x50 - 0x30];
    TVector4 m_vUnk50;              // 0x50
    TVector4 m_vUnk60;              // 0x60
    TFLOAT m_fUnk70;                // 0x70: size range override
    TFLOAT m_fUnk74;                // 0x74
    TUINT8 m_aUnk78[0x80 - 0x78];
    TFLOAT m_fUnk80;                // 0x80
    TINT m_iUnk84;                  // 0x84: AParticleSystemGeneric::Unk7F22CF78 sets it to 1
    TINT m_iUnk88;                  // 0x88: set to 1 by the projectiles that end their trail
    TINT m_iUnk8C;                  // 0x8C: AParticleSystemGeneric::Unk7F22CF48's first argument
    TVector4 m_vUnk90;              // 0x90: the emitter's velocity
};

// The particle emitter (0x20 bytes; its code is in game/Unk7F231408.cpp,
// not decompiled yet). It has Toshi's vtable at 0, a node at 4, the object
// above at 0xC and a TNodeList<AParticle> at 0x10. The virtual functions
// without a name in the game keep their vtable slot numbers.
class AParticleEmitter : public TObject {
public:
    AParticleEmitter() __asm__("fn_7F232744");
    virtual ~AParticleEmitter();

    virtual void Unk3() __asm__("fn_7F232948");
    virtual void Unk4() __asm__("fn_7F2344A8");
    virtual void Unk5() __asm__("fn_7F232A70");
    virtual void Unk6() __asm__("fn_7F232B60");
    virtual AParticle *Unk7(TFLOAT a_fUnused) = 0;
    virtual TINT Unk8() = 0;
    virtual void Unk9() __asm__("fn_7F2333C4");
    // The quad and sprite emitters' fn_7F236450/fn_7F2375E8 read the
    // particle (r4), four corner vectors (r6-r9) and a float (f1); both load
    // r5 before reading it, so the second argument is unused.
    virtual TINT Unk10(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0, TVector4 &a_rCorner1,
                       TVector4 &a_rCorner2, TVector4 &a_rCorner3, TFLOAT a_fUnk) = 0;

    // Both take the emitter as their only argument and are called by the
    // emitters' particle functions (fn_7F233F84 sets a flag, fn_7F233E44
    // allocates and initialises a particle).
    TBOOL Unk7F233F84() __asm__("fn_7F233F84");
    AParticle *Unk7F233E44() __asm__("fn_7F233E44");
    // The emitter's particle functions other units call.
    AParticle *Unk7F233D80() __asm__("fn_7F233D80");
    TBOOL Unk7F233E20() __asm__("fn_7F233E20");
    void Unk7F233DBC(TINT a_iCount) __asm__("fn_7F233DBC");
    void Unk7F233FCC() __asm__("fn_7F233FCC");

    static TClass ms_oClass;

    // The CreateTObject functions of AParticleEmitterMesh, Quad and Sprite
    // all pass lbl_800E86D0[0] to TMalloc, so the block comes from here.

    TUINT8 m_aUnk04[0xC - 0x4];
    TUnk7F2346A0 *m_pUnkC; // 0xC
    TNodeList<AParticle> m_oParticleList; // 0x10: the emitter's particles
};

#endif

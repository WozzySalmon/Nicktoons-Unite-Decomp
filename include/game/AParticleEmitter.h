#ifndef GAME_APARTICLEEMITTER_H
#define GAME_APARTICLEEMITTER_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TNodeList.h"
#include "toshi/T2DList.h"
#include "game/AParticle.h"
#include "game/AParticleEmitterType.h"

class AParticle;
class AParticleSystemGeneric;
class AParticleSystemCreateData;

// The game's three memory blocks (the particle block is the first).
extern TMemory::MemBlock *g_apPoolBlocks[3] __asm__("g_apPoolBlocks");

// The object the particle system passes to AParticleEmitStrategy::PickDirectionAndPosition as
// its first argument. Only the offsets the emit strategies and the mesh
// emitter read are known.
class AParticleEmitterData {
public:
    AParticleEmitterData();
    // Sets the fields back to their starting values.
    void Reset();

    AParticleSystemGeneric *m_pSystem; // 0x0: the system the emitter belongs to
    AParticleEmitterType *m_pType;  // 0x4
    void SetVelocity(const TVector4 &a_rcVelocity) { m_vVelocity = a_rcVelocity; }

    TINT m_iUnk8;                   // 0x8
    TINT m_iLimit;                   // 0xC: the particle limit divided by the emitter's slot 8
    TINT m_iInView;                  // 0x10: 1 at first
    TINT m_iInBox;                  // 0x14: nonzero: emit inside a box
    TUINT8 m_aUnk18[0x20 - 0x18];
    // Arrays: the constructor builds them with loops. The first vector is
    // the emitter's position.
    TVector4 m_avEmitPositions[3];          // 0x20
    TVector4 m_avEmitAxes[2];          // 0x50
    TFLOAT m_afSizeOverride[2];            // 0x70: size range override (-1.0f: none)
    TFLOAT m_fAge;                // 0x78: the emitter's age (AParticleEmitter::IsFinished)
    TFLOAT m_fEmitTime;                // 0x7C
    TFLOAT m_fEmitInterval;                // 0x80
    TINT m_iKilled;                  // 0x84: AParticleSystemGeneric::Kill sets it to 1
    TINT m_iEndTrail;                  // 0x88: set to 1 by the projectiles that end their trail
    TINT m_iStopEmitting;                  // 0x8C: AParticleSystemGeneric::StopEmitting's first argument
    TVector4 m_vVelocity;              // 0x90: the emitter's velocity
    TINT m_iNumAlive;                  // 0xA0: the live particles (AParticleEmitter::CanEmit)
    TUINT8 m_aUnkA4[0xB0 - 0xA4];
    TVector4 m_vMeanPosition;              // 0xB0: the particles' mean position (AParticleEmitter::Update)
    TINT m_iNumUpdated;                  // 0xC0: the particles updated this frame
    TINT m_iNumVisible;                  // 0xC4: the visible ones among them
    TINT m_iRenderCount;                  // 0xC8
};

// The particle emitter (0x20 bytes; its code is in game/AParticleEmitter.cpp).
// It has Toshi's vtable at 0, a list node at 4, the object above at 0xC and
// a TNodeList<AParticle> at 0x10. The virtual functions without a name in
// the game keep their vtable slot numbers.
class AParticleEmitter : public TObject, public T2DList<AParticleEmitter>::Node {
    TDECLARE_CLASS();

public:
    AParticleEmitter();
    virtual ~AParticleEmitter();

    virtual void InitEmission();
    virtual void Unk4();
    virtual void ReturnAllParticles();
    // Updates the emitter and its particles: emits during the type's emit
    // time, then ages, moves, spins and animates each particle and frees
    // the dead ones.
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual AParticle *EmitParticle(TFLOAT a_fUnused) = 0;
    virtual TINT GetEmitterType() = 0;
    virtual void Render();
    // The quad and sprite emitters'
    // AParticleEmitterQuad::GetParticleCorners/AParticleEmitterSprite::GetParticleCorners read the
    // particle (r4), four corner vectors (r6-r9) and a float (f1); both load r5 before reading it,
    // so the second argument is unused.
    virtual TINT GetParticleCorners(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0, TVector4 &a_rCorner1,
                       TVector4 &a_rCorner2, TVector4 &a_rCorner3, TFLOAT a_fUnk) = 0;

    // Called by the emitters' particle functions: CanEmit checks the
    // type's live-particle limit, NewParticle takes a particle from the
    // pool, resets it and adds it to the list.
    TBOOL CanEmit();
    AParticle *NewParticle();
    // Emits one particle, or a_iCount particles, through slot 7.
    AParticle *EmitOne();
    void EmitCount(TINT a_iCount);
    TBOOL GetNumParticles();
    void SetRenderCount(TINT a_iValue);
    TINT GetCount();
    // TTRUE once the emitter is done (stopped, or past its type's
    // lifetime, AParticleEmitterType::m_fUnk18, unless that is -1).
    TBOOL IsFinished();
    // Restarts the emitter from the record (AParticleSystemGeneric::Restart).
    void Restart(AParticleSystemCreateData *a_pData);
    // Turns the matrix of each particle that has one to face the camera.
    void FaceCamera();
    // The emitter's bounding sphere test (stripped down: it only takes the
    // current render context and returns 1).
    TINT IsInView(const TVector4 *a_pCentre, TFLOAT a_fRadius);

    // The CreateTObject functions of AParticleEmitterMesh, Quad and Sprite
    // all pass g_apPoolBlocks[0] to TMalloc, so the block comes from here.

    AParticleEmitterData *m_pData; // 0xC
    TNodeList<AParticle> m_oParticleList; // 0x10: the emitter's particles
};

// Inline in the original: GCC emits its out-of-line copy after the unit's
// static initialiser.
inline void AParticleEmitter::Unk4() {}

#endif

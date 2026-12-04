#ifndef GAME_APARTICLEEMITTERTYPE_H
#define GAME_APARTICLEEMITTERTYPE_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"

class TSkeletonInstance;
class AParticleAffector;
class AParticleEmitStrategy;
class PProperties;

// An entry of AParticleEmitterType's list at 0xD0 (0x18 bytes, allocated
// with TMalloc and freed with TFree): the list node, then four floats read
// from a four-value property array (AParticleEmitterType::Unk7F231638).
struct TUnk7F234350 : public T2DList<TUnk7F234350>::Node {
    TFLOAT m_afUnk08[4]; // 0x8
};

// An emitter type (0xF0 bytes; its code is in game/AParticleEmitter.cpp). It
// reads its affectors and tests and passes itself to them. The members other
// units read keep their names; the constructor shows the rest.
class AParticleEmitterType : public TObject, public T2DList<AParticleEmitterType>::Node {
    TDECLARE_CLASS();

public:
    typedef T2Vector<AParticleAffector *, 10> AffectorVector;

    AParticleEmitterType();
    virtual ~AParticleEmitterType();

    // Reads the type's properties and makes its affectors (fn_7F231638).
    void Unk7F231638(const PProperties *a_pProperties) __asm__("fn_7F231638");
    // Called by the "ParticleSystemType" list node's second slot
    // (game/Unk7F21FFD0.cpp).
    void Unk7F232300() __asm__("fn_7F232300");

    void *m_pUnkC;     // 0x0C
    TINT m_iUnk10;     // 0x10: an index from TUnk7F21D4E8::Unk7F21D230
    TFLOAT m_fUnk14;   // 0x14
    TFLOAT m_fUnk18;   // 0x18
    TFLOAT m_fUnk1C;   // 0x1C: AProjectileCleft reads it
    TUINT8 m_aUnk20[0x24 - 0x20];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;   // 0x2C: default size range
    TFLOAT m_fUnk30;   // 0x30
    TUINT8 m_aUnk34[0x44 - 0x34];
    TFLOAT m_fUnk44;   // 0x44: scale range
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;   // 0x4C: rotation ranges
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TFLOAT m_fUnk68;
    TUINT32 m_uiUnk6C; // 0x6C: 0xFFFFFFFF at first
    TUINT32 m_uiUnk70; // 0x70: 0xFFFFFFFF at first
    TUINT32 m_uiUnk74; // 0x74: a colour (AParticleColour fades from it)
    TUINT32 m_uiUnk78; // 0x78: the colour it fades to
    AffectorVector m_oAffectors; // 0x7C
    TINT m_iUnkA8;     // 0xA8: a particle count (AShieldTimmy, AShieldJimmy, AShieldBob)
    AParticleEmitStrategy *m_pUnkAC; // 0xAC: the emit strategy (deleted with the type)
    TINT m_iUnkB0;     // 0xB0: the most live particles (none if not above 0)
    TUINT8 m_aUnkB4[0xC0 - 0xB4];
    TVector4 m_vUnkC0; // 0xC0: four floats copied into new particles
    T2DList<TUnk7F234350> m_oUnkD0; // 0xD0: the list the quad and sprite emitters pick from
    TFLOAT m_fUnkD8;   // 0xD8: 30.0f at first
    TUINT32 m_uiUnkDC; // 0xDC: flags (0x10: AParticleAttractor's position follows the emitter)
    void *m_pUnkE0;    // 0xE0: an object with a listener list at 0x10
    TSkeletonInstance *m_pUnkE4; // 0xE4
    TUINT8 m_aUnkE8[0xF0 - 0xE8];
};

#endif

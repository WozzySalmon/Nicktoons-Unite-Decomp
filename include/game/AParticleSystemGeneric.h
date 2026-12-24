#ifndef GAME_APARTICLESYSTEMGENERIC_H
#define GAME_APARTICLESYSTEMGENERIC_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TPString8.h"
#include "toshi/T2DList.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleEmitterType.h"
#include "game/AParticleEmitterQuad.h"
#include "game/AParticleEmitterMesh.h"
#include "game/AParticleEmitterSprite.h"

class AModelInstance;
class PProperties;

// The three particle-system classes of game/AParticleSystemGeneric.cpp.

// The record that sets a system up (0x40 bytes): where it starts, the way
// it points and whether it starts at once.
class AParticleSystemCreateData : public TObject {
    TDECLARE_CLASS();

public:
    AParticleSystemCreateData(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection, TINT a_bStart);
    virtual ~AParticleSystemCreateData();

    TUINT8 m_aUnk04[0xC];  // 0x4
    TVector4 m_vPosition;  // 0x10
    TVector4 m_vDirection; // 0x20
    TINT m_bStart;         // 0x30: 1: AParticleSystemGeneric::Init starts the system
    TUINT8 m_aUnk34[0xC];  // 0x34
};

class AParticleSystemGeneric;

// A "ParticleSystemType" effect's type (0x120 bytes): its name, the system
// class it makes and the emitter type its systems share.
class AParticleSystemType : public TObject, public T2DList<AParticleSystemType>::Node {
    TDECLARE_CLASS();

public:
    AParticleSystemType();
    virtual ~AParticleSystemType();

    // Reads the "Name", "NumToPool" and "EmitterType" properties.
    void Create(const PProperties *a_pProperties);
    // Counts a system made from the type.
    void AddSystem(AParticleSystemGeneric *a_pSystem);
    void CreateEmitterType(const PProperties *a_pProperties);

    TUINT8 m_aUnk0C[0x4];                // 0xC
    TPString8 m_strName;                 // 0x10
    const TClass *m_pSystemClass;             // 0x14: AParticleSystemGeneric or a class derived from it
    TINT m_iUnk18;                       // 0x18
    TINT m_iNumSystems;                  // 0x1C
    AParticleEmitterType m_oEmitterType; // 0x20
    TINT m_iNumToPool;                   // 0x110
    TUINT8 m_aUnk114[0xC];               // 0x114
};

// A particle system (0x1A0 bytes): the object the particle manager makes for
// an effect (AParticleManager::StartEffect). It holds one emitter of each kind
// and uses the one its type's emitter type names; the emitter's shared data
// (AParticleEmitterData) points back here at its 0x0.
class AParticleSystemGeneric : public TObject, public T2DList<AParticleSystemGeneric>::Node {
    TDECLARE_CLASS();

public:
    AParticleSystemGeneric();
    virtual ~AParticleSystemGeneric();

    void SetOwner(void *a_pOwner);
    // Inline: AProjectileAirBlastVortex's copy reads the vector straight
    // from its frame, as only a reference parameter gives.
    void SetPosition(const TVector4 &a_rcPosition) TSTRIPPED;
    void SetDirection(const TVector4 &a_rcDirection) TSTRIPPED;
    // Copies the position out: the emitters' Unk7 copy it this way (the
    // destination addressed from the frame, the source through a register).
    void GetPosition(TVector4 &a_rOut) const TSTRIPPED;
    // Picks and sets up the emitter of the type (m_pType) at the record's
    // position and direction.
    void Init(AParticleSystemCreateData *a_pData);
    void Start();
    // Stops the emitter (slot 5) and the system.
    void Stop();
    void Reset();
    // Follows the bone (if any), updates the emitter and stops the system
    // once the emitter is done.
    void Update(TFLOAT a_fDeltaTime);
    void Render();
    // Moves the system to the record's position and direction and restarts
    // the emitter (AWeaponBubbleWand calls it before moving the effect).
    void Restart(AParticleSystemCreateData &a_rData);
    // Returns m_pEmitter. Every caller passes an emitter name; the function
    // doesn't read it.
    AParticleEmitter *GetEmitter(const TPString8 &a_rName);
    // Makes the system follow a bone of a model (AAnimationBreakpointParticles):
    // its position, its direction or both. Returns TTRUE.
    TBOOL AttachToBone(AModelInstance *a_pModel, TINT a_iBone, TBOOL a_bPosition, TBOOL a_bDirection);
    // Stores its first argument in the emitter data's 0x8C; when it is
    // zero, stores the second at 0x190 and, when that is 1, in the emitter
    // data's 0x88.
    void StopEmitting(TINT a_iUnk1, TINT a_iUnk2);
    // Sets the emitter data's 0x84 to 1 (stops the effect).
    void Kill();

    void *m_pOwner;                        // 0xC: the effect that owns it
    AParticleSystemType *m_pType;          // 0x10
    TUINT8 m_aUnk14[0xC];                  // 0x14
    TVector4 m_vPosition;                  // 0x20
    TVector4 m_vDirection;                 // 0x30: the quad emitter turns it into Euler angles
    AParticleEmitterData m_oEmitterData;           // 0x40
    TUINT8 m_aUnk10C[0x4];                 // 0x10C
    AParticleEmitter *m_pEmitter;          // 0x110: the emitter in use
    AParticleEmitterQuad m_oQuadEmitter;   // 0x114
    AParticleEmitterMesh m_oMeshEmitter;   // 0x134
    AParticleEmitterSprite m_oSpriteEmitter; // 0x154
    TINT m_bRunning;                       // 0x174
    TINT m_bUnk178;                        // 0x178: the type has systems to pool
    TINT m_bFinished;                      // 0x17C: Update's emitter is done
    AModelInstance *m_pModel;              // 0x180: the model followed
    TINT m_iBone;                          // 0x184
    TBOOL m_bFollowPosition;               // 0x188
    TBOOL m_bFollowDirection;              // 0x18C
    TINT m_iUnk190;                        // 0x190
    TUINT8 m_aUnk194[0xC];                 // 0x194
};

// Defined after the class so the unit doesn't get an out-of-line copy.
inline void AParticleSystemGeneric::SetPosition(const TVector4 &a_rcPosition) { m_vPosition = a_rcPosition; }
inline void AParticleSystemGeneric::SetDirection(const TVector4 &a_rcDirection) { m_vDirection = a_rcDirection; }
inline void AParticleSystemGeneric::GetPosition(TVector4 &a_rOut) const { a_rOut = m_vPosition; }

#endif

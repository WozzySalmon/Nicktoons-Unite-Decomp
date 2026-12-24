#ifndef GAME_APARTICLE_H
#define GAME_APARTICLE_H

#include "toshi/TObject.h"
#include "toshi/TNodeList.h"
#include "toshi/TVector4.h"

class TMatrix44;

// A particle (0x80 bytes), also a node of a TNodeList. No Toshi decomp has
// this particle system, so the functions keep their addresses' names and
// most members are unnamed. The particle tests (AParticleTest) read its age
// and lifetime. The code is in src/game/AParticle.cpp.
class AParticle : public TObject, public TNodeList<AParticle>::TNode {
    TDECLARE_CLASS();

public:
    AParticle();
    virtual ~AParticle();

    // Sets the age and the lifetime back to 0.
    void Reset();
    void OnExpired();
    // The alpha is the colour's low byte (0 to 255 for 0 to 1).
    void SetAlpha(TFLOAT a_fAlpha);
    TFLOAT GetAlpha();

    // Takes the vector by value: the original copies a computed position to
    // the parameter's stack slot and to m_vPosition from the same registers
    // (Timmy's shield effects, the shield popper's stars, the soak-slam
    // splashes). Written as a plain assignment, the copy reads the sum back
    // through a saved frame address instead. Stripped: defined inline after
    // the class, so
    // AParticle's unit (which emits the vtable) drops its out-of-line copy.
    void SetPosition(TVector4 a_vPosition) TSTRIPPED;
    // By reference: most callers' copies read the source from the frame, as
    // an inline with a reference parameter gives (AProjectileFreezeRay,
    // AProjectileShadow, ADizzyStars, ASoakSlamShockwave, APowerupEffect).
    // Stripped and defined after the class, like SetPosition.
    void SetPositionRef(const TVector4 &a_rVec) TSTRIPPED;
    void SetVelocity(const TVector4 &a_rVec) TSTRIPPED;
    // The same for the angular speed and the angles: the quad emitter's Unk7
    // copies its random vectors through them (the source read from the frame).
    void SetAngularSpeed(const TVector4 &a_rVec) TSTRIPPED;
    void SetAngles(const TVector4 &a_rVec) TSTRIPPED;
    // Sets the rotation angles: only z when flag 1 is set, none when flag 4
    // is. The arguments are copied before the flag test, so a constant one
    // (0.0f) is loaded there and the particle pointer is read once (the
    // shot markers in Unk7F1D8D04, Unk7F1DF694, Unk7F1DFF10 and the shadow
    // in Unk7F1E16F0). Stripped and defined after the class, like SetPosition.
    void SetAngles(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) TSTRIPPED;
    // The same for the angular speed (the sprite emitter's Unk7).
    void SetAngularSpeed(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) TSTRIPPED;
    // Copies the four floats at 0x6C out through TVector4's out-of-line copy
    // (TVector4::Copy). An inline: the sprite emitter's Unk10 forms the local's
    // address again at each later call, which a direct call doesn't give.
    // Stripped and defined after the class, like SetPosition.
    void GetUnk6C(TVector4 &a_rOut) const TSTRIPPED;
    // The emitters' rotation angles. Read through this, the emitters' copies
    // of it load and store in the original's order (AParticleEmitterQuad and
    // AParticleEmitterSprite Unk10). Stripped and defined after the class.
    const TVector4 &GetAngles() const TSTRIPPED;
    TVector4 m_vPosition;    // 0x10
    TVector4 m_vVelocity;    // 0x20
    TVector4 m_vAngularSpeed;    // 0x30
    TVector4 m_vAngles;    // 0x40
    void *m_pEmitter;       // 0x50
    TFLOAT m_fAge;        // 0x54
    TFLOAT m_fLifeTime;   // 0x58
    TFLOAT m_fSize;      // 0x5C: 2 at first
    TINT m_iFrame;        // 0x60
    TUINT32 m_uiColour;   // 0x64: a TColor's word, the alpha in its low byte
    TUINT32 m_uiFlags;    // 0x68: flags (the emitter sets 0x2)
    // Has the particle follow a matrix (the projectiles' rings of effect
    // matrices). Taking a reference keeps the array element's address in
    // the original's form, (index * 64 + this) + offset. Stripped: as an
    // inline member of a class with a vtable it is emitted in AParticle's
    // unit, which the original doesn't have.
    void SetMatrix(TMatrix44 &a_rMatrix) TSTRIPPED;

    // 0x6C: Reset stores an integer 0 here, the constructor an integer 0
    // and then a float 0.
    union {
        TINT m_iUnk6C;
        TFLOAT m_fUnk6C;
        class TMatrix44 *m_pMatrix; // ACrystalCentre and ACrystalFire set their effect matrix here
    };
    TFLOAT m_fUnk70;      // 0x70
    TFLOAT m_fUnk74;      // 0x74
    TFLOAT m_fUnk78;      // 0x78
    TINT m_iUnk7C;        // 0x7C: the constructor doesn't set it
};

inline void AParticle::SetPosition(TVector4 a_vPosition) { m_vPosition = a_vPosition; }
inline void AParticle::SetPositionRef(const TVector4 &a_rVec) { m_vPosition = a_rVec; }
inline void AParticle::SetVelocity(const TVector4 &a_rVec) { m_vVelocity = a_rVec; }
inline void AParticle::SetAngularSpeed(const TVector4 &a_rVec) { m_vAngularSpeed = a_rVec; }
inline void AParticle::SetAngles(const TVector4 &a_rVec) { m_vAngles = a_rVec; }
inline void AParticle::SetAngles(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    if (m_uiFlags & 1) {
        m_vAngles.z = a_fZ;
    } else if (!(m_uiFlags & 4)) {
        m_vAngles.x = a_fX;
        m_vAngles.y = a_fY;
        m_vAngles.z = a_fZ;
    }
}
inline void AParticle::SetAngularSpeed(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    if (m_uiFlags & 1) {
        m_vAngularSpeed.z = a_fZ;
    } else if (!(m_uiFlags & 4)) {
        m_vAngularSpeed.x = a_fX;
        m_vAngularSpeed.y = a_fY;
        m_vAngularSpeed.z = a_fZ;
    }
}
inline void AParticle::SetMatrix(TMatrix44 &a_rMatrix) { m_pMatrix = &a_rMatrix; }
inline const TVector4 &AParticle::GetAngles() const { return m_vAngles; }
inline void AParticle::GetUnk6C(TVector4 &a_rOut) const { a_rOut.Copy(*(const TVector4 *)&m_fUnk6C); }

#endif

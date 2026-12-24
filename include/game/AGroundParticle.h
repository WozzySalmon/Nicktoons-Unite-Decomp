#ifndef GAME_AGROUNDPARTICLE_H
#define GAME_AGROUNDPARTICLE_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

class AParticle;

// A particle laid flat on the ground under a point (0x70 bytes): the
// question-mark prop's at +0x180, the pickup spheres', the fleabot boss's.
// It casts a ray down from the point; the particle sits where it hits,
// turned to the ground's normal and spun by an angle, and fades out with
// the distance. The code is game/AGroundParticle.cpp.
class AGroundParticle {
public:
    AGroundParticle();
    AGroundParticle(TFLOAT a_fRange, const TVector4 &a_rcColour, TFLOAT a_fSpinSpeed);

    // Sets the colour, the ray's length and the spin speed (radians per
    // second).
    void Init(TFLOAT a_fRange, TFLOAT a_fSpinSpeed, const TVector4 &a_rcColour);
    // Takes the particle: it follows m_oMatrix.
    void SetParticle(AParticle *a_pParticle);
    // Gives the particle back.
    void ReleaseParticle();
    // Spins (the angle stays in [0, 2pi)).
    void Spin(TFLOAT a_fDeltaTime);
    void UpdateAt(const TVector4 &a_rcPosition, TFLOAT a_fDeltaTime);
    // Moves the particle under a_rcPosition.
    void PlaceOnFloor(const TVector4 &a_rcPosition);
    void SetAlpha(TFLOAT a_fAlpha);
    // Returns the particle's position.
    TVector4 *GetParticlePosition();

    // Whether a particle has been taken.
    TBOOL HasParticle() const { return m_pParticle != TNULL; }

    AParticle *m_pParticle; // 0x00
    TUINT8 m_aUnk04[0xC];   // 0x04..0x0F
    TMatrix44 m_oMatrix;    // 0x10
    TFLOAT m_fAngle;        // 0x50
    TFLOAT m_fRange;        // 0x54
    TFLOAT m_fSpinSpeed;    // 0x58
    TUINT8 m_aUnk5C[0x4];   // 0x5C
    TVector4 m_vColour;     // 0x60: the alpha (0x6C) is also scaled by the distance
};

#endif

#ifndef GAME_TUNK7F16DD94_H
#define GAME_TUNK7F16DD94_H

#include "toshi/TVector4.h"

// A frame round one axis (0x40 bytes): two unit vectors perpendicular to the
// axis, the axis and (0, 0, 0, 1). It measures a vector's angle round the
// axis and turns vectors round it. The code is in src/game/Unk7F16D8D4.cpp;
// the original's names are unknown.
class TUnk7F16DD94 {
public:
    TUnk7F16DD94(const TVector4 &a_rAxis);

    // The angle of a_rVec round the axis, from m_vSide towards m_vUp.
    TFLOAT GetAngle(const TVector4 &a_rVec) const;
    // Turns a_rVec by a_fAngle round the axis.
    void Rotate(TFLOAT a_fAngle, TVector4 &a_rVec) const;

    // The constructor sets the rows through these (the copies read the
    // vectors from the frame).
    void SetSide(const TVector4 &a_rVec) { m_vSide = a_rVec; }
    void SetUp(const TVector4 &a_rVec) { m_vUp = a_rVec; }
    void SetAxis(const TVector4 &a_rVec) { m_vAxis = a_rVec; }
    void SetOrigin(const TVector4 &a_rVec) { m_vOrigin = a_rVec; }

    TVector4 m_vSide; // 0x0
    TVector4 m_vUp;   // 0x10
    TVector4 m_vAxis; // 0x20
    TVector4 m_vOrigin; // 0x30: (0, 0, 0, 1)
};

// The two steering helpers of the seeker missile. The first gives the pitch
// (round x) and yaw (round y) of a_rDirection and ignores its last two
// arguments (the caller still passes them). The second turns the pitch and
// yaw towards a_rTarget - a_rPos (at most a_fTurnRate * a_fDeltaTime) and
// pushes a_rVelocity along the new direction. Their parameter order is the
// original's: GCC 2.95's float register allocation depends on it.
void Unk7F16D8D4(TFLOAT *a_pfPitch, TFLOAT *a_pfYaw, const TVector4 &a_rDirection,
                 const TVector4 &a_rUnused1, const TVector4 &a_rUnused2);
void Unk7F16DA10(TFLOAT *a_pfPitch, TFLOAT *a_pfYaw, TVector4 &a_rVelocity,
                 TFLOAT a_fDeltaTime, TFLOAT a_fTurnRate, const TVector4 &a_rTarget,
                 const TVector4 &a_rPos, TFLOAT a_fAcceleration, TFLOAT a_fMaxSpeed);

#endif

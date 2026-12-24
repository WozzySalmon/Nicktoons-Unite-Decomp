#ifndef TOSHI_TVECTOR3_H
#define TOSHI_TVECTOR3_H

#include "toshi/Defines.h"
#include "toshi/TVector2.h"

// Toshi's 3D vector (as in OpenBarnyard). The code is in
// src/toshi/TVector3.cpp.
class TVector3 {
public:
    // Defined first: GCC 2.95 doesn't inline a member function into an
    // inline function defined before it in the class.
    void Set(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
    {
        x = a_fX;
        y = a_fY;
        z = a_fZ;
    }

    TVector3() {}
    // User-declared, like TVector4's and TVector2's: a local initialised
    // from another vector then goes through this inline, and GCC addresses
    // the local from the stack pointer instead of keeping its address in a
    // saved register (TLightingNode::Render matches only with it).
    TVector3(const TVector3 &a_rcOther) { *this = a_rcOther; }
    TVector3(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) { Set(a_fX, a_fY, a_fZ); }
    // A component by index, as in TVector4 (TBoundingBox::IntersectsSphere).
    TFLOAT &operator[](TINT a_iIndex) { return (&x)[a_iIndex]; }
    const TFLOAT &operator[](TINT a_iIndex) const { return (&x)[a_iIndex]; }

    TFLOAT MagnitudeSq() const { return x * x + y * y + z * z; }
    // OpenBarnyard's.
    static TFLOAT DotProduct(const TVector3 &a_rcVec1, const TVector3 &a_rcVec2)
    {
        return a_rcVec1.x * a_rcVec2.x + a_rcVec1.y * a_rcVec2.y + a_rcVec1.z * a_rcVec2.z;
    }

    // OpenBarnyard's inline helpers.
    void Add(const TVector3 &a_rcVec)
    {
        x += a_rcVec.x;
        y += a_rcVec.y;
        z += a_rcVec.z;
    }
    // OpenToshi's: the sum of two vectors.
    void Add(const TVector3 &a_rcVec1, const TVector3 &a_rcVec2)
    {
        x = a_rcVec1.x + a_rcVec2.x;
        y = a_rcVec1.y + a_rcVec2.y;
        z = a_rcVec1.z + a_rcVec2.z;
    }
    void operator+=(const TVector3 &a_rcVec) { Add(a_rcVec); }
    TVector3 &operator-=(const TVector3 &a_rcVec)
    {
        x -= a_rcVec.x;
        y -= a_rcVec.y;
        z -= a_rcVec.z;
        return *this;
    }
    // OpenToshi's: a - b, component by component.
    void Substract(const TVector3 &a_rcVec1, const TVector3 &a_rcVec2)
    {
        x = a_rcVec1.x - a_rcVec2.x;
        y = a_rcVec1.y - a_rcVec2.y;
        z = a_rcVec1.z - a_rcVec2.z;
    }
    void Multiply(TFLOAT a_fScalar)
    {
        x *= a_fScalar;
        y *= a_fScalar;
        z *= a_fScalar;
    }
    TVector3 operator+(const TVector3 &a_rcVec) const { return TVector3(x + a_rcVec.x, y + a_rcVec.y, z + a_rcVec.z); }
    TVector3 operator-(const TVector3 &a_rcVec) const { return TVector3(x - a_rcVec.x, y - a_rcVec.y, z - a_rcVec.z); }
    TVector3 operator*(TFLOAT a_fScalar) const { return TVector3(x * a_fScalar, y * a_fScalar, z * a_fScalar); }
    void Multiply(const TVector3 &a_rcVec, TFLOAT a_fScalar)
    {
        x = a_rcVec.x * a_fScalar;
        y = a_rcVec.y * a_fScalar;
        z = a_rcVec.z * a_fScalar;
    }
    void CrossProduct(const TVector3 &a_rcVec1, const TVector3 &a_rcVec2)
    {
        TFLOAT fX = a_rcVec1.y * a_rcVec2.z - a_rcVec1.z * a_rcVec2.y;
        TFLOAT fY = a_rcVec1.z * a_rcVec2.x - a_rcVec1.x * a_rcVec2.z;
        TFLOAT fZ = a_rcVec1.x * a_rcVec2.y - a_rcVec1.y * a_rcVec2.x;
        Set(fX, fY, fZ);
    }
    void Negate()
    {
        x = -x;
        y = -y;
        z = -z;
    }
    // OpenBarnyard's is (a_rcVec2 - a_rcVec1).MagnitudeSq(); through a
    // temporary vector, GCC stores it to the stack.
    static TFLOAT DistanceSq(const TVector3 &a_rcVec1, const TVector3 &a_rcVec2)
    {
        TFLOAT fX = a_rcVec2.x - a_rcVec1.x;
        TFLOAT fY = a_rcVec2.y - a_rcVec1.y;
        TFLOAT fZ = a_rcVec2.z - a_rcVec1.z;
        return fX * fX + fY * fY + fZ * fZ;
    }

    // The game has no copy of the TSTRIPPED functions (see Defines.h): only
    // their constants are in the file's .rodata (1.0f before Normalize's
    // constants; 0.0f, 1.0f, then 1.0f between them and
    // GetAngleBetweenVector's; 0.0f after those). Where one of
    // OpenBarnyard's functions gives the same constants it is used;
    // IsNormalised and IsZero are made up.
    void Abs(const TVector3 &a_rcVec);
    TFLOAT Magnitude() const;
    static TFLOAT Distance(const TVector3 &a_rcVec1, const TVector3 &a_rcVec2);
    void Divide(TFLOAT a_fScalar) TSTRIPPED;
    void Normalize();
    // Normalizes the vector and returns its old magnitude.
    TFLOAT NormalizeMag() TSTRIPPED;
    TBOOL IsNormalised() const TSTRIPPED;
    // Sets the vector to the point a_fT of the way from a_rcStart to
    // a_rcFinish, or from itself to a_rcFinish.
    void Lerp(const TVector3 &a_rcStart, const TVector3 &a_rcFinish, TFLOAT a_fT);
    void Lerp(const TVector3 &a_rcFinish, TFLOAT a_fT);
    void RotateZ(TFLOAT a_fRotation);
    TFLOAT GetAngleBetweenVector(const TVector3 &a_rcVec) const;
    TBOOL IsZero() const TSTRIPPED;

    static const TVector3 VEC_ZERO;
    static const TVector3 VEC_POSX;
    static const TVector3 VEC_POSY;
    static const TVector3 VEC_POSZ;
    static const TVector3 VEC_NEGX;
    static const TVector3 VEC_NEGY;
    static const TVector3 VEC_NEGZ;
    static const TVector3 VEC_POSXPOSZ;
    static const TVector3 VEC_POSXNEGZ;
    static const TVector3 VEC_NEGXPOSZ;
    static const TVector3 VEC_NEGXNEGZ;

    TFLOAT x; // 0x0
    TFLOAT y; // 0x4
    TFLOAT z; // 0x8
};

inline TVector3 TVector2::GetVector3XY() const { return TVector3(x, y, 0.0f); }

#endif

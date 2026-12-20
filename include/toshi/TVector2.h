#ifndef TOSHI_TVECTOR2_H
#define TOSHI_TVECTOR2_H

#include "toshi/Defines.h"

class TVector3;

// Toshi's 2D vector (as in OpenBarnyard). The code is in
// src/toshi/TVector2.cpp.
class TVector2 {
public:
    // Defined first: GCC 2.95 doesn't inline a member function into an
    // inline function defined before it in the class.
    void Set(TFLOAT a_fX, TFLOAT a_fY)
    {
        x = a_fX;
        y = a_fY;
    }
    // OpenJPOG's Set from a two-float array.
    void Set(const TFLOAT a_pfVec[2])
    {
        x = a_pfVec[0];
        y = a_pfVec[1];
    }

    TVector2() {}
    TVector2(TFLOAT a_fX, TFLOAT a_fY) { Set(a_fX, a_fY); }
    // OpenJPOG's constructor from a two-float array.
    TVector2(const TFLOAT a_pfVec[2]) { Set(a_pfVec); }
    // As in OpenBarnyard. With it a TVector2 local gets its stack slot where
    // it is declared (the AI network editor's PickGround needs that).
    TVector2(const TVector2 &a_rcOther) { *this = a_rcOther; }

    void Negate()
    {
        x = -x;
        y = -y;
    }

    TFLOAT MagnitudeSq() const { return x * x + y * y; }
    TVector2 operator+(const TVector2 &a_rcVec) const { return TVector2(x + a_rcVec.x, y + a_rcVec.y); }
    TVector2 operator-(const TVector2 &a_rcVec) const { return TVector2(x - a_rcVec.x, y - a_rcVec.y); }
    TVector2 operator*(TFLOAT a_fScalar) const { return TVector2(x * a_fScalar, y * a_fScalar); }
    // OpenBarnyard's Add and operator+=.
    void Add(const TVector2 &a_rcVec)
    {
        x += a_rcVec.x;
        y += a_rcVec.y;
    }
    void operator+=(const TVector2 &a_rcVec) { Add(a_rcVec); }
    // OpenBarnyard's Multiply by a scalar.
    void Multiply(TFLOAT a_fScalar)
    {
        x *= a_fScalar;
        y *= a_fScalar;
    }
    TVector2 &operator-=(const TVector2 &a_rcVec)
    {
        x -= a_rcVec.x;
        y -= a_rcVec.y;
        return *this;
    }

    // The game has no copy of the TSTRIPPED functions (see Defines.h): only
    // their constants are in the file's .rodata (1.0f before Normalize's
    // constants; 0.0f, 1.0f, then 1.0f, 0.0f, then 0.0f after them). Where
    // one of OpenBarnyard's functions gives the same constants it is used;
    // SetUnitX and IsZero are made up.
    TFLOAT Magnitude() const;
    void Divide(TFLOAT a_fScalar) TSTRIPPED;
    void Normalize();
    // Normalizes the vector and returns its old magnitude.
    TFLOAT NormalizeMag() TSTRIPPED;
    void SetUnitX() TSTRIPPED;
    TBOOL IsZero() const TSTRIPPED;
    // Sets the vector to the point a_fT of the way from a_rcStart to a_rcEnd.
    void Lerp(const TVector2 &a_rcStart, const TVector2 &a_rcEnd, TFLOAT a_fT);
    // From here to a_rcEnd (OpenBarnyard's TVector3 has the same overload).
    void Lerp(const TVector2 &a_rcEnd, TFLOAT a_fT) { Lerp(*this, a_rcEnd, a_fT); }
    // Rotates the vector clockwise by a_fAngle radians.
    void Rotate(TFLOAT a_fAngle);
    // Scales the vector down to a_fMaxMagnitude if it is longer.
    void ClampMagnitude(TFLOAT a_fMaxMagnitude);

    // Toshi 1.0's (OpenJPOG's TKernelInterface exports it): the vector as
    // (x, y, 0), by value. Defined inline in toshi/TVector3.h.
    TVector3 GetVector3XY() const;

    static const TVector2 VEC_ZERO;
    static const TVector2 VEC_POSX;
    static const TVector2 VEC_POSY;
    static const TVector2 VEC_NEGX;
    static const TVector2 VEC_NEGY;

    TFLOAT x; // 0x0
    TFLOAT y; // 0x4
};

#endif

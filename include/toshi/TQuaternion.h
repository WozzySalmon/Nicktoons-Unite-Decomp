#ifndef TOSHI_TQUATERNION_H
#define TOSHI_TQUATERNION_H

#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

class TMatrix44;

// Toshi's quaternion (0x10 bytes), as in OpenToshi (de Blob). It has no
// operator= of its own: copies are word copies. The code is in
// src/toshi/TQuaternion.cpp, in the order of the declarations below.
class TQuaternion {
public:
    // Defined first: GCC 2.95 doesn't inline a member function into an
    // inline function defined before it in the class.
    void Set(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ, TFLOAT a_fW)
    {
        x = a_fX;
        y = a_fY;
        z = a_fZ;
        w = a_fW;
    }

    TQuaternion() {}
    // User-declared, as OpenToshi's (a word copy through operator=):
    // ANTWorldEntity's constructor then copies the identity after its
    // vtable stores, as the original does.
    TQuaternion(const TQuaternion &a_rcOther) { *this = a_rcOther; }
    TQuaternion(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ, TFLOAT a_fW) { Set(a_fX, a_fY, a_fZ, a_fW); }

    // As in OpenBarnyard.
    void Negate()
    {
        x = -x;
        y = -y;
        z = -z;
        w = -w;
    }

    // w is negated twice: the compiler drops both stores late, after w has
    // taken a float register (the two RotateVectors skip f12).
    void SetConjugate()
    {
        Negate();
        w = -w;
    }

    TVector4 &AsVector4() { return *(TVector4 *)this; }
    const TVector4 &AsVector4() const { return *(const TVector4 *)this; }

    // Doesn't match yet: the same operations, scheduled in another order.
    TQuaternion &operator*=(const TQuaternion &a_rcQuat) __asm__("fn_7F29499C");
    TQuaternion &operator*=(TFLOAT a_fScalar);
    TQuaternion &operator/=(TFLOAT a_fScalar);
    TQuaternion operator*(const TQuaternion &a_rcQuat) const;
    void RotateAroundAxis(const TVector3 &a_rcAxis, TFLOAT a_fAngle);
    // The same code as RotateAroundAxis; the axis type is a guess.
    void Unk7F294BB0(const TVector4 &a_rcAxis, TFLOAT a_fAngle);
    void SetRotation(const TVector3 &a_rcAxis, TFLOAT a_fAngle);
    static void Slerp(TQuaternion &a_rOut, const TQuaternion &a_rStart, const TQuaternion &a_rEnd, TFLOAT a_fProgress);
    // Slerps this quaternion toward a_rEnd in place: AWeaponWaterSpray's
    // call passes the same quaternion as output and start and forms the
    // end's address at the call, as an inline wrapper does.
    void Slerp(const TQuaternion &a_rEnd, TFLOAT a_fProgress) { Slerp(*this, *this, a_rEnd, a_fProgress); }
    // Reads a matrix and writes a quaternion (TMatrix44::Unk7F293890 in
    // src/toshi/TMatrix44.cpp, OpenToshi's MatToQuat).
    void Unk7F293890(const TMatrix44 &a_rMatrix) __asm__("fn_7F293890");
    // q * v * conjugate(q).
    static void RotateVector(TVector3 &a_rOut, const TQuaternion &a_rcQuat, const TVector3 &a_rcVec) __asm__("fn_7F294E88");
    static void RotateVector(TVector4 &a_rOut, const TQuaternion &a_rcQuat, const TVector4 &a_rcVec) __asm__("fn_7F294F84");
    // In place, as TMatrix44's (AProjectileGhostFist's sparks).
    void RotateVector(TVector4 &a_rVector) const { RotateVector(a_rVector, *this, a_rVector); }

    TFLOAT x; // 0x0
    TFLOAT y; // 0x4
    TFLOAT z; // 0x8
    TFLOAT w; // 0xC
};

#endif

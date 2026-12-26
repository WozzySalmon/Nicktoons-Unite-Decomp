#ifndef TOSHI_TVECTOR4_H
#define TOSHI_TVECTOR4_H

#include "toshi/Defines.h"
#include "toshi/TVector3.h"

// Toshi's 4D vector. Most functions are out of line, as in OpenToshi's (de
// Blob) TVector4; the code is in src/toshi/TVector4.cpp, in the order of the
// declarations below. Functions whose name or kind (static or member) the
// code can't show keep their address names.
class TVector4 {
public:
    // OpenBarnyard's: the first three components as a TVector3.
    TVector3 &AsVector3() { return *reinterpret_cast<TVector3 *>(this); }
    const TVector3 &AsVector3() const { return *reinterpret_cast<const TVector3 *>(this); }

    // Defined first: GCC 2.95 doesn't inline a member function into an
    // inline function defined before it in the class.
    void Set(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ, TFLOAT a_fW)
    {
        x = a_fX;
        y = a_fY;
        z = a_fZ;
        w = a_fW;
    }

    // OpenBarnyard's: the TVector3 with w 1.0f.
    void Set(const TVector3 &a_rcVec)
    {
        x = a_rcVec.x;
        y = a_rcVec.y;
        z = a_rcVec.z;
        w = 1.0f;
    }

    // The TVector3 with w 1.0f, through the four-float Set: the arguments
    // are read z, y, w, x (Set(const TVector3 &) stores x, y, z, w in
    // order; ANTWorldEntityAnimated's particle direction needs this one).
    void operator=(const TVector3 &a_rcVec) { Set(a_rcVec.x, a_rcVec.y, a_rcVec.z, 1.0f); }

    TVector4() {}
    // OpenToshi's AsArray: the components as an array.
    TFLOAT *AsArray() { return (TFLOAT *)this; }
    const TFLOAT *AsArray() const { return (const TFLOAT *)this; }
    // A component by index, as a reference: the element's address is then
    // the base plus the offset (`lfsx f, rBase, rIndex`;
    // TMath::SweptSegmentVsTriangle).
    const TFLOAT &operator[](TINT a_iIndex) const { return AsArray()[a_iIndex]; }
    // User-declared, as in the original: with it, functions in AAIBehaviour,
    // AParticleDrag, APlayerBehaviour, AWeaponBubbleWand, Unk7F1522BC and
    // TVector4.cpp match (GCC no longer merges two copies of one vector).
    TVector4(const TVector4 &a_rcOther) { *this = a_rcOther; }
    TVector4(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ, TFLOAT a_fW = 1.0f) { Set(a_fX, a_fY, a_fZ, a_fW); }

    // Copies a_rcVec (Set or operator=).
    void Copy(const TVector4 &a_rcVec);
    void Abs4(const TVector4 &a_rcVec);
    void Multiply(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2);
    void Multiply(const TVector4 &a_rcVec, TFLOAT a_fScalar);
    void Divide(const TVector4 &a_rcVec, TFLOAT a_fScalar);
    void Abs4();
    void Multiply(const TVector4 &a_rcVec);
    void Multiply(TFLOAT a_fScalar);
    void Divide(TFLOAT a_fScalar);
    // The game has no copy of the TSTRIPPED functions (see Defines.h): only
    // their 1.0f constants are in the file's .rodata (one after Divide's,
    // one after GetAngleBetweenVector's). Divide4 is a guess; IsNormalised
    // is OpenToshi's, which has only that constant.
    void Divide4(TFLOAT a_fScalar) TSTRIPPED;
    bool IsEqual(const TVector4 &a_rcVec) const;
    // Inline over IsEqual: its this is a copy of the caller's argument (not
    // marked as a pointer), so ProDG's alias analysis can't tell later reads
    // through that register from stack stores (ABeamEffect::StretchModels).
    bool operator==(const TVector4 &a_rcVec) const { return IsEqual(a_rcVec); }
    TFLOAT MagnitudeSqXZ() const;
    TFLOAT MagnitudeSq() const;
    TFLOAT Magnitude() const;
    TFLOAT MagnitudeXZ() const;
    // Clears y and normalises x and z ((0, 0, 1) if both are 0); returns the
    // length on the XZ plane.
    TFLOAT NormaliseXZ();
    void Normalise();
    TFLOAT NormaliseMag();
    // x * x' + y * y' + z * z' (DotProduct3, static or member).
    TFLOAT DotProduct3(const TVector4 &a_rcVec) const;
    // OpenBarnyard's static DotProduct3, inline over the member. Passing a
    // local through it makes ProDG form the local's address again at the call
    // instead of reusing a saved register (AProjectileFreezeRayCharged).
    static TFLOAT DotProduct3(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2) { return a_rcVec1.DotProduct3(a_rcVec2); }
    static TFLOAT DistanceSq(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2);
    static TFLOAT Distance(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2);
    static TFLOAT DistanceXZ(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2);
    // Squared distance in the XZ plane (inlined by APopperBehaviour's slot 14).
    static TFLOAT DistanceSqXZ(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
    {
        TFLOAT fDX = a_rcVec1.x - a_rcVec2.x;
        TFLOAT fDZ = a_rcVec1.z - a_rcVec2.z;
        return fDX * fDX + fDZ * fDZ;
    }
    void CrossProduct(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2);
    void Lerp4(const TVector4 &a_rcStart, const TVector4 &a_rcFinish, TFLOAT a_fT);
    void Lerp3(const TVector4 &a_rcStart, const TVector4 &a_rcFinish, TFLOAT a_fT);
    void RotateX(TFLOAT a_fAngle);
    void RotateY(TFLOAT a_fAngle);
    TFLOAT GetAngleBetweenVector(const TVector4 &a_rcVec) const;
    // Scales the vector down to a_fMaxLength if it's longer (in xyz or in xz).
    void ClampLength(TFLOAT a_fMaxLength);
    void ClampLengthXZ(TFLOAT a_fMaxLength);
    TBOOL IsNormalised(TFLOAT a_fVal) const TSTRIPPED;
    void ProjectNormalToPlane(const TVector4 &a_rcVec, const TVector4 &a_rcVec2);
    // Returns a unit vector perpendicular to a_rcVec, with x or y 0 (the
    // larger of |x| and |y| stays). Static and by value: callers pass the
    // result's address in r3 and use that object, not the returned pointer
    // (AZombieBase::IsSummonSpaceFree).
    static TVector4 GetPerpendicular(const TVector4 &a_rcVec);
    // Returns a_rcVec rotated by a_fAngle around a_rcAxis (Rodrigues).
    static TVector4 RotateAround(const TVector4 &a_rcVec, const TVector4 &a_rcAxis, TFLOAT a_fAngle);

    TVector4 operator+(const TVector4 &a_rcOther) const
    {
        TVector4 vResult;
        vResult.x = x + a_rcOther.x;
        vResult.y = y + a_rcOther.y;
        vResult.z = z + a_rcOther.z;
        vResult.w = w;
        return vResult;
    }
    TVector4 operator-(const TVector4 &a_rcOther) const
    {
        TVector4 vResult;
        vResult.x = x - a_rcOther.x;
        vResult.y = y - a_rcOther.y;
        vResult.z = z - a_rcOther.z;
        vResult.w = w;
        return vResult;
    }
    // OpenToshi's Substract: x, y and z only.
    void Substract(const TVector4 &a_rcVec)
    {
        x -= a_rcVec.x;
        y -= a_rcVec.y;
        z -= a_rcVec.z;
    }
    // OpenToshi's: a - b (x, y and z), with a's w.
    void Substract(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
    {
        x = a_rcVec1.x - a_rcVec2.x;
        y = a_rcVec1.y - a_rcVec2.y;
        z = a_rcVec1.z - a_rcVec2.z;
        w = a_rcVec1.w;
    }
    // OpenToshi's operator-=: Substract (x, y and z only).
    TVector4 &operator-=(const TVector4 &a_rcVec)
    {
        Substract(a_rcVec);
        return *this;
    }
    // OpenBarnyard's operator*=: Multiply by a scalar in place.
    void operator*=(TFLOAT a_fScalar) { Multiply(a_fScalar); }
    // OpenBarnyard's operator/=: Divide by a scalar in place.
    void operator/=(TFLOAT a_fScalar) { Divide(a_fScalar); }
    // OpenBarnyard's Negate3: the vector with x, y and z negated.
    void Negate3(const TVector4 &a_rcVec)
    {
        x = -a_rcVec.x;
        y = -a_rcVec.y;
        z = -a_rcVec.z;
        w = a_rcVec.w;
    }
    void Negate()
    {
        x = -x;
        y = -y;
        z = -z;
        w = -w;
    }
    // OpenToshi's Negate3: x, y and z only. w is negated twice, as in
    // TQuaternion::SetConjugate: both stores go late, after w has taken a
    // float register (ACrocker::UpdateShieldEffects skips f12).
    void Negate3()
    {
        Negate();
        w = -w;
    }
    // OpenBarnyard's Add: x, y and z only.
    void Add(const TVector4 &a_rcVec)
    {
        x += a_rcVec.x;
        y += a_rcVec.y;
        z += a_rcVec.z;
    }
    void Add(const TVector3 &a_rcVec)
    {
        x += a_rcVec.x;
        y += a_rcVec.y;
        z += a_rcVec.z;
    }
    // OpenBarnyard's: a + b (x, y and z), with a's w.
    void Add(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
    {
        x = a_rcVec1.x + a_rcVec2.x;
        y = a_rcVec1.y + a_rcVec2.y;
        z = a_rcVec1.z + a_rcVec2.z;
        w = a_rcVec1.w;
    }
    // OpenBarnyard's operator+=: Add (x, y and z only). Defined after Add so
    // that ProDG inlines it.
    void operator+=(const TVector4 &a_rcVec) { Add(a_rcVec); }
    TVector4 operator/(TFLOAT a_fScalar) const
    {
        TVector4 vResult;
        vResult.Divide(*this, a_fScalar);
        return vResult;
    }
    TVector4 operator*(const TVector4 &a_rcOther) const
    {
        TVector4 vResult;
        vResult.Multiply(*this, a_rcOther);
        return vResult;
    }
    TVector4 operator*(TFLOAT a_fScalar) const
    {
        TVector4 vResult;
        vResult.Multiply(*this, a_fScalar);
        return vResult;
    }

    static const TVector4 VEC_ZERO;
    static const TVector4 VEC_POSX;
    static const TVector4 VEC_POSY;
    static const TVector4 VEC_POSZ;
    static const TVector4 VEC_NEGX;
    static const TVector4 VEC_NEGY;
    static const TVector4 VEC_NEGZ;

    TFLOAT x; // 0x0
    TFLOAT y; // 0x4
    TFLOAT z; // 0x8
    TFLOAT w; // 0xC
} __attribute__((aligned(16)));

#endif

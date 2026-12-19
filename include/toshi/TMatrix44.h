#ifndef TOSHI_TMATRIX44_H
#define TOSHI_TMATRIX44_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class TPlane;
class TQuaternion;

// The rows of a TMatrix44 (OpenBarnyard's BASISVECTOR).
enum BASISVECTOR {
    BASISVECTOR_RIGHT,
    BASISVECTOR_UP,
    BASISVECTOR_FORWARD,
    BASISVECTOR_TRANSLATION
};

// Toshi's 4x4 matrix (0x40 bytes), as in OpenToshi (de Blob). The code is
// in src/toshi/TMatrix44.cpp, in the order of the declarations below; the
// functions not verified yet keep their address names.
class TMatrix44 {
public:
    // Defined first: GCC 2.95 doesn't inline a member function into an
    // inline function defined before it in the class.
    void Set(TFLOAT a_f11, TFLOAT a_f12, TFLOAT a_f13, TFLOAT a_f14, TFLOAT a_f21, TFLOAT a_f22, TFLOAT a_f23,
             TFLOAT a_f24, TFLOAT a_f31, TFLOAT a_f32, TFLOAT a_f33, TFLOAT a_f34, TFLOAT a_f41, TFLOAT a_f42,
             TFLOAT a_f43, TFLOAT a_f44)
    {
        m_f11 = a_f11;
        m_f12 = a_f12;
        m_f13 = a_f13;
        m_f14 = a_f14;
        m_f21 = a_f21;
        m_f22 = a_f22;
        m_f23 = a_f23;
        m_f24 = a_f24;
        m_f31 = a_f31;
        m_f32 = a_f32;
        m_f33 = a_f33;
        m_f34 = a_f34;
        m_f41 = a_f41;
        m_f42 = a_f42;
        m_f43 = a_f43;
        m_f44 = a_f44;
    }

    // The element in row a_iRow, column a_iCol.
    TFLOAT &Get(TINT a_iRow, TINT a_iCol) { return (&m_f11)[a_iRow * 4 + a_iCol]; }
    const TFLOAT &Get(TINT a_iRow, TINT a_iCol) const { return (&m_f11)[a_iRow * 4 + a_iCol]; }

    TMatrix44() {}
    // User-declared, like TVector4's: a copy then goes through operator=
    // with the destination's address taken first, which gives the original's
    // block-copy registers (APickupUnlimitedPower, ASyndicateGrunt).
    TMatrix44(const TMatrix44 &a_rcOther) { *this = a_rcOther; }
    TMatrix44(TFLOAT a_f11, TFLOAT a_f12, TFLOAT a_f13, TFLOAT a_f14, TFLOAT a_f21, TFLOAT a_f22, TFLOAT a_f23,
              TFLOAT a_f24, TFLOAT a_f31, TFLOAT a_f32, TFLOAT a_f33, TFLOAT a_f34, TFLOAT a_f41, TFLOAT a_f42,
              TFLOAT a_f43, TFLOAT a_f44)
    {
        Set(a_f11, a_f12, a_f13, a_f14, a_f21, a_f22, a_f23, a_f24, a_f31, a_f32, a_f33, a_f34, a_f41, a_f42, a_f43,
            a_f44);
    }

    // The identity matrix and the zero matrix, in .bss: the file's static
    // initialiser (fn_7F293C00) writes them.
    static TMatrix44 IDENTITY;
    static TMatrix44 ZERO __asm__("lbl_8012EE50");

    void Identity();
    // this = the inverse of a_rcMatrix, which has no scale.
    void InvertOrthogonal(const TMatrix44 &a_rcMatrix);
    void Transpose(const TMatrix44 &a_rcMatrix);
    // this = a_rcMatrix1 + a_rcMatrix2 (the skin shader blends bone
    // matrices with it).
    void Unk7F292CC4(const TMatrix44 &a_rcMatrix1, const TMatrix44 &a_rcMatrix2);
    // this += a_rcMatrix (the skin shader's weighted bone sum).
    TMatrix44 &operator+=(const TMatrix44 &a_rcMatrix)
    {
        Unk7F292CC4(*this, a_rcMatrix);
        return *this;
    }
    // this = a_rcLeft * a_rcRight.
    void Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight);
    // this = this * a_rcRight (OpenBarnyard's, out of line there; inline
    // here: AModelInstance and TUnk7F059C10 copy the matrix inline).
    void Multiply(const TMatrix44 &a_rcRight)
    {
        TMatrix44 matCopy = *this;
        Multiply(matCopy, a_rcRight);
    }
    // OpenBarnyard's and OpenToshi's operator*: a matrix product by value.
    TMatrix44 operator*(const TMatrix44 &a_rcRight) const
    {
        TMatrix44 matResult;
        matResult.Multiply(*this, a_rcRight);
        return matResult;
    }
    // this = a_rcMatrix * a_fScalar.
    void Unk7F292D94(const TMatrix44 &a_rcMatrix, TFLOAT a_fScalar);
    // Inverts a matrix without scale in place (TCameraObject::Render).
    void InvertOrthogonal();
    // The game has no copy of the TSTRIPPED functions (see Defines.h): only
    // their constants are in the file's .rodata, before Unk7F292E54's: 0.0f
    // and 1.0f twice, 0.0f, then 0.0f and the double 1.0, then OpenToshi's
    // IsOrthonormal's and IsOrthogonal's; and 0.0f, 1.0f after it. Invert
    // and the two Is functions are OpenToshi's; the others are made up.
    TBOOL Invert(const TMatrix44 &a_rcMatrix) TSTRIPPED;
    TBOOL Invert2(const TMatrix44 &a_rcMatrix) TSTRIPPED;
    TBOOL IsZero() const TSTRIPPED;
    TFLOAT InverseDeterminant() const TSTRIPPED;
    TBOOL IsOrthonormal() const TSTRIPPED;
    TBOOL IsOrthogonal() const TSTRIPPED;
    // TTRUE if the basis is left-handed (the right and up rows' cross
    // product points away from the forward row).
    TBOOL Unk7F292E54() const;
    void SetTranslationOnly(const TVector3 &a_rcTranslation) TSTRIPPED;
    void Scale(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ);
    void Scale(const TVector4 &a_rcScalars);
    // Calls RotateX, RotateY and RotateZ in order (OpenToshi's Rotate).
    void Rotate(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ);
    // Rotations about one axis (OpenToshi's; TTransformObject's Euler mode
    // calls them in its axis order).
    void RotateX(TFLOAT a_fAngle);
    void RotateY(TFLOAT a_fAngle);
    void RotateZ(TFLOAT a_fAngle);
    // Three more functions with the same code as RotateX, RotateY and
    // RotateZ, in that order; the game's code calls these.
    void Unk7F293218(TFLOAT a_fAngle);
    void Unk7F2932B8(TFLOAT a_fAngle);
    void Unk7F293358(TFLOAT a_fAngle);
    // Sets the matrix's rotation from a direction and an up vector, which
    // chooses the remaining axis (OpenToshi's LookAtDirection).
    void Unk7F2933F8(const TVector4 &a_rcDirection, const TVector4 &a_rcUp) __asm__("fn_7F2933F8");
    // a_rOut = a_rcMatrix * a_rcVector, with the translation (OpenToshi's).
    static void TransformVector(TVector3 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector3 &a_rcVector);
    static void TransformVector(TVector4 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector);
    // Transforms a_rVector in place (an inline over the static one; see
    // AWeaponWaterSpray, whose call forms the matrix address at the call).
    void TransformVector(TVector4 &a_rVector) const { TransformVector(a_rVector, *this, a_rVector); }
    // a_rOut = a_rcMatrix * a_rcVector, without the translation (OpenToshi's
    // RotateVector; the TVector4 one keeps the vector's w).
    static void RotateVector(TVector3 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector3 &a_rcVector);
    static void RotateVector(TVector4 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector);
    // Rotates a_rVector in place (an inline over the static one; see
    // AProjectileAirBlastVortex::Unk03).
    void RotateVector(TVector4 &a_rVector) const { RotateVector(a_rVector, *this, a_rVector); }
    // a_rOut = a_rcPlane transformed by a_rcMatrix (OpenToshi's TransformPlane).
    static void TransformPlane(TPlane &a_rOut, const TMatrix44 &a_rcMatrix, const TPlane &a_rcPlane);
    // a_rOut = a_rcPlane transformed by a_rcMatrix (no scale).
    static void TransformPlaneOrthogonal(TPlane &a_rOut, const TMatrix44 &a_rcMatrix, const TPlane &a_rcPlane);
    // The rotation of a_rcMatrix as a quaternion (OpenToshi's MatToQuat).
    static void Unk7F293890(TQuaternion &a_rOut, const TMatrix44 &a_rcMatrix) __asm__("fn_7F293890");
    // Sets the rotation part from a quaternion and clears the rest.
    TMatrix44 &SetFromQuaternion(const TQuaternion &a_rcQuat);
    // this = a_rcParent with the rotation a_rcQuat and the translation
    // a_rcTranslation (OpenToshi's PushQuaternion).
    TMatrix44 &PushQuaternion(const TQuaternion &a_rcQuat, const TMatrix44 &a_rcParent,
                              const TVector3 &a_rcTranslation);

    // A row as a vector (OpenBarnyard's).
    TVector4 &AsBasisVector4(BASISVECTOR a_iIndex) { return *(TVector4 *)((TUINT8 *)this + a_iIndex * 0x10); }
    const TVector4 &AsBasisVector4(BASISVECTOR a_iIndex) const
    {
        return *(const TVector4 *)((const TUINT8 *)this + a_iIndex * 0x10);
    }
    TVector4 &GetTranslation() { return AsBasisVector4(BASISVECTOR_TRANSLATION); }
    const TVector4 &GetTranslation() const { return AsBasisVector4(BASISVECTOR_TRANSLATION); }
    // OpenBarnyard's copy into a vector the caller declared earlier: with it
    // the vector's stack slot comes before a model reference taken in a
    // block between the declaration and the copy (AVlad).
    void GetTranslation(TVector4 &a_rOut) const { a_rOut = AsBasisVector4(BASISVECTOR_TRANSLATION); }
    // Moves the origin by (a_fX, a_fY, a_fZ) along the matrix's own axes
    // (the original Toshi's Translate; OpenBarnyard has it as a static
    // TranslateMatrix in PGUITRDisplayContext). The offset is a named local:
    // AWeaponFoamGloves::Unk7F190DB8 matches only with it.
    void Translate(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
    {
        TVector4 vPos(a_fX, a_fY, a_fZ, 1.0f);
        TMatrix44::TransformVector(GetTranslation(), *this, vPos);
    }
    // Sets a row, its w 1 for the translation and 0 for the axes
    // (OpenToshi's SetBasisVector; the game's LookAtDirection sets the three
    // axes with it).
    void SetBasisVector(BASISVECTOR a_iIndex, const TVector4 &a_rcVector)
    {
        TVector4 &rCol = AsBasisVector4(a_iIndex);
        rCol = a_rcVector;
        rCol.w = (a_iIndex >= 3) ? 1.0f : 0.0f;
    }
    // Copies a row out (like GetTranslation(TVector4 &)); AWeaponFlareGun's
    // copy of the forward row needs the out parameter.
    void GetBasisVector4(BASISVECTOR a_iIndex, TVector4 &a_rOut) const { a_rOut = AsBasisVector4(a_iIndex); }
    void SetTranslation(const TVector4 &a_rTranslation) { AsBasisVector4(BASISVECTOR_TRANSLATION) = a_rTranslation; }
    // OpenToshi's SetBasisVector4: copies a whole row (APropBomb's decal
    // matrix; written out, the source vector's address stays in a register).
    void SetBasisVector4(BASISVECTOR a_iIndex, const TVector4 &a_rcVector) { AsBasisVector4(a_iIndex) = a_rcVector; }
    // OpenBarnyard's TMatrix44 has these too; the first three floats of a
    // row are a TVector3.
    TVector3 &AsBasisVector3(BASISVECTOR a_iIndex) { return *(TVector3 *)((TUINT8 *)this + a_iIndex * 0x10); }
    const TVector3 &AsBasisVector3(BASISVECTOR a_iIndex) const { return *(const TVector3 *)((const TUINT8 *)this + a_iIndex * 0x10); }
    TVector3 &GetTranslation3() { return AsBasisVector3(BASISVECTOR_TRANSLATION); }
    const TVector3 &GetTranslation3() const { return AsBasisVector3(BASISVECTOR_TRANSLATION); }

    TFLOAT m_f11, m_f12, m_f13, m_f14; // 0x0
    TFLOAT m_f21, m_f22, m_f23, m_f24; // 0x10
    TFLOAT m_f31, m_f32, m_f33, m_f34; // 0x20
    TFLOAT m_f41, m_f42, m_f43, m_f44; // 0x30
};

#endif

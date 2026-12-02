#ifndef TOSHI_TMATRIX44_H
#define TOSHI_TMATRIX44_H

#include "toshi/Defines.h"

class TPlane;
class TQuaternion;
class TVector3;
class TVector4;

// The rows of a TMatrix44 (OpenBarnyard's BASISVECTOR).
enum BASISVECTOR {
    BASISVECTOR_RIGHT,
    BASISVECTOR_UP,
    BASISVECTOR_FORWARD,
    BASISVECTOR_TRANSLATION
};

// Toshi's 4x4 matrix (0x40 bytes), with only what the skeleton code uses.
// The code is in game/Unk7F292AE8.cpp, not decompiled yet: the functions
// keep their address names.
class TMatrix44 {
public:
    // The identity matrix (OpenJPOG's IDENTITY), in .bss: the static
    // initialiser of game/Unk7F292AE8.cpp (fn_7F293C00) writes it, and the
    // zero matrix after it (lbl_8012EE50).
    static TMatrix44 IDENTITY __asm__("lbl_8012EE10");

    TMatrix44() {}
    TMatrix44(TFLOAT a_f11, TFLOAT a_f12, TFLOAT a_f13, TFLOAT a_f14, TFLOAT a_f21, TFLOAT a_f22, TFLOAT a_f23,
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

    void Identity() __asm__("fn_7F292AE8");
    // this = a_rcLeft * a_rcRight (the order is a guess).
    void Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight) __asm__("fn_7F292D00");
    // Sets the rotation part from a quaternion.
    void SetFromQuaternion(const TQuaternion &a_rcQuat) __asm__("fn_7F293AD0");
    // Inverts a matrix without scale in place (TCameraObject::Render).
    void InvertOrthogonal() __asm__("fn_7F292DCC");
    // this = the inverse of a_rcMatrix, which has no scale.
    void InvertOrthogonal(const TMatrix44 &a_rcMatrix) __asm__("fn_7F292B58");
    // a_rOut = a_rcPlane transformed by a_rcMatrix (no scale).
    static void TransformPlaneOrthogonal(TPlane &a_rOut, const TMatrix44 &a_rcMatrix, const TPlane &a_rcPlane)
        __asm__("fn_7F293844");
    // a_rOut = a_rcMatrix * a_rcVector (OpenBarnyard's).
    static void TransformVector(TVector3 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector3 &a_rcVector)
        __asm__("fn_7F2934D4");
    // Sets the matrix's rotation from a direction and an up vector, which
    // chooses the remaining axis (AParticleAttractor::Apply).
    void Unk7F2933F8(const TVector4 &a_rcDirection, const TVector4 &a_rcUp) __asm__("fn_7F2933F8");
    // Rotates the matrix by the sine and cosine fn_7F28FE58 returns for a_fUnk.
    void Unk7F293218(TFLOAT a_fUnk) __asm__("fn_7F293218");
    // Used by the world mesh's Render (the renderer's current matrix).
    void Unk7F2B36E4() __asm__("fn_7F2B36E4");
    // Rotates the matrix by fn_7F28FE58's sine and cosine of a_fUnk
    // (ACrystalCentre's random spin).
    void Unk7F293358(TFLOAT a_fUnk) __asm__("fn_7F293358");
    // A rotation by an angle in radians (AActorComponent turns its owner).
    void Unk7F2932B8(TFLOAT a_fAngle) __asm__("fn_7F2932B8");
    // a_rOut = this * a_rcVector (a TVector4, with a translation column).
    static void Unk7F293550(TVector4 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector)
        __asm__("fn_7F293550");
    // a_rOut = a_rcMatrix * a_rcVector, including the translation row.
    static void Unk7F293658(TVector4 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector)
        __asm__("fn_7F293658");

    // Rotations about one axis and a scale (OpenBarnyard's; the names come
    // from TTransformObject's Euler mode, which calls them in its axis order).
    void RotateX(TFLOAT a_fAngle) __asm__("fn_7F293038");
    void RotateY(TFLOAT a_fAngle) __asm__("fn_7F2930D8");
    void RotateZ(TFLOAT a_fAngle) __asm__("fn_7F293178");
    // Calls RotateX, RotateY and RotateZ in order (fn_7F292FDC).
    void Unk7F292FDC(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("fn_7F292FDC");
    void Scale(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("fn_7F292ED8");
    // this = a_rcParent with the rotation a_rcQuat and the translation
    // a_rcTranslation (OpenBarnyard's PushQuaternion).
    void PushQuaternion(const TQuaternion &a_rcQuat, const TMatrix44 &a_rcParent, const TVector3 &a_rcTranslation)
        __asm__("fn_7F293B98");

    // The skin shader's matrix helpers (their code is in this class's unit).
    void Unk7F292CC4(TMatrix44 &a_rOut, const TMatrix44 &a_rcOther) __asm__("fn_7F292CC4");
    static void Unk7F292D94(TMatrix44 &a_rOut, const void *a_pData, TFLOAT a_fScale) __asm__("fn_7F292D94");
    static void Unk7F2935F4(TVector4 &a_rOut, const TMatrix44 &a_rcMatrix, const void *a_pData,
                            const TFLOAT *a_pScale, const void *a_pColour, TINT a_iUnk0,
                            const void *a_pOther, TINT a_iUnk1) __asm__("fn_7F2935F4");

    // A row as a vector (OpenBarnyard's).
    TVector4 &AsBasisVector4(BASISVECTOR a_iIndex) { return *(TVector4 *)((TUINT8 *)this + a_iIndex * 0x10); }
    const TVector4 &AsBasisVector4(BASISVECTOR a_iIndex) const
    {
        return *(const TVector4 *)((const TUINT8 *)this + a_iIndex * 0x10);
    }
    TVector4 &GetTranslation() { return AsBasisVector4(BASISVECTOR_TRANSLATION); }
    const TVector4 &GetTranslation() const { return AsBasisVector4(BASISVECTOR_TRANSLATION); }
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

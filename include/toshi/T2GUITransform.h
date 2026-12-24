#ifndef TOSHI_T2GUITRANSFORM_H
#define TOSHI_T2GUITRANSFORM_H

#include "toshi/Defines.h"
#include "toshi/TVector2.h"

// Toshi's 2D transform of the GUI (as OpenBarnyard's T2GUITransform): two
// matrix rows and a translation. The code is in src/toshi/T2GUITransform.cpp.
class T2GUITransform {
public:
    T2GUITransform();

    void SetIdentity()
    {
        m_aVectors[0].Set(1.0f, 0.0f);
        m_aVectors[1].Set(0.0f, 1.0f);
        m_aVectors[2].Set(0.0f, 0.0f);
    }

    // OpenBarnyard's: the counter HUD reaches its frame's position through
    // these (the transform's address is kept in a register).
    void SetTranslation(TFLOAT a_fX, TFLOAT a_fY)
    {
        m_aVectors[2].x = a_fX;
        m_aVectors[2].y = a_fY;
    }
    void GetTranslation(TVector2 &a_rOut) const
    {
        a_rOut.x = m_aVectors[2].x;
        a_rOut.y = m_aVectors[2].y;
    }
    // The same into two floats (AMessageBoxHudElement's frame layout reads the
    // title's position through this: one load each, straight into place).
    void GetTranslation(TFLOAT &a_rfX, TFLOAT &a_rfY) const
    {
        a_rfX = m_aVectors[2].x;
        a_rfY = m_aVectors[2].y;
    }

    void PreMultiply(const T2GUITransform &a_rTransform);
    // Scales by a_fX and a_fY (the HUD icons; a local transform each time).
    void Scale(TFLOAT a_fX, TFLOAT a_fY)
    {
        T2GUITransform oScale;
        oScale.m_aVectors[0].Set(a_fX, 0.0f);
        oScale.m_aVectors[1].Set(0.0f, a_fY);
        oScale.m_aVectors[2].Set(0.0f, 0.0f);
        PreMultiply(oScale);
    }
    void Rotate(TFLOAT a_fAngle);
    void Transform(TVector2 &a_rOutVec, const TVector2 &a_rVec) const;
    static void Multiply(T2GUITransform &a_rOut, const T2GUITransform &a_rA, const T2GUITransform &a_rB);
    void GetInverse(T2GUITransform &a_rInverse) const;

    TVector2 m_aVectors[3]; // 0x0: two matrix rows, then the translation
};

#endif

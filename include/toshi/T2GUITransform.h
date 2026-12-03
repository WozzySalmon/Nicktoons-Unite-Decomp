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

    void PreMultiply(const T2GUITransform &a_rTransform);
    void Rotate(TFLOAT a_fAngle);
    void Transform(TVector2 &a_rOutVec, const TVector2 &a_rVec) const;
    static void Multiply(T2GUITransform &a_rOut, const T2GUITransform &a_rA, const T2GUITransform &a_rB);
    void GetInverse(T2GUITransform &a_rInverse) const;

    TVector2 m_aVectors[3]; // 0x0: two matrix rows, then the translation
};

#endif

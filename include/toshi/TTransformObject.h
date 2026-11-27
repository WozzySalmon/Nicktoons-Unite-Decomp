#ifndef TOSHI_TTRANSFORMOBJECT_H
#define TOSHI_TTRANSFORMOBJECT_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"

// Toshi's transform (0x60 bytes): a matrix, or a translation, rotation and
// scale (OpenBarnyard's TTransformObject). Only what the camera and scene
// objects use. The code is in game/Unk7F2A73BC.cpp, not decompiled yet: the
// functions keep their address names, except the destructor (an empty
// destructor, which can't take an asm name).
class TTransformObject {
public:
    TTransformObject() __asm__("fn_7F2A73BC");
    ~TTransformObject();

    void GetLocalMatrixImp(TMatrix44 &a_rOutMatrix) __asm__("fn_7F2A7624");
    // Push the transform on the render context's model view matrix and
    // take it off again (OpenBarnyard's).
    void Push() __asm__("fn_7F2A77C4");
    void Pop() __asm__("fn_7F2A7988");

    // The matrix's translation in matrix mode (2), else the translation.
    const TVector3 &GetTranslation() const
    {
        if (m_eMode == 2)
            return *(const TVector3 *)&m_Matrix.m_f41;
        return m_vTranslation;
    }

    TMatrix44 m_Matrix;        // 0x0
    TINT m_eMode;              // 0x40
    TVector3 m_vTranslation;   // 0x44
    TVector3 m_vScale;         // 0x50
    TUINT8 m_aUnk5C[4];        // 0x5C
};

#endif

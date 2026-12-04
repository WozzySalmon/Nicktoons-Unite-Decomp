#ifndef TOSHI_TTRANSFORMOBJECT_H
#define TOSHI_TTRANSFORMOBJECT_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"

class TQuaternion;

// The renderer's stack of matrices (at 0x190 in TRenderInterface).
// Top and Pop are in another unit; PushNull, a template copy, is at the end
// of src/toshi/TTransformObject.cpp. The names are OpenBarnyard's.
class TMatrixStack {
public:
    TMatrixStack() : m_iTop(0) {}

    TMatrix44 &Top();
    void PushNull() __asm__("fn_7F2A79F4");
    // Pop returns the new top matrix.
    TMatrix44 *Pop();
    // The split-screen manager resets the stack and pushes a copy of a
    // matrix; its own unit defines these (fn_7F055528, fn_7F055548).
    void Unk7F055528();
    void Unk7F055548(const TMatrix44 &a_rMatrix);
    // Written in src/toshi/TRenderInterface.cpp (EndScene calls it).
    TBOOL IsEmpty();

    // Top() indexes the matrices from 0x10 with 0x40-byte elements; TScene's
    // constructor runs their empty inline constructors 20 times.
    TINT m_iTop;               // 0x0
    TUINT8 m_aUnk04[0xC];      // 0x4
    TMatrix44 m_aMatrices[20]; // 0x10
};

// Toshi's transform (0x60 bytes): a matrix, a quaternion or Euler angles
// (sharing the first 0x40 bytes), with a translation and a scale, as in
// OpenBarnyard. The code is in src/toshi/TTransformObject.cpp;
// GetLocalMatrixImp and Push don't match yet and keep their address names.
class TTransformObject {
public:
    enum {
        MODE_QUAT = 0,
        MODE_EULER = 1,
        MODE_MATRIX = 2,
    };

    TTransformObject();
    ~TTransformObject();

    TINT SetMode(TINT a_eMode);
    void SetEuler(const TVector3 &a_rcEuler);
    void SetQuat(const TQuaternion &a_rcQuat);
    void SetMatrix(const TMatrix44 &a_rcMatrix);
    void SetTranslate(const TVector3 &a_rcTranslation);
    void SetEulerOrder(TINT a_eX, TINT a_eY, TINT a_eZ);
    void GetLocalMatrixImp(TMatrix44 &a_rOutMatrix) __asm__("fn_7F2A7624");
    // Push the transform on the render context's model view matrix and
    // take it off again (OpenBarnyard's).
    void Push() __asm__("fn_7F2A77C4");
    void Pop();

    // The matrix's translation in matrix mode (2), else the translation.
    const TVector3 &GetTranslation() const
    {
        return (m_eMode == 2) ? *(const TVector3 *)&m_Matrix.m_f41 : m_vTranslation;
    }

    TMatrix44 m_Matrix;        // 0x0, also the quaternion and the Euler angles
    TINT m_eMode;              // 0x40
    TVector3 m_vTranslation;   // 0x44
    TVector3 m_vScale;         // 0x50
    TUINT8 m_aEulerOrder[3];   // 0x5C
};

#endif

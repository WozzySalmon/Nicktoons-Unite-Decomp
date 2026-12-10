#ifndef TOSHI_TCAMERAOBJECT_H
#define TOSHI_TCAMERAOBJECT_H

#include "toshi/TTransformObject.h"

// A camera (0x90 bytes; the last 0xC are unused here), as in OpenBarnyard.
// Unlike there, the setters and getters are out of line. The code is in
// src/toshi/TCameraObject.cpp.
class TCameraObject {
public:
    enum FOV_SCALING_TYPE {
        FOV_SCALING_TYPE_HORIZONTAL = 0,
        FOV_SCALING_TYPE_VERTICAL = 1
    };

    TCameraObject();
    ~TCameraObject();

    TFLOAT SetNear(TFLOAT a_fNear);
    TFLOAT SetFar(TFLOAT a_fFar);
    TFLOAT SetFOV(TFLOAT a_fFOV);
    // These two don't match yet (one register), so they keep their
    // address names.
    TFLOAT SetProjectionCentreX(TFLOAT a_fCentreX) __asm__("fn_7F2A3D7C");
    TFLOAT SetProjectionCentreY(TFLOAT a_fCentreY) __asm__("fn_7F2A3DEC");
    TFLOAT GetNear();
    TFLOAT GetFar();
    // Not in OpenBarnyard; the name is unknown.
    TINT GetScaling() __asm__("fn_7F2A3E6C");
    TFLOAT GetFOV();
    TFLOAT GetProjectionCentreX();
    TFLOAT GetProjectionCentreY();
    TTransformObject &GetTransformObject();
    void Render();

    TFLOAT m_fNear;                  // 0x0
    TFLOAT m_fFar;                   // 0x4
    TFLOAT m_fFOV;                   // 0x8
    TINT m_eScaling;                 // 0xC
    TINT m_eMode;                    // 0x10: 0 perspective, 1 orthographic
    TFLOAT m_fCentreX;               // 0x14
    TFLOAT m_fCentreY;               // 0x18
    TUINT8 m_aUnk1C[4];              // 0x1C
    TTransformObject m_TransformObject; // 0x20
    TBOOL m_bEnabled;                // 0x80
    TUINT8 m_aUnk84[0xC];            // 0x84
};

#endif

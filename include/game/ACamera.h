#ifndef GAME_ACAMERA_H
#define GAME_ACAMERA_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"

// Placeholder for the camera class (0x110 bytes). Only what this unit's code
// shows is declared: the constructor and destructor of the other unit, and
// the matrix/translation vectors its free-camera subclass reads and writes.
// The code is in the unit ending at 0x7F01FCE8.
class ACamera : public TObject {
public:
    ACamera() __asm__("fn_7F01F38C");
    virtual ~ACamera();
    static TClass ms_oClass;

    // Both keep r3 as the camera and only use the float arguments.
    void Unk7F01F600(TFLOAT a_fValue) __asm__("fn_7F01F600");
    void Unk7F01F628(TFLOAT a_fAngle, TFLOAT a_fUnk) __asm__("fn_7F01F628");

    // The effect hooks called from ANickToonsWorldState (their r3 is the
    // camera/effect object, so all take a float in f1).
    void Unk7F01D090() __asm__("fn_7F01D090");
    void Unk7F01D0EC(TINT a_iValue) __asm__("fn_7F01D0EC");
    void Unk7F01D18C(TFLOAT a_fValue) __asm__("fn_7F01D18C");
    void Unk7F01D1C4(TFLOAT a_fValue) __asm__("fn_7F01D1C4");
    void Unk7F01D1FC(TFLOAT a_fValue) __asm__("fn_7F01D1FC");
    void Unk7F01D4C0() __asm__("fn_7F01D4C0");
    void Unk7F01D4EC() __asm__("fn_7F01D4EC");
    void Unk7F01D518(TINT a_iFlag) __asm__("fn_7F01D518");
    void Unk7F01D544(TFLOAT a_fValue) __asm__("fn_7F01D544");
    void Unk7F01D98C(TFLOAT a_fValue) __asm__("fn_7F01D98C");
    void Unk7F01D934() __asm__("fn_7F01D934");
    void Unk7F01D960(TINT a_iFlag) __asm__("fn_7F01D960");

    TUINT8 m_aUnk4[0xC];   // 0x4
    TVector4 m_vUnk10;     // 0x10
    TVector4 m_vUnk20;     // 0x20
    TVector4 m_vPosition;  // 0x30
    TVector4 m_vUnk40;     // 0x40
    TUINT8 m_aUnk50[0xC0]; // 0x50..0x110
};

#endif

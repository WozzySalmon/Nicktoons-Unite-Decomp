#ifndef GAME_AFREECAMERA_H
#define GAME_AFREECAMERA_H

#include "game/ACamera.h"
#include "toshi/Defines.h"

class TUnk7F01FFD8;

// The debug free camera (0x110 bytes): no data of its own, all of it is in
// ACamera. Its .rodata has the vtable, the class name and the camera input
// constants; the code is in src/game/AFreeCamera.cpp.
class AFreeCamera : public ACamera {
    TDECLARE_CLASS();

public:
    virtual ~AFreeCamera();

    AFreeCamera();

    TBOOL Unk7F01FFD8(TUnk7F01FFD8 *a_pObj);
    void Unk7F020110(TFLOAT a_fDistance);
    void Unk7F020248(TFLOAT a_fDistance);
    void Unk7F020380(TFLOAT a_fAngle);
    void Unk7F0203A4(TFLOAT a_fAngle);

    // Stand-ins for stripped inline members; their real bodies are unknown.
    // Stripped moves along the other two axes; only their constants survive.
    void UnkStripped1(TFLOAT a_fDistance) TSTRIPPED;
    void UnkStripped2(TFLOAT a_fDistance) TSTRIPPED;
};

#endif

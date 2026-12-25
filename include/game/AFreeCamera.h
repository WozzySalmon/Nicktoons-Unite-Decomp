#ifndef GAME_AFREECAMERA_H
#define GAME_AFREECAMERA_H

#include "game/ACamera.h"
#include "toshi/Defines.h"
#include "toshi/TInputInterface.h"


// The debug free camera (0x110 bytes): no data of its own, all of it is in
// ACamera. Its .rodata has the vtable, the class name and the camera input
// constants; the code is in src/game/AFreeCamera.cpp.
class AFreeCamera : public ACamera {
    TDECLARE_CLASS();

public:
    virtual ~AFreeCamera();

    AFreeCamera();

    TBOOL HandleSticks(const TInputInterface::InputEvent *a_pEvent);
    void MoveForward(TFLOAT a_fDistance);
    void MoveRight(TFLOAT a_fDistance);
    void Turn(TFLOAT a_fAngle);
    void Tilt(TFLOAT a_fAngle);

    // Stand-ins for stripped inline members; their real bodies are unknown.
    // Stripped moves along the other two axes; only their constants survive.
    void UnkStripped1(TFLOAT a_fDistance) TSTRIPPED;
    void UnkStripped2(TFLOAT a_fDistance) TSTRIPPED;
};

#endif

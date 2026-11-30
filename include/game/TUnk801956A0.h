#ifndef GAME_TUNK801956A0_H
#define GAME_TUNK801956A0_H

#include "toshi/Defines.h"

class TInputDevice;

// The command fn_7F027BF4 gives for a device (16 bytes, returned by value):
// word 0 the controller's index (-1 unless the device is a
// TInputGCDeviceController), word 1 -1, word 2 the command (7 when there is
// no device) and word 3 the device itself.
struct TUnkCommand {
    TINT m_iUnk00;   // 0x0
    TINT m_iUnk04;   // 0x4
    TINT m_iCommand; // 0x8
    TINT m_iUnk0C;   // 0xC
};

// The input map singleton at lbl_801956A0 (its unit is game/Unk7F026E40.cpp),
// with only what the game states call.
class TUnk801956A0 {
public:
    TUnkCommand GetCommand(void *a_pInputEvent) __asm__("fn_7F027BF4");
    void Unk7F0278CC(TInputDevice *a_pDevice) __asm__("fn_7F0278CC");

    static TUnk801956A0 *ms_pSingleton __asm__("lbl_801956A0");
};

#endif

// Unit 0x7F0AF900-0x7F0AFAF8 (was game/Unk7F0AF900.cpp): AJimmySchedule
// (include/game/AJimmySchedule.h).

#include <new>
#include "game/AJimmySchedule.h"

TDEFINE_CLASS(AJimmySchedule, APlayerSchedule, 0x10000, 16);

AJimmySchedule::AJimmySchedule() {}

TBOOL AJimmySchedule::Unk7F1C0EC0(TINT a_iUnk)
{
    if (a_iUnk == 0x12)
        return APlayerSchedule::Unk7F1C0EC0(0x12);
    return APlayerSchedule::Unk7F1C0EC0(a_iUnk);
}

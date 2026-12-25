// Unit 0x7F0AF900-0x7F0AFAF8 (was game/AJimmySchedule.cpp): AJimmySchedule
// (include/game/AJimmySchedule.h).

#include <new>
#include "game/AJimmySchedule.h"

TDEFINE_CLASS(AJimmySchedule, APlayerSchedule, 0x10000, 16);

AJimmySchedule::AJimmySchedule() {}

TBOOL AJimmySchedule::StartTask(TINT a_iTask)
{
    if (a_iTask == 0x12)
        return APlayerSchedule::StartTask(0x12);
    return APlayerSchedule::StartTask(a_iTask);
}

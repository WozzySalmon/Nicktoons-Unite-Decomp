#ifndef DOLPHIN_VI_H
#define DOLPHIN_VI_H

#include "toshi/Defines.h"

// The part of Nintendo's video library the game uses (main.dol's own code).
extern "C" {
void VISetBlack(TINT a_iBlack);
void VIFlush();
void VIWaitForRetrace();
}

#endif

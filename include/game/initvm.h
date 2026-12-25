#ifndef GAME_INITVM_H
#define GAME_INITVM_H

// The game's C code that runs before its C++ code is in memory (main.dol):
// Startup/initvm.c, which brings vmtext.bin in, and the text of the disc errors.

#include "dolphin/types.h"

#ifdef __cplusplus
extern "C" {
#endif

// initvm.c. The virtual memory after the game's code is free: its address and size.
extern u8 *g_pVirtualMemory;
extern u32 g_uiVirtualMemorySize;
void InitVM(void);
void SleepMilliseconds(int iMilliseconds);

// DiscErrorText.c. A language's messages: cover open, no disc, wrong disc,
// retry and fatal error.
#define NUM_DISC_MESSAGES 5
extern const char *g_aszDiscMessages[][NUM_DISC_MESSAGES];
void InitDiscErrorFont(void);
void InitDiscErrorText(void);
int DrawDiscErrorText(int iX, int iY, const char *szText);

#ifdef __cplusplus
}
#endif

#endif

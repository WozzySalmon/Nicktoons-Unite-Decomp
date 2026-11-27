// Unit 0x7F2A1950-0x7F2A1A50: the GameCube's start-up (GCInit): it sets up
// the OS heap in the arena and gives a library its memory functions. Not in
// the other Toshi games; the names are unknown.

#include <new>
#include "toshi/TMemory.h"

// The Nintendo SDK functions used here (main.dol's .text).
extern "C" {
void fn_800163A8(const TCHAR *a_szFormat, ...);                    // OSReport
TUINT fn_800153F4();                                               // OSGetArenaHi
TUINT fn_800153FC();                                               // OSGetArenaLo
void fn_8001540C(TUINT a_uiArenaLo);                               // OSSetArenaLo
TUINT fn_80014FB8(TUINT a_uiArenaStart, TUINT a_uiArenaEnd, TINT a_iMaxHeaps); // OSInitAlloc
TINT fn_80015028(TUINT a_uiStart, TUINT a_uiEnd);                  // OSCreateHeap
TINT fn_80014FA8(TINT a_iHeap);                                    // OSSetCurrentHeap
void fn_80026D18();
void fn_80031BF0();
}

// A library's memory functions (not in a game unit).
extern void *(*lbl_801968A0)(TUINT a_uiSize);
extern void (*lbl_801968A4)(void *a_pMem);

// Makes one OS heap of the whole arena and makes it the current heap.
void fn_7F2A1950() __asm__("fn_7F2A1950");
void fn_7F2A1950()
{
    fn_800153FC();
    fn_800153F4();
    TUINT uiArenaLo = fn_800153FC();
    TUINT uiArenaHi = fn_800153F4();
    uiArenaLo = fn_80014FB8(uiArenaLo, uiArenaHi, 1);
    fn_8001540C(uiArenaLo);
    uiArenaLo = (uiArenaLo + 0x1F) & ~0x1F;
    uiArenaHi = uiArenaHi & ~0x1F;
    fn_80014FA8(fn_80015028(uiArenaLo, uiArenaHi));
    fn_8001540C(uiArenaHi);
}

void *fn_7F2A19C4(TUINT a_uiSize) __asm__("fn_7F2A19C4");
void *fn_7F2A19C4(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

void fn_7F2A19F0() __asm__("fn_7F2A19F0");
void fn_7F2A19F0()
{
    fn_800163A8("\nGCInit...\n====================\n");
    fn_80026D18();
    fn_80031BF0();
    fn_7F2A1950();
    lbl_801968A0 = fn_7F2A19C4;
    lbl_801968A4 = TFree;
    fn_800163A8("\nGCInit Done...\n====================\n");
}

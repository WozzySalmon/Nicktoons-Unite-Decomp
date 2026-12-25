// Unit 0x7F2A1950-0x7F2A1A50: the GameCube's start-up (GCInit): it sets up
// the OS heap in the arena and gives a library its memory functions. Not in
// the other Toshi games; the names are unknown.

#include <new>
#include "toshi/TMemory.h"
#include "dolphin/card.h"
#include "dolphin/os.h"

// The Nintendo SDK functions used here (main.dol's .text).
extern "C" {
void PADInit();
}

// A library's memory functions (not in a game unit).
extern void *(*g_pfnLibraryAlloc)(TUINT a_uiSize);
extern void (*g_pfnLibraryFree)(void *a_pMem);

// Makes one OS heap of the whole arena and makes it the current heap.
void GCInitHeap();
void GCInitHeap()
{
    OSGetArenaLo();
    OSGetArenaHi();
    TUINT uiArenaLo = OSGetArenaLo();
    TUINT uiArenaHi = OSGetArenaHi();
    uiArenaLo = OSInitAlloc(uiArenaLo, uiArenaHi, 1);
    OSSetArenaLo(uiArenaLo);
    uiArenaLo = (uiArenaLo + 0x1F) & ~0x1F;
    uiArenaHi = uiArenaHi & ~0x1F;
    OSSetCurrentHeap(OSCreateHeap(uiArenaLo, uiArenaHi));
    OSSetArenaLo(uiArenaHi);
}

void *GCAlloc(TUINT a_uiSize);
void *GCAlloc(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

// main passes its arguments; nothing here reads them.
void GCInit(TINT argc, TCHAR **argv);
void GCInit(TINT /*argc*/, TCHAR ** /*argv*/)
{
    OSReport("\nGCInit...\n====================\n");
    PADInit();
    CARDInit();
    GCInitHeap();
    g_pfnLibraryAlloc = GCAlloc;
    g_pfnLibraryFree = TFree;
    OSReport("\nGCInit Done...\n====================\n");
}

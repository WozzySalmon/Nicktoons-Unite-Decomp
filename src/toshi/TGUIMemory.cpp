// Unit 0x7F265318-0x7F26546C (was game/Unk7F265318.cpp): TGUI's memory, as
// in OpenJPOG's TGUIMemory.cpp (TGUISetUseMemoryPile was left out by the
// linker). The file has no <new>: its .rodata is empty.

#include "toshi/TGUIMemory.h"
#include "toshi/TMemory.h"

TBOOL TGUIMemory::ms_bAllocUsePile = TTRUE;
TPile TGUIMemory::ms_oMemoryPile = TPile(0x8000, 0x100000, 0);

void *TGUINew(TUINT a_uiSize)
{
    if (TGUIMemory::ms_bAllocUsePile)
        return TGUIMemory::ms_oMemoryPile.RawAlloc(a_uiSize, 4);
    return TMalloc(a_uiSize);
}

void TGUIDelete(void *a_pMemory)
{
    if (!TGUIMemory::ms_oMemoryPile.RawIsInside(a_pMemory))
        TFree(a_pMemory);
}

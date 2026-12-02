#ifndef TOSHI_TGUIMEMORY_H
#define TOSHI_TGUIMEMORY_H

#include "toshi/TPile.h"

// TGUI's memory (OpenJPOG's TGUIMemory): the GUI's objects come from a pile
// while ms_bAllocUsePile is set, and from the heap otherwise. The code is in
// src/toshi/TGUIMemory.cpp. The GUI classes' operator new and delete call
// TGUINew and TGUIDelete.
class TGUIMemory {
public:
    static TBOOL ms_bAllocUsePile;
    static TPile ms_oMemoryPile;
};

void *TGUINew(TUINT a_uiSize);
void TGUIDelete(void *a_pMemory);

#endif

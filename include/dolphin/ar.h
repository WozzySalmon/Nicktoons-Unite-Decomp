#ifndef DOLPHIN_AR_H
#define DOLPHIN_AR_H

#include "toshi/Defines.h"

// Nintendo's allocator for the audio memory (main.dol's own code): blocks are
// freed in the reverse order. Addresses in audio memory are plain numbers.
extern "C" {
TINT ARAlloc(TUINT a_uiSize);
TINT ARFree(TUINT *a_puiLength);
}

#endif

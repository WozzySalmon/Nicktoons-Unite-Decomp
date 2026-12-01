#ifndef GAME_AGAMELOADER_H
#define GAME_AGAMELOADER_H

#include "toshi/TObject.h"

// AGameLoader (game/AGameLoader.cpp, only its registration written). Its
// unit has two empty static functions right after its InitialiseClass and
// DeinitialiseClass; the main menu calls them when it starts and ends.
// The layout is not known yet.
class AGameLoader {
    TDECLARE_CLASS();

public:
    static void Unk7F00FCF4() __asm__("fn_7F00FCF4");
    static void Unk7F00FCF8() __asm__("fn_7F00FCF8");
};

#endif

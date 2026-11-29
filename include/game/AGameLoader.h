#ifndef GAME_AGAMELOADER_H
#define GAME_AGAMELOADER_H

// AGameLoader (game/Unk7F009F24.cpp, not decompiled yet). Its unit has two
// empty static functions right after its InitialiseClass and
// DeinitialiseClass; the main menu calls them when it starts and ends.
// Only these two are declared.
class AGameLoader {
public:
    static void Unk7F00FCF4() __asm__("fn_7F00FCF4");
    static void Unk7F00FCF8() __asm__("fn_7F00FCF8");
};

#endif

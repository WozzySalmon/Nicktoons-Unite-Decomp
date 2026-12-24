#ifndef GAME_AGAMELOADER_H
#define GAME_AGAMELOADER_H

#include "toshi/TObject.h"

// AGameLoader (game/AGameLoader.cpp): static functions that move the game
// between the front end and the levels. The class itself holds nothing
// but its TObject.
class AGameLoader : public TObject {
    TDECLARE_CLASS();

public:
    // Empty; the main menu calls them when it starts and ends.
    static void Unk7F00FCF4();
    static void Unk7F00FCF8();
    // Starts the front end's opening movie.
    static void StartFrontEnd();
    // Loads the level a_pLevel (GetLevelEntry's result) behind the loading
    // screen.
    static void LoadLevel(const void *a_pLevel);
    // Set up and clear the level's object lists.
    static void CreateLevelPools();
    static void DestroyLevelPools();
    // Waits for the loaders, frees the level, then starts a_iLevel: 0x12 is
    // the main menu, 0x11 and 4 play a movie first. With a_bUnk set, the
    // save data marks the game finished and the movie before 0x12 plays.
    static void EndLevel(TINT a_iLevel, TBOOL a_bUnk);
};

#endif

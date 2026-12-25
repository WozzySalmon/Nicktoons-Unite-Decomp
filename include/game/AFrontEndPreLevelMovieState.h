#ifndef GAME_AFRONTENDPRELEVELMOVIESTATE_H
#define GAME_AFRONTENDPRELEVELMOVIESTATE_H

#include "game/AFrontEndState.h"

class APlasmaBackground;

// Plays the movies before a level (0x70 bytes), then loads the level (or,
// after the last one, opens the main menu). With a_bAskFirst, a dialog
// over a plasma background asks first: answer 0 opens the save state,
// answer 1 plays the movies. Command 7 skips a movie. The new functions
// keep their addresses' names. The code is in
// src/game/AFrontEndPreLevelMovieState.cpp.
class AFrontEndPreLevelMovieState : public AFrontEndState {
    TDECLARE_CLASS();

public:
    AFrontEndPreLevelMovieState(TBOOL a_bAskFirst = TFALSE);
    virtual ~AFrontEndPreLevelMovieState();

    // Picks the movies of level a_iLevel (one of four levels have movies).
    void SetLevel(TINT a_iLevel);
    TBOOL HasMoreMovies();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    void PlayMovie(TINT a_iIndex);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void OnRemoval();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent);
    // New in this class (AFrontEndMovieState has its own); does nothing.
    virtual void Unk26();

    struct LevelMovies {
        const TCHAR **m_apszMovies;
        TINT m_iNumMovies;
    };

    // The levels that have movies before them, and their movies. Class
    // members (or other names with external linkage): GCC writes a static
    // const of the file at the end of its .rodata, and these come first.
    static const TINT ms_aiLevels[4] __asm__("_27AFrontEndPreLevelMovieState.ms_aiLevels");
    static const LevelMovies ms_aLevelMovies[4] __asm__("_27AFrontEndPreLevelMovieState.ms_aLevelMovies");

    TINT m_iLevel;                 // 0x58: index in the level table, -1 none
    TINT m_iMovie;                 // 0x5C: the next movie
    TBOOL m_bSkip;                 // 0x60
    TBOOL m_bAskFirst;             // 0x64
    TINT m_iAnswer;                // 0x68: written by the dialog
    APlasmaBackground *m_pBackground;   // 0x6C
};

inline void AFrontEndPreLevelMovieState::Unk26() {}

#endif

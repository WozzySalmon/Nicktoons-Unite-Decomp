#ifndef GAME_APLANKTONWALKBAR_H
#define GAME_APLANKTONWALKBAR_H

#include "game/ALetterBoxHudElement.h"

// "Plankton" (the string in this unit): the walk-bar derived class whose
// constructor is APlanktonWalkBar::APlanktonWalkBar. It changes only its destructor.
class APlanktonWalkBar : public AWalkBarHudElement {
public:
    APlanktonWalkBar(void *a_pTrackedCharacter);
    virtual ~APlanktonWalkBar();
};

#endif

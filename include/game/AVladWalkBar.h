#ifndef GAME_AVLADWALKBAR_H
#define GAME_AVLADWALKBAR_H

#include "game/ALetterBoxHudElement.h"

// "Vlad": the walk-bar derived class built by AVladWalkBar::AVladWalkBar.
class AVladWalkBar : public AWalkBarHudElement {
public:
    AVladWalkBar(void *a_pTrackedCharacter);
    virtual ~AVladWalkBar();
};

#endif

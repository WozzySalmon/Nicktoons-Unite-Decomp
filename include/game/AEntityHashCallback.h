#ifndef GAME_AENTITYHASHCALLBACK_H
#define GAME_AENTITYHASHCALLBACK_H

// The filter AEntityHash's searches call for each candidate. Its vtable
// ({0, 0, 0, __pure_virtual, 0, 0}) is written only by game/AEntityHash.cpp
// (#pragma implementation), after AExcludeEntityCallback's, though no code stores it.
#pragma interface

#include "toshi/Defines.h"

class ANTWorldEntity;

class AEntityHashCallback {
public:
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity) = 0;
};

#endif

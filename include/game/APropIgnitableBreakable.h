#ifndef GAME_APROPIGNITABLEBREAKABLE_H
#define GAME_APROPIGNITABLEBREAKABLE_H

#include "toshi/TObject.h"

// Its own unit is still the original's code. Only the class object is needed
// here: AProjectileFlareFalling tests search results against it with IsA.
class APropIgnitableBreakable {
public:
    static TClass ms_oClass;
};

#endif

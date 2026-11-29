#ifndef GAME_APROPINTERACTABLE_H
#define GAME_APROPINTERACTABLE_H

#include "toshi/TObject.h"

// Its own unit is still the original's code. Only the class object is needed
// here: AProjectileFlareFalling tests search results against it with IsA.
class APropInteractable {
public:
    static TClass ms_oClass;
};

#endif

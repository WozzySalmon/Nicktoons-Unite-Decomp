#ifndef TOSHI_TMANAGEDPTR_H
#define TOSHI_TMANAGEDPTR_H

#include "toshi/TClass.h"

// Only its TClass is left: nothing in the game uses the class (OpenBarnyard's
// T2ManagedPtr, "previously known as TManagedPtr").
class TManagedPtr {
public:
    static TClass ms_oClass;
};

#endif

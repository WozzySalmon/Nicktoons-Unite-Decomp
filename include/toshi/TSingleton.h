#ifndef TOSHI_TSINGLETON_H
#define TOSHI_TSINGLETON_H

#include "toshi/Defines.h"

// Toshi's singleton base (as in OpenBarnyard): an empty class whose
// constructor stores the object in ms_pSingleton and whose destructor clears
// it. As a second base class it still takes 4 bytes in the object.
// ms_pSingleton is a template's static member: with -frepo it is defined in the
// .sdata of one unit only (for ARandom, its own unit).
template <class T>
class TSingleton {
public:
    TSingleton() { ms_pSingleton = static_cast<T *>(this); }
    ~TSingleton() { ms_pSingleton = TNULL; }

    static T *GetSingleton() { return ms_pSingleton; }
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }

    static T *ms_pSingleton;
};

template <class T>
T *TSingleton<T>::ms_pSingleton = TNULL;

#endif

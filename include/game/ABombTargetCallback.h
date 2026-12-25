#ifndef GAME_ABOMBTARGETCALLBACK_H
#define GAME_ABOMBTARGETCALLBACK_H

#include "game/AEntityHash.h"

class APropBomb;

// The one-slot callback the bomb passes to the entity search in
// AEntityHash::ms_pSingleton (its vtable is _vt.19ABombTargetCallback; the slot is
// ABombTargetCallback::Accept, so the class and the function are named after it). GCC writes the
// inline function after this unit's static initialiser.
class ABombTargetCallback : public AEntityHashCallback {
public:
    ABombTargetCallback(APropBomb *a_pBomb) { m_pBomb = a_pBomb; }

    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    APropBomb *m_pBomb; // 0x4
};

#endif

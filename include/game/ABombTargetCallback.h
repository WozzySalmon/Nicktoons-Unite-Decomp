#ifndef GAME_ABOMBTARGETCALLBACK_H
#define GAME_ABOMBTARGETCALLBACK_H

#include "game/AEntityHash.h"

class APropBomb;

// The one-slot callback the bomb passes to the entity search in
// lbl_801959A0 (its vtable is lbl_800746D8; the slot is fn_7F127678, so
// the class and the function are named after it). GCC writes the inline
// function after this unit's static initialiser.
class ABombTargetCallback : public AEntityHashCallback {
public:
    ABombTargetCallback(APropBomb *a_pBomb) { m_pBomb = a_pBomb; }

    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    APropBomb *m_pBomb; // 0x4
};

#endif

#ifndef GAME_TUNK8008BBF0_H
#define GAME_TUNK8008BBF0_H

#include "game/ANTWorldEntity.h"
#include "game/AEntityHash.h"

// The entity-search callback AProjectileFreezeRayCharged passes to
// AEntityHash::FindInRadius. Its vtable is the table at 0x8008BBF0, with one
// slot; the function is emitted inline after this unit's static initialiser.
class TUnk8008BBF0 : public AEntityHashCallback {
public:
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
};

inline TBOOL TUnk8008BBF0::Accept(ANTWorldEntity *a_pEntity)
{
    return (TBOOL)a_pEntity->CanBeFrozen();
}

#endif

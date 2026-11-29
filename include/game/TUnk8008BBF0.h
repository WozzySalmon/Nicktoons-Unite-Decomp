#ifndef GAME_TUNK8008BBF0_H
#define GAME_TUNK8008BBF0_H

#include "game/ANTWorldEntity.h"
#include "game/TUnk801959A0.h"

// The entity-search callback AProjectileFreezeRayCharged passes to
// TUnk801959A0::Unk7F075B94. Its vtable is the table at 0x8008BBF0, with one
// slot; the function is emitted inline after this unit's static initialiser.
class TUnk8008BBF0 : public TUnk801959A0Callback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
};

inline TBOOL TUnk8008BBF0::Unk1(ANTWorldEntity *a_pEntity)
{
    return (TBOOL)a_pEntity->Unk7F08470C();
}

#endif

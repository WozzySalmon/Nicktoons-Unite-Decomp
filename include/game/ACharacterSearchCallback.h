#ifndef GAME_ACHARACTERSEARCHCALLBACK_H
#define GAME_ACHARACTERSEARCHCALLBACK_H

#include "game/AEntityHash.h"

class ANTWorldEntity;

// The callback used by the enemy search in UpdateEnvironment. Its vtable
// (lbl_80097798) has one slot: AEntityHashCallback::Accept, overridden by the
// function at 0x7F1B9D48. The search stores the owner at 0x4.
class ACharacterSearchCallback : public AEntityHashCallback {
public:
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    ANTWorldEntity *m_pOwner; // 0x4: the owner
};

#endif

#ifndef GAME_TUNK7F1B8028CALLBACK_H
#define GAME_TUNK7F1B8028CALLBACK_H

#include "game/AEntityHash.h"

class ANTWorldEntity;

// The callback used by the enemy search in UpdateEnvironment. Its vtable
// (lbl_80097798) has one slot: AEntityHashCallback::Accept, overridden by the
// function at 0x7F1B9D48. The search stores the owner at 0x4.
class TUnk7F1B8028Callback : public AEntityHashCallback {
public:
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);
    void *m_pUnk04; // 0x4: the owner
};

#endif

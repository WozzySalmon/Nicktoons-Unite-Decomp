#ifndef GAME_TUNK80053D10_H
#define GAME_TUNK80053D10_H

#include "game/ANTWorldEntity.h"
#include "game/TUnk801959A0.h"

// The entity-search callback AVladBehaviour's slot 67 passes to
// TUnk801959A0::Unk7F075B94. Its vtable is the table at 0x80053D10; the one
// virtual function skips the callback's entity (fn_7F076068 returns 0 for
// it and 1 for the others). The function is defined in another unit, so the
// vtable is emitted there.
class TUnk80053D10 : public TUnk801959A0Callback {
public:
    TUnk80053D10(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity) __asm__("fn_7F076068");

    ANTWorldEntity *m_pEntity; // 0x4
};

#endif

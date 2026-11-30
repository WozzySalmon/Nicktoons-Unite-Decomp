#ifndef GAME_TUNK7F076068_H
#define GAME_TUNK7F076068_H

#include "game/ANTWorldEntity.h"
#include "game/AEntityHash.h"

// The entity-search callback whose vtable is lbl_80053D10 and whose virtual
// function is fn_7F076068: it rejects the entity whose pointer the callback
// keeps at +4. Its unit, game/Unk7F075134.cpp, is still the original's code.
class TUnk7F076068 : public AEntityHashCallback {
public:
    // Inline; GCC writes it out of line here (the vtable is emitted in this
    // unit) and the original linker removed that unused copy.
    TSTRIPPED TUnk7F076068(ANTWorldEntity *a_pEntity);
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity; // 0x4
};

inline TUnk7F076068::TUnk7F076068(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}

#endif

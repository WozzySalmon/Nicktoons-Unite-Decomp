#ifndef GAME_TUNK7F076068_H
#define GAME_TUNK7F076068_H

#pragma interface

#include "game/AEntityHashCallback.h"

class ANTWorldEntity;

// The entity-search callback that rejects the entity whose pointer it keeps at
// +4. Its vtable and its virtual function are written only by
// game/AEntityHash.cpp (#pragma implementation), which includes this header
// before AEntityHash.h so the vtable comes after AEntityHash's.
class TUnk7F076068 : public AEntityHashCallback {
public:
    // Inline; GCC writes it out of line here (the vtable is emitted in this
    // unit) and the original linker removed that unused copy.
    TSTRIPPED TUnk7F076068(ANTWorldEntity *a_pEntity);
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity; // 0x4
};

inline TUnk7F076068::TUnk7F076068(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}
inline TBOOL TUnk7F076068::Accept(ANTWorldEntity *a_pEntity) { return m_pEntity != a_pEntity; }

#endif

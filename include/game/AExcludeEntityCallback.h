#ifndef GAME_AEXCLUDEENTITYCALLBACK_H
#define GAME_AEXCLUDEENTITYCALLBACK_H

#pragma interface

#include "game/AEntityHashCallback.h"

class ANTWorldEntity;

// The entity-search callback that rejects the entity whose pointer it keeps at
// +4. Its vtable and its virtual function are written only by
// game/AEntityHash.cpp (#pragma implementation), which includes this header
// before AEntityHash.h so the vtable comes after AEntityHash's.
class AExcludeEntityCallback : public AEntityHashCallback {
public:
    // Inline; GCC writes it out of line here (the vtable is emitted in this
    // unit) and the original linker removed that unused copy.
    TSTRIPPED AExcludeEntityCallback(ANTWorldEntity *a_pEntity);
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity; // 0x4
};

inline AExcludeEntityCallback::AExcludeEntityCallback(ANTWorldEntity *a_pEntity) : m_pEntity(a_pEntity) {}
inline TBOOL AExcludeEntityCallback::Accept(ANTWorldEntity *a_pEntity) { return m_pEntity != a_pEntity; }

#endif

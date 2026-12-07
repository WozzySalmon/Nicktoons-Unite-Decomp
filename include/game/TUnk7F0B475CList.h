#ifndef GAME_TUNK7F0B475CLIST_H
#define GAME_TUNK7F0B475CLIST_H

#include "game/ANTWorldEntity.h"
#include "toshi/Defines.h"

// The small container APlayerSchedule builds while choosing a see-saw
// partner: a count followed by at most four entity pointers. Its three
// functions are in src/game/APlayerSchedule.cpp.
class TUnk7F0B475CList {
public:
    void AddImpl(ANTWorldEntity **a_ppEntity);
    // Adds a_rpEntity; an APlayerEntity * passed here becomes a temporary
    // ANTWorldEntity * (APlayerSchedule::Unk7F0B4350).
    void Add(ANTWorldEntity *const &a_rpEntity) { AddImpl(const_cast<ANTWorldEntity **>(&a_rpEntity)); }
    TINT Count() const;
    ANTWorldEntity **Get(TINT a_iIndex);

    TINT m_iCount;                    // 0x0: starts at -1
    ANTWorldEntity *m_apEntities[4];  // 0x4..0x13
};

#endif

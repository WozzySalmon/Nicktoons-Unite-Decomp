#ifndef GAME_AENTITYRESULTLIST_H
#define GAME_AENTITYRESULTLIST_H

#include "toshi/Defines.h"

class ANTWorldEntity;

// The growable array of search results built on the stack by ADoodleLure::LureNearby:
// a used count, a capacity and the items.
class AEntityResultList {
public:
    TINT m_iUnk00;             // 0
    TINT m_iUsed;              // 4
    TINT m_iCapacity;          // 8
    ANTWorldEntity **m_apItems; // 0xC

    AEntityResultList() : m_iUsed(0), m_iCapacity(0), m_apItems(TNULL) {}
};

#endif

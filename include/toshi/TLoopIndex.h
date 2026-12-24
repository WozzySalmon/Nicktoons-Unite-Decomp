#ifndef TOSHI_TLOOPINDEX_H
#define TOSHI_TLOOPINDEX_H

#include "toshi/Defines.h"

// A loop counter held in an object. The class and its name are a guess: in the
// two loops that use it, GCC didn't treat the original's counter as a plain
// variable. ATerrainInterface's model names are indexed with a multiply on
// every pass (a plain counter gives a stepped offset), and in
// APropInteractable's debris loop the extra copies of the counter decide which
// constants are moved out of the loop. Passing the counter to an inline
// function by reference would do the same.
class TLoopIndex {
public:
    TLoopIndex(TINT a_iIndex) : m_iIndex(a_iIndex) {}

    TINT Index() const { return m_iIndex; }
    void operator++(int) { m_iIndex++; }

    TINT m_iIndex; // 0x0
};

#endif

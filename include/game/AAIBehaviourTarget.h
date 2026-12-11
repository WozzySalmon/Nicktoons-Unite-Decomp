#ifndef GAME_AAIBEHAVIOURTARGET_H
#define GAME_AAIBEHAVIOURTARGET_H

#include "game/AAIBehaviour.h"
#include "game/TUnk7F0AEBDCNode.h"

// AAIBehaviour::IsUnkC4AtZero, kept out of AAIBehaviour.h: as a stripped
// inline it leaves a 0.0f in the .rodata of every unit that defines it.
inline TBOOL AAIBehaviour::IsUnkC4AtZero() const
{
    TBOOL bResult = TFALSE;
    if (m_pUnkC4 != TNULL)
        bResult = m_pUnkC4->m_fUnk0C == 0.0f;
    return bResult;
}

#endif

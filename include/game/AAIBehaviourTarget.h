#ifndef GAME_AAIBEHAVIOURTARGET_H
#define GAME_AAIBEHAVIOURTARGET_H

#include "game/AAIBehaviour.h"
#include "game/AAIEnemyNode.h"

// AAIBehaviour::CanSeeSelectedEnemy, kept out of AAIBehaviour.h: as a stripped
// inline it leaves a 0.0f in the .rodata of every unit that defines it.
inline TBOOL AAIBehaviour::CanSeeSelectedEnemy() const
{
    TBOOL bResult = TFALSE;
    if (m_pSelectedEnemy != TNULL)
        bResult = m_pSelectedEnemy->m_fTimeSinceSeen == 0.0f;
    return bResult;
}

#endif

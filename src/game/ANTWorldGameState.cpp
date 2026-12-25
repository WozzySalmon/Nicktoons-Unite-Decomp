// Unit 0x7F06F404-0x7F06F61C: ANTWorldGameState (include/game/ANTWorldGameState.h).

#include "game/ANTWorldGameState.h"

#include <new> // placement new in the class's create function
#include "game/ALevelWorld.h"

TDEFINE_CLASS(ANTWorldGameState, ANTGameState, 0x10000, 4);

ANTWorldGameState::ANTWorldGameState()
{
    m_pLevelWorld = TNULL;
}

ANTWorldGameState::~ANTWorldGameState()
{
    delete m_pLevelWorld;
    m_pLevelWorld = TNULL;
}

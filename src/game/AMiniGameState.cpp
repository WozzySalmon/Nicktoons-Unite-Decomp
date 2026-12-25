// Unit 0x7F200984-0x7F200B7C (was game/AMiniGameState.cpp): AMiniGameState
// (include/game/AMiniGameState.h).

#include <new>
#include "game/AMiniGameState.h"

TDEFINE_CLASS_NORUNTIME(AMiniGameState, ANTGameState, 0, 1);

AMiniGameState::AMiniGameState()
{
    m_bRunning = TTRUE;
}

AMiniGameState::~AMiniGameState()
{
}

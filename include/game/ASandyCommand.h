#ifndef GAME_ASANDYCOMMAND_H
#define GAME_ASANDYCOMMAND_H

#include "toshi/Defines.h"

class ANTWorldEntity;

// The message passed to ASandy's slot 43: a command word and a target entity.
class ASandyCommand {
public:
    TINT m_iCommand;        // 0x00
    ANTWorldEntity *m_pTarget; // 0x04
};

#endif

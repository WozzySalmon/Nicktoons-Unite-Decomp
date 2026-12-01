#ifndef GAME_TUNK7F0A95CC_H
#define GAME_TUNK7F0A95CC_H

#include "toshi/Defines.h"

class ANTWorldEntity;

// The message passed to ASandy's slot 43: a command word and a target entity.
class TUnk7F0A95CC {
public:
    TINT m_iCommand;        // 0x00
    ANTWorldEntity *m_pTarget; // 0x04
};

#endif

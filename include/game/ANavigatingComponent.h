#ifndef GAME_ANAVIGATINGCOMPONENT_H
#define GAME_ANAVIGATINGCOMPONENT_H

#include "game/ANTEntityComponent.h"

// An entity component with no data or virtual functions of its own (its
// TClass gives the size as 0x18, the same as ANTEntityComponent).
class ANavigatingComponent : public ANTEntityComponent {
    TDECLARE_CLASS();
};

#endif

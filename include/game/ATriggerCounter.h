#ifndef GAME_ATRIGGERCOUNTER_H
#define GAME_ATRIGGERCOUNTER_H

#include "toshi/TClass.h"
#include "game/ANTWorldEntity.h"

// Placeholder for ATriggerCounter, whose own unit (game/Unk7F155BD0.cpp) is
// still the original's code. Only the TClass object another unit compares
// against, the function that ends the counter, and the base used for the
// pointers stored in AActorTokenMiniGame are declared here; its own layout
// is not redefined.
class ATriggerCounter : public ANTWorldEntity {
public:
    void Unk7F156338(TINT a_iUnk) __asm__("fn_7F156338");

    static TClass ms_oClass;
};

#endif

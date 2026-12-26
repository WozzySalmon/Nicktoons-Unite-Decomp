#ifndef GAME_AJIMMYSHIELDIMPACT_H
#define GAME_AJIMMYSHIELDIMPACT_H

#include "game/AShieldEffect.h"

// Jimmy's shield-impact effect (0x40 bytes), one of the three allocated by
// AShieldJimmy's constructor. Its vtable is _vt.18AJimmyShieldImpact. The eight bytes
// after the base make it the size the constructor's operator new allocates.
class AJimmyShieldImpact : public AShieldEffect {
public:
    AJimmyShieldImpact();
    virtual ~AJimmyShieldImpact(); // slot 0

};

#endif

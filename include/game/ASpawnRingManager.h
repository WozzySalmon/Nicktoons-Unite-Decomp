#ifndef GAME_ASPAWNRINGMANAGER_H
#define GAME_ASPAWNRINGMANAGER_H

#include "game/ASpawnRingEffect.h"
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"

// A 0x5F8-byte manager of ten small actors, a TSingleton (pointer at
// g_pSpawnRingManager): the data ends at 0x5F4, where GCC puts the vtable pointer
// for the virtual destructor.
class ASpawnRingManager : public TSingleton<ASpawnRingManager> {
public:
    ASpawnRingManager();
    virtual ~ASpawnRingManager();
    ASpawnRingEffect *Spawn(void *a_pPlayer);
    void Update(TFLOAT a_fDeltaTime);
    void ReleaseAll();

    // 0x0: the empty TSingleton base still takes 4 bytes
    ASpawnRingEffect m_aEffects[10]; // 0x4..0x5F3
};

#endif

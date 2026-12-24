#ifndef GAME_TUNK7F1FE320_H
#define GAME_TUNK7F1FE320_H

#include "game/ASpawnRingEffect.h"
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"

// A 0x5F8-byte manager of ten small actors, a TSingleton (pointer at
// lbl_80195DA8): the data ends at 0x5F4, where GCC puts the vtable pointer
// for the virtual destructor.
class TUnk7F1FE320 : public TSingleton<TUnk7F1FE320> {
public:
    TUnk7F1FE320();
    virtual ~TUnk7F1FE320();
    ASpawnRingEffect *Spawn(void *a_pPlayer);
    void Update(TFLOAT a_fUnk);
    void ReleaseAll();

    // 0x0: the empty TSingleton base still takes 4 bytes
    ASpawnRingEffect m_aRat[10]; // 0x4..0x5F3
};

#endif

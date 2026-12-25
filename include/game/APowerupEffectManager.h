#ifndef GAME_APOWERUPEFFECTMANAGER_H
#define GAME_APOWERUPEFFECTMANAGER_H

#include "game/APowerupEffect.h"
#include "toshi/TSingleton.h"

// The game's special-effect manager (0x1214 bytes). It owns 16 effect slots
// at 0x10; the virtual destructor introduced here puts the vptr at 0x1210.
// Its vtable (one destructor slot) belongs to the earlier source file of
// this unit. It is a TSingleton (pointer at APowerupEffectManager::ms_pSingleton). All names are
// addresses: this class has no TClass and no name in a Toshi decompilation.
class APowerupEffectManager : public TSingleton<APowerupEffectManager> {
public:
    APowerupEffectManager();
    virtual ~APowerupEffectManager();

    APowerupEffect *StartEffect(TINT a_iType, void *a_pUnk);
    void Update(TFLOAT a_fDeltaTime);
    void StopAll();

    // 0x0: the empty TSingleton base still takes 4 bytes

    // An inline helper: this unit has the class's vtable, so GCC writes it
    // out of line too, and the original linker dropped that unused copy.
    APowerupEffect *Slot(TINT a_iIndex) TSTRIPPED;

    // 0x10 (0x1220 bytes in all: the slots are 16-byte aligned)
    APowerupEffect m_aSlot[16] __attribute__((aligned(16)));
};

inline APowerupEffect *APowerupEffectManager::Slot(TINT a_iIndex)
{
    return &m_aSlot[a_iIndex];
}

#endif

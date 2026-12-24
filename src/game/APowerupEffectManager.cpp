// Unit 0x7F1F9CB0-0x7F1F9EC8 (split off game/ACrystal.cpp): the
// special-effect manager (APowerupEffectManager, include/game/APowerupEffectManager.h). It
// keeps 16 effect slots and forwards allocation, time and reset to them.
// Its .rodata is "bad_alloc" and the manager's vtable.

#include <new>
#include "toshi/TMemory.h"
#include "game/APowerupEffectManager.h"

APowerupEffectManager::APowerupEffectManager()
{
    StopAll();
}

APowerupEffect *APowerupEffectManager::StartEffect(TINT a_iType, void *a_pUnk)
{
    APowerupEffect *pSlot = TNULL;
    for (TINT i = 0; i < 16; i++) {
        if ((m_aSlot + i)->m_uiUnk10 == 0) {
            pSlot = m_aSlot + i;
            break;
        }
    }
    if (pSlot != TNULL) {
        pSlot->Start(a_iType, a_pUnk);
        return pSlot;
    }
    return TNULL;
}

void APowerupEffectManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 16; i++) {
        APowerupEffect *pSlot = Slot(i);
        if (pSlot->m_uiUnk10 != 0)
            pSlot->Update(a_fDeltaTime);
    }
}

void APowerupEffectManager::StopAll()
{
    for (TINT i = 0; i < 16; i++) {
        APowerupEffect *pSlot = Slot(i);
        if (pSlot->m_uiUnk10 != 0)
            pSlot->Stop();
    }
}

APowerupEffectManager::~APowerupEffectManager()
{
}

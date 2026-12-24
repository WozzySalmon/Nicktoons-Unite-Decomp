// Unit 0x7F1F9CB0-0x7F1F9EC8 (split off game/ACrystal.cpp): the
// special-effect manager (TUnk7F1F9CB0, include/game/TUnk7F1F9CB0.h). It
// keeps 16 effect slots and forwards allocation, time and reset to them.
// Its .rodata is "bad_alloc" and the manager's vtable.

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F1F9CB0.h"

TUnk7F1F9CB0::TUnk7F1F9CB0()
{
    StopAll();
}

TUnk7F1F8870 *TUnk7F1F9CB0::StartEffect(TINT a_iType, void *a_pUnk)
{
    TUnk7F1F8870 *pSlot = TNULL;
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

void TUnk7F1F9CB0::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 16; i++) {
        TUnk7F1F8870 *pSlot = Slot(i);
        if (pSlot->m_uiUnk10 != 0)
            pSlot->Update(a_fDeltaTime);
    }
}

void TUnk7F1F9CB0::StopAll()
{
    for (TINT i = 0; i < 16; i++) {
        TUnk7F1F8870 *pSlot = Slot(i);
        if (pSlot->m_uiUnk10 != 0)
            pSlot->Stop();
    }
}

TUnk7F1F9CB0::~TUnk7F1F9CB0()
{
}

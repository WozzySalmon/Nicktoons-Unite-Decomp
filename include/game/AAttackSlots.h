#ifndef GAME_AATTACKSLOTS_H
#define GAME_AATTACKSLOTS_H

#include "toshi/TVector4.h"

// The four-entry holder embedded in APlayerEntity-derived characters (at
// 0x60 in APlayerManager::APlayerManager, at 0x310 in AEnemy). Each entry is a direction, a
// timer and a state word; its vtable pointer is at 0x80 and the vtable has
// one slot, a destructor. The entries' vectors are 16-byte aligned, so the
// class is 0x90 bytes (0x84 rounded up): the players' four copies are 0x90
// apart and AEnemy's copy at 0x310 is followed by 0xC bytes of padding.
class AAttackSlots {
public:
    struct Entry {
        Entry() : m_vPosition(TVector4::VEC_ZERO), m_fTakenTime(0.0f), m_pOwner(TNULL) {}

        TVector4 m_vPosition __attribute__((aligned(16))); // 0x00
        TFLOAT m_fTakenTime;    // 0x10
        void *m_pOwner;     // 0x14: the entity holding the slot (AAIBehaviour passes its owner)
        TUINT8 m_aUnk18[8]; // 0x18..0x1F
    }; // 0x20

    AAttackSlots();
    virtual ~AAttackSlots();
    TINT TakeSlot(TVector4 *a_pOut, TINT a_iIndex, void *a_pOwner, TFLOAT a_fValue);
    Entry *GetSlot(TINT a_iIndex);
    void UpdateSlots(TFLOAT a_fValue);
    TINT GetNumTaken();
    // Frees every slot a_pOwner holds.
    void ReleaseOwner(void *a_pOwner);

    Entry m_aEntries[4]; // 0x00..0x7F
};

#endif

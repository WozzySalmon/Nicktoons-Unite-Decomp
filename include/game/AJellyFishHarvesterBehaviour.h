#ifndef GAME_AJELLYFISH_HARVESTER_BEHAVIOUR_H
#define GAME_AJELLYFISH_HARVESTER_BEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/TUnk80195B1C.h"

// The jellyfish harvester's behaviour (0x140 bytes, alignment 16). Its
// parent is AEnemyBehaviour; tools/vtdiff.py against that class's vtable
// (_vt.15AEnemyBehaviour) gives the overrides of slots 12, 14, 29 and 35,
// the destructor and GetClass, plus the new slots 67 and 68. The three
// functions that read the sdata object are inline in the original: they
// come after the static initialiser in this unit. The code is in
// src/game/AJellyFishHarvesterBehaviour.cpp.
class AJellyFishHarvesterBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AJellyFishHarvesterBehaviour();
    virtual ~AJellyFishHarvesterBehaviour();

    virtual void OnScheduleFinished(TINT a_iUnk, void *a_pUnk); // slot 12
    virtual void SelectSchedule(); // slot 14
    virtual TFLOAT Unk7F0E7E58(); // slot 67, inline
    virtual TFLOAT Unk7F0E7E68(); // slot 68, inline
    virtual TFLOAT Unk7F1B9C14(); // slot 29, inline
    virtual void HandleMessage(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk); // slot 35

    void Unk7F0E77A4();
    TVector4 Unk7F0E7C08();
    TBOOL Unk7F0E7C6C();
    void Unk7F0E7DB8(TINT a_iState);

    // Stand-in for the stripped inline member whose -1.0f is in .rodata.
    TFLOAT UnkStripped() TSTRIPPED;

    TINT m_iUnk120; // 0x120: the behaviour's state
    TUINT8 m_aUnk124[0xC]; // 0x124..0x12F
    TVector4 m_vec130; // 0x130
};

inline TFLOAT AJellyFishHarvesterBehaviour::Unk7F0E7E58()
{
    return TUnk80195B1C::ms_pUnk80195B1C->m_pUnk8->m_afUnk10[1];
}

inline TFLOAT AJellyFishHarvesterBehaviour::Unk7F0E7E68()
{
    return TUnk80195B1C::ms_pUnk80195B1C->m_pUnk8->m_afUnk10[1];
}

inline TFLOAT AJellyFishHarvesterBehaviour::Unk7F1B9C14()
{
    return TUnk80195B1C::ms_pUnk80195B1C->m_pUnk4->m_fUnkC;
}

#endif

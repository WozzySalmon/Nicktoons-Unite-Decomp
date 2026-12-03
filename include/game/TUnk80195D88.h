#ifndef GAME_TUNK80195D88_H
#define GAME_TUNK80195D88_H

// Placeholder for the object whose pointer is at lbl_80195D88 (its own unit,
// game/Unk7F1F8024.cpp, is still the original's code). ABoxGhost registers
// itself with it when bit 4 of its 0xB8 byte is set and takes it out again
// when that bit is cleared. Only the two functions it calls are declared,
// with their addresses' names.
#include "toshi/Defines.h"
#include "game/TUnk7F1F8380.h"

class ANTWorldEntity;
class AParticleEmitter;
class TUnk80195D88;

// A registration created by Unk7F1F85B4: the entity at 0, its effect at 4,
// and eight flags at 8. APropTutorial keeps the pointer in its 0x228 slot
// and passes it to the two functions named after their addresses.
class TUnk7F1F8410 {
public:
    void Unk7F1F84D8(TFLOAT a_fValue) __asm__("fn_7F1F84D8");
    void Unk7F1F8520(TFLOAT a_fValue) __asm__("fn_7F1F8520");

    TUINT8 m_aUnk00[0x30];
};

// An empty first base: its constructor stores the object in the singleton
// before anything else and the destructor clears it.
class TUnk80195D88Singleton {
public:
    inline TUnk80195D88Singleton(TUnk80195D88 *a_pManager);
    inline ~TUnk80195D88Singleton();
};

// The manager of the entity-following effect particles (0x4C bytes, code in
// game/Unk7F1F8550.cpp): eight followers share one particle effect, which is
// started when the first is used and stopped when the last is gone.
class TUnk80195D88 : public TUnk80195D88Singleton {
public:
    TUnk80195D88() __asm__("fn_7F1F8550");
    virtual ~TUnk80195D88();

    // Gives a_pEntity a follower (or finds the one it has) and starts the
    // effect if needed. Returns the follower (really a TUnk7F1F8380), or 0 if
    // all eight are taken.
    TUnk7F1F8410 *Unk7F1F85B4(ANTWorldEntity *a_pEntity, TFLOAT a_fValue) __asm__("fn_7F1F85B4");
    // Moves every follower's particle to its entity.
    void Unk7F1F86D8() __asm__("fn_7F1F86D8");
    // Takes a_pEntity's follower away and stops the effect when none is left.
    void Unk7F1F8718(ANTWorldEntity *a_pEntity) __asm__("fn_7F1F8718");
    // The first follower with no entity, or 0.
    TUnk7F1F8380 *Unk7F1F87C4() __asm__("fn_7F1F87C4");
    // The follower of a_pEntity, or 0.
    TUnk7F1F8380 *Unk7F1F8804(ANTWorldEntity *a_pEntity) __asm__("fn_7F1F8804");

    AParticleEmitter *m_pEmitter;      // 0x04: the effect's emitter, 0 when stopped
    TUnk7F1F8380 m_aoFollowers[8];     // 0x08

    static TUnk80195D88 *ms_pSingleton __asm__("lbl_80195D88");
};

inline TUnk80195D88Singleton::TUnk80195D88Singleton(TUnk80195D88 *a_pManager)
{
    TUnk80195D88::ms_pSingleton = a_pManager;
}

inline TUnk80195D88Singleton::~TUnk80195D88Singleton()
{
    TUnk80195D88::ms_pSingleton = TNULL;
}

#endif

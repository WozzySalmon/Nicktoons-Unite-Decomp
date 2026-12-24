#ifndef GAME_APOSSESSIONTARGETVIEW_H
#define GAME_APOSSESSIONTARGETVIEW_H

#include "game/ANTWorldEntity.h"

class AEnemy;

// The possession target read by AGhostSchedule. Slots 72-93 are placeholders
// that keep slot 94 at its original offset.
class APossessionTargetView : public ANTWorldEntity {
public:
    virtual void Unk72() {}
    virtual void Unk73() {}
    virtual void Unk74() {}
    virtual void Unk75() {}
    virtual void Unk76() {}
    virtual void Unk77() {}
    virtual void Unk78() {}
    virtual void Unk79() {}
    virtual void Unk80() {}
    virtual void Unk81() {}
    virtual void Unk82() {}
    virtual void Unk83() {}
    virtual void Unk84() {}
    virtual void Unk85() {}
    virtual void Unk86() {}
    virtual void Unk87() {}
    virtual void Unk88() {}
    virtual void Unk89() {}
    virtual void Unk90() {}
    virtual void Unk91() {}
    virtual void Unk92() {}
    virtual void Unk93() {}
    virtual void Unk94(AEnemy *) {}

    TUINT8 m_aUnkD0[0x220]; // 0xD0..0x2EF
    // AGhostSchedule::StartTask builds this test as a 0/1 value before
    // testing it (an inline).
    TBOOL HasUnk2F0() const { return m_iUnk2F4 != -1 || m_pUnk2F0 != TNULL; }

    void *m_pUnk2F0;        // 0x2F0
    TINT m_iUnk2F4;         // 0x2F4
};

#endif

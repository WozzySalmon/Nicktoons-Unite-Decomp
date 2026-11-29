#ifndef GAME_TUNK7F0DB188BEHAVIOUR_H
#define GAME_TUNK7F0DB188BEHAVIOUR_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// Interface views of the ghost behaviour's vtable. The shared placeholder
// only declares the slots through 46; these views keep the offsets of the
// later ghost slots used by AGhostSchedule.
class TUnk7F0DB188BehaviourBase {
public:
    virtual void Unk01() {}
    virtual void Unk02() {}
    virtual void Unk03() {}
    virtual void Unk04() {}
    virtual void Unk05() {}
    virtual void Unk06() {}
    virtual void Unk07() {}
    virtual void Unk08() {}
    virtual void Unk09() {}
    virtual void Unk10() {}
    virtual void Unk11() {}
    virtual void Unk12() {}
    virtual void Unk13() {}
    virtual void Unk14() {}
    virtual void Unk15() {}
    virtual void Unk16() {}
    virtual TBOOL Unk17() { return TFALSE; }
    virtual void Unk18() {}
    virtual void Unk19() {}
    virtual void Unk20() {}
    virtual void *Unk21() { return TNULL; }
    virtual void Unk22() {}
    virtual void Unk23() {}
    virtual void Unk24() {}
    virtual void Unk25() {}
    virtual void Unk26() {}
    virtual void Unk27(const TVector4 &, TFLOAT, void *, TFLOAT) {}
    virtual void Unk28() {}
    virtual void Unk29() {}
    virtual void Unk30() {}
    virtual void Unk31() {}
    virtual void Unk32() {}
    virtual TBOOL Unk33(TINT, TINT) { return TFALSE; }
    virtual TBOOL Unk34() { return TFALSE; }
    virtual void Unk35() {}
    virtual void Unk36() {}
    virtual void Unk37() {}
    virtual void Unk38() {}
    virtual void Unk39() {}
    virtual void Unk40() {}
    virtual void Unk41() {}
    virtual void Unk42() {}
    virtual void Unk43() {}
    virtual void Unk44() {}
    virtual void Unk45() {}
    virtual void Unk46() {}
    virtual void Unk47() {}
    virtual void Unk48() {}
    virtual void Unk49() {}
    virtual void Unk50() {}
    virtual TBOOL Unk51(void *, TINT, TFLOAT, void *, TINT, TINT, TINT) { return TFALSE; }
    virtual void Unk52() {}
    virtual void Unk53() {}
    virtual void Unk54() {}
    virtual void Unk55() {}
    virtual void Unk56() {}
    virtual void Unk57() {}
    virtual void Unk58() {}
    virtual void Unk59() {}
};

class TUnk7F0DB188Behaviour : public TUnk7F0DB188BehaviourBase {
public:
    virtual TBOOL Unk60(void *, TINT, void *, TINT, TFLOAT) { return TFALSE; }
};

class TUnk7F0DB188BehaviourShort : public TUnk7F0DB188BehaviourBase {
public:
    virtual TBOOL Unk60(void *, TFLOAT) { return TFALSE; }
};

#endif

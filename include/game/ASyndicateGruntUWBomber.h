#ifndef GAME_ASYNDICATEGRUNTUWBOMBER_H
#define GAME_ASYNDICATEGRUNTUWBOMBER_H

#include "game/ASyndicateGruntW.h"

// The "bomber" grunt. Its class object is 0x440 bytes, like its parent's.
// The vtable at 0x24 has the entity chain's slots; the one at 0x28 is
// TObject's. This class overrides slot 1 in all three, slot 145 (which
// returns 5) and slot 179 (which reads a float through the shared global).
// The inline definitions are after the destructor, in the original's
// emission order after the static initialiser.
class ASyndicateGruntUWBomber : public ASyndicateGruntW {
public:

    TDECLARE_CLASS();

public:
    ASyndicateGruntUWBomber();
    virtual ~ASyndicateGruntUWBomber();
    virtual TINT Unk145() __asm__("fn_7F0CD37C");
    virtual TFLOAT Unk7F0CB044() __asm__("fn_7F0CD384");
};

inline ASyndicateGruntUWBomber::~ASyndicateGruntUWBomber() {}

inline TINT ASyndicateGruntUWBomber::Unk145() { return 5; }

inline TFLOAT ASyndicateGruntUWBomber::Unk7F0CB044()
{
    return g_pUnk80195B7C->m_pUnk4->m_fUnk8;
}

#endif

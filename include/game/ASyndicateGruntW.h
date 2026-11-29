#ifndef GAME_ASYNDICATEGRUNTW_H
#define GAME_ASYNDICATEGRUNTW_H

#include "game/ASyndicateGrunt.h"
#include "game/TUnk80195B7C.h"

// ASyndicateGruntW (0x440 bytes) is registered in game/Unk7F0CD640.cpp. Its
// TClass parent is ASyndicateGrunt, whose shared header has the AEnemy chain:
// the entity's vtable pointer is at 0x24, TObject's at 0x28 and TUnk7F13ED24's
// at 0x2f4. The main vtable is lbl_80060B50; tools/vtdiff.py against
// ASyndicateGrunt's lbl_8005E500 lists exactly the overrides below. Their
// names, return types and arguments come from that chain's headers.
class ASyndicateGruntW : public ASyndicateGrunt {
    TDECLARE_CLASS();

public:
    ASyndicateGruntW(TINT a_iUnk) __asm__("fn_7F0CD6E0");
    virtual ~ASyndicateGruntW(); // slot 1: fn_7F0CD8DC

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0CDA14"); // slot 11
    virtual void Unk7F08461C(TINT a_iUnk) __asm__("fn_7F0CDCA8"); // slot 18
    virtual void Unk7F083C50() __asm__("fn_7F0CDB5C"); // slot 22
    virtual void Unk7F07A364() __asm__("fn_7F0CDE1C"); // slot 132
    virtual TINT Unk145() __asm__("fn_7F0CDF08"); // slot 145
    virtual void Unk7F0BCCC0() __asm__("fn_7F0CDDCC"); // slot 147
    virtual void Unk7F0C091C() __asm__("fn_7F0CDCE8"); // slot 175

    TUINT8 m_aUnk430[0x10]; // 0x430..0x43F
};

#endif

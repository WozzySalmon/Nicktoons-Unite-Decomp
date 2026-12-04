#ifndef GAME_ASYNDICATEGRUNTW_H
#define GAME_ASYNDICATEGRUNTW_H

#include "game/AModelInstance.h"
#include "game/ASyndicateGrunt.h"
#include "game/TUnk80195B7C.h"
#include "toshi/TRef.h"

// ASyndicateGruntW (0x440 bytes) is registered in game/ASyndicateGruntW.cpp. Its
// main vtable is lbl_80060B50; tools/vtdiff.py against ASyndicateGrunt's
// lbl_8005E500 lists exactly the overrides below, whose names and arguments
// come from the AEnemy/ANTCharEntity chain's headers.
class ASyndicateGruntW : public ASyndicateGrunt {
public:

    TDECLARE_CLASS();

public:
    ASyndicateGruntW(TINT a_iUnk = 0);
    virtual ~ASyndicateGruntW(); // slot 1: fn_7F0CD8DC

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18
    virtual void Unk7F083C50(); // slot 22
    virtual void Unk7F07A364(TFLOAT a_fDeltaTime); // slot 132
    virtual TINT Unk145(); // slot 145: returns 3
    virtual void Unk7F0BCCC0(TINT a_iUnk); // slot 147
    virtual void Unk7F0C091C(TFLOAT a_fUnk); // slot 175

    TRef<AModelInstance> m_pModel430; // 0x430: a counted model instance
    TINT m_iBone434;             // 0x434
    TUINT8 m_aUnk438[0x8];       // 0x438..0x43F
};

inline TINT ASyndicateGruntW::Unk145() { return 3; }

#endif

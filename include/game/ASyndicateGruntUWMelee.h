#ifndef GAME_ASYNDICATEGRUNTUWMELEE_H
#define GAME_ASYNDICATEGRUNTUWMELEE_H

#include "game/ASyndicateGruntW.h"
#include "game/ASyndicateGruntData.h"

// The "melee" grunt. Its class object is 0x440 bytes, like its parent's.
// tools/vtdiff.py _vt.22ASyndicateGruntUWMelee lbl_80060B50 shows only three changed slots:
// the destructor (slot 1), slot 145 and slot 179. The names and signatures
// of those slots come from ASyndicateGrunt/AEnemy's headers. The inline
// definitions are after the destructor, in the original's emission order
// after the static initialiser.
class ASyndicateGruntUWMelee : public ASyndicateGruntW {
public:

    TDECLARE_CLASS();

public:
    ASyndicateGruntUWMelee();
    virtual ~ASyndicateGruntUWMelee();
    virtual TINT GetEnemyType();
    virtual TFLOAT GetAttackMemoryTime();
};

inline ASyndicateGruntUWMelee::~ASyndicateGruntUWMelee() {}

inline TINT ASyndicateGruntUWMelee::GetEnemyType() { return 4; }

inline TFLOAT ASyndicateGruntUWMelee::GetAttackMemoryTime()
{
    return g_pGruntData->m_pSightRanges->m_fMelee;
}

#endif

#ifndef GAME_ASYNDICATEGRUNTW_H
#define GAME_ASYNDICATEGRUNTW_H

#include "game/AModelInstance.h"
#include "game/ASyndicateGrunt.h"
#include "game/ASyndicateGruntData.h"
#include "toshi/TRef.h"

// ASyndicateGruntW (0x440 bytes) is registered in game/ASyndicateGruntW.cpp. Its
// main vtable is lbl_80060B50; tools/vtdiff.py against ASyndicateGrunt's
// _vt.15ASyndicateGrunt lists exactly the overrides below, whose names and arguments
// come from the AEnemy/ANTCharEntity chain's headers.
class ASyndicateGruntW : public ASyndicateGrunt {
public:

    TDECLARE_CLASS();

public:
    ASyndicateGruntW(TINT a_iGruntType = 0);
    virtual ~ASyndicateGruntW(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void PreRenderUpdate(); // slot 22
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual TINT GetEnemyType(); // slot 145: returns 3
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void SetEnemyOpacity(TFLOAT a_fOpacity); // slot 175

    TRef<AModelInstance> m_pModel430; // 0x430: a counted model instance
    TINT m_iBone434;             // 0x434
    TUINT8 m_aUnk438[0x8];       // 0x438..0x43F
};

inline TINT ASyndicateGruntW::GetEnemyType() { return 3; }

#endif

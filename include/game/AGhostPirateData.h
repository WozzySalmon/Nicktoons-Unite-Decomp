#ifndef GAME_AGHOSTPIRATEDATA_H
#define GAME_AGHOSTPIRATEDATA_H

#include "toshi/Defines.h"

class TTRB;

// The object whose pointer is at AGhostPirateData::ms_pSingleton. Only the three floats read by
// AGhostPirateBehaviour::GetPreferredRange are declared.
class AGhostPirateData {
public:
    TINT m_iHealth;        // 0x0: AGhostPirate's constructor copies it to the character's 0x17C and 0x180
    TFLOAT m_fHitCooldown;       // 0x4: read by AGhostPirate's slot 121
    TFLOAT m_fMeleeRange;      // 0x8: AGhostPirate passes it to AEnemy's slot 173
    TFLOAT m_fStunnedAttackTime;      // 0x0C
    TFLOAT m_fAttackWaitTime;      // 0x10
    TFLOAT m_fRageSpeed;      // 0x14
    TFLOAT m_fPushScale;      // 0x18: AGhostPirate scales its push-back by it
    TFLOAT m_fAroundTargetDistance;      // 0x1C
    TFLOAT m_fRangeTolerance;       // 0x20
    TFLOAT m_fMinRange;       // 0x24
    TFLOAT m_fMaxRange;       // 0x28

    static AGhostPirateData *ms_pSingleton;
};

// The file they come from and its name (game/AGhostPirateData.cpp).
extern TTRB *g_pGhostPirateDataTRB;
extern const TCHAR *g_szGhostPirateDataFile;

#endif

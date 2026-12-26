#ifndef GAME_AGHOSTRATDATA_H
#define GAME_AGHOSTRATDATA_H

#include "toshi/Defines.h"

class TTRB;

// The object g_pGhostRatData points to. The ghost-rat
// schedule copies its float at +0x10 into its own timer, passes +0x14 to
// its behaviour, and interpolates between +0x1C and +0x20.
struct AGhostRatData {
    TINT m_iHealth;          // 0x00: copied to the rat's 0x17C and 0x190
    TFLOAT m_fSpeed;        // 0x04
    TFLOAT m_fMoveSpeed;        // 0x08
    TFLOAT m_fChaseTime;        // 0x0C: initial chase timer
    TFLOAT m_fWanderRepathTime;       // 0x10
    TFLOAT m_fWanderRadius;       // 0x14
    TFLOAT m_fStealRange;       // 0x18
    TFLOAT m_fMinHiddenTime;       // 0x1C
    TFLOAT m_fMaxHiddenTime;       // 0x20
};

extern AGhostRatData *g_pGhostRatData;

// The file they come from and its name (game/AGhostRatData.cpp).
extern TTRB *g_pGhostRatDataTRB;
extern const TCHAR *g_szGhostRatDataFile;

#endif

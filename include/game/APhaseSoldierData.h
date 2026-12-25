#ifndef GAME_APHASESOLDIERDATA_H
#define GAME_APHASESOLDIERDATA_H

#include "toshi/Defines.h"

class TTRB;

// The object behind the pointer at g_pPhaseSoldierData, as far as the phase-soldier
// behaviour reads it: the three objects at 0, 4 and 8. The first holds an
// int and two floats, the third two floats at 0 and 0x10 and two ints at
// 0x8 and 0xC.
struct APhaseSoldierTuning {
    TINT m_iMaxAttacks;    // 0x0
    TFLOAT m_fUnk4;  // 0x4
    TFLOAT m_fCloseDistance;  // 0x8
    TFLOAT m_fUnkC;  // 0xC: APhaseSoldier
    TFLOAT m_fHitCooldown; // 0x10: APhaseSoldier's slot 121 stores it
};

struct APhaseSoldierAttackTuning {
    TFLOAT m_fMeleeRange;  // 0x0: APhaseSoldier's slot 11 passes it to AEnemy's slot 173
    TFLOAT m_fMeleeAngle;  // 0x4: an angle (APhaseSoldier's slot 11)
    TINT m_iNumPointsAroundTarget1;    // 0x8
    TINT m_iNumPointsAroundTarget2;    // 0xC
    TFLOAT m_fPreferredRange; // 0x10
};

struct APhaseSoldierData {
    APhaseSoldierTuning *m_pTuning; // 0x0
    APhaseSoldierTuning *m_pBehaviour; // 0x4
    APhaseSoldierAttackTuning *m_pAttack; // 0x8
};

extern APhaseSoldierData *g_pPhaseSoldierData;

// The file they come from and its name (game/APhaseSoldierData.cpp).
extern TTRB *g_pPhaseSoldierDataTRB;
extern const TCHAR *g_szPhaseSoldierDataFile;

#endif

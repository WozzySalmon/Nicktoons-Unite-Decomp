#ifndef GAME_APHASESOLDIERDATA_H
#define GAME_APHASESOLDIERDATA_H

#include "toshi/Defines.h"

class TTRB;

struct APhaseSoldierTuning {
    TINT m_iHealth;             // 0x0
    TFLOAT m_fSightRange;       // 0x4
    TFLOAT m_fSpeed;            // 0x8
    TFLOAT m_fMoveSpeed;        // 0xC
    TFLOAT m_fHitCooldown;      // 0x10
};

struct APhaseSoldierBehaviourTuning {
    TINT m_iMaxAttacks;       // 0x0
    TFLOAT m_fAttackCountTime; // 0x4: after that many attacks
    TFLOAT m_fCloseDistance;  // 0x8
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
    APhaseSoldierBehaviourTuning *m_pBehaviour; // 0x4
    APhaseSoldierAttackTuning *m_pAttack; // 0x8
};

extern APhaseSoldierData *g_pPhaseSoldierData;

// The file they come from and its name (game/APhaseSoldierData.cpp).
extern TTRB *g_pPhaseSoldierDataTRB;
extern const TCHAR *g_szPhaseSoldierDataFile;

#endif

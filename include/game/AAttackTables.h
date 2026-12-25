#ifndef GAME_AATTACKTABLES_H
#define GAME_AATTACKTABLES_H

#include "toshi/Defines.h"

// Tests on, and tables indexed by, the number of an attack or a message (the
// second argument of ANTWorldEntity::HandleMessage). The code is in
// src/game/AAttackTables.cpp.

// 0x01..0x38: one of the players' attacks.
TBOOL IsPlayerAttack(TINT a_iState);
// 0x3B..0x65: one of the enemies' attacks.
TBOOL IsEnemyAttack(TINT a_iState);
// 0x68..0x6F: a prop hit something.
TBOOL IsPropAttack(TINT a_iState);
// 0x77..0x82: a pickup was taken.
TBOOL IsPickupMessage(TINT a_iState);
// Any of the three kinds of attack.
TBOOL IsAttack(TINT a_iState);

TBOOL ShowsHitEffect(TINT a_iState);
TINT GetHitEffectKind(TINT a_iState);

// An attack's damage, the player whose attack it is, and its knockback.
TINT GetAttackDamage(TINT a_iState);
TINT GetAttackPlayer(TINT a_iState);
TINT GetAttackKnockback(TINT a_iState);

#endif

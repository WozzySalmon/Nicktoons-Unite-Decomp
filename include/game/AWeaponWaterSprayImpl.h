#ifndef GAME_AWEAPONWATERSPRAYIMPL_H
#define GAME_AWEAPONWATERSPRAYIMPL_H

// Placeholders for the objects game/AWeaponWaterSpray.cpp uses whose own
// units are still the original's code. Their functions keep their addresses'
// names.

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TNodeList.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AProjectileManager.h"

// The floor-like helper in game/Unk7F28F5D8.cpp.
TINT TMath_FloorToInt(TFLOAT a_fValue) __asm__("FloorToInt__5TMathf");

// The 16 pooled names in g_apszWeaponNames (the weapons' names).
extern const TCHAR *g_apszWeaponNames[16];

#endif

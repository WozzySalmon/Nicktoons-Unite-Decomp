#ifndef GAME_TUNK7F16C240_H
#define GAME_TUNK7F16C240_H

#include "toshi/Defines.h"

// Two free functions in game/AProjectile.cpp's unit; their names are unknown.
// GetPickupKind maps a pooled string to one of ten numbers, and PickRandomPickup
// turns that number into a random pickup type.
TINT PickRandomPickup(TINT a_iType);
TINT GetPickupKind(const TCHAR *a_szName);

#endif

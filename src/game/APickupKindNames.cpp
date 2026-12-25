// The names of the pickups an entity can drop. A file without code: only "bad_alloc",
// the names and their table. The file's name is a guess.
#include <new>
#include "game/AProjectile.h"

const TCHAR *g_apszPickupKinds[10] = {
    "empty",
    "powerup",
    "health",
    "nicktoken",
    "nicktoken_silver",
    "nicktoken_gold",
    "subquest_token",
    "rich",
    "healthy",
    "strong",
};

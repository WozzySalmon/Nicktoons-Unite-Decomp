#ifndef GAME_TUNK7F0A7658_H
#define GAME_TUNK7F0A7658_H

#include "game/AEnemy.h" // TStubBaseNode10, the 0x10-byte leading base
#include "game/APlayerEntity.h"

// The object whose APlayerEntity part is stored in AShield at 0x160. The
// complete object has a 0x10-byte base before APlayerEntity: AShield's code
// converts the stored pointer back to it before calling its slot 156
// (APlayerEntity::OnJumpButton) and slot 81 (APlayerEntity::IsInvulnerable). The complete object's
// type is unknown.
class TUnk7F0A7658 : public TStubBaseNode10, public APlayerEntity {
public:
    TUnk7F0A7658();
};

#endif

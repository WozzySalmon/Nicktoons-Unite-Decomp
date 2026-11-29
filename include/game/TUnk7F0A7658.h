#ifndef GAME_TUNK7F0A7658_H
#define GAME_TUNK7F0A7658_H

#include "game/AEnemy.h" // TStubBaseNode10, the 0x10-byte leading base
#include "game/APlayerEntity.h"

// The object whose APlayerEntity part is stored in AShield at 0x160. The
// complete object has a 0x10-byte base before APlayerEntity: AShield's code
// converts the stored pointer back to it before calling its slot 156
// (fn_7F0A3D8C) and slot 81 (fn_7F0A7658). The complete object's type is
// unknown; the name is the address of the virtual function it calls.
class TUnk7F0A7658 : public TStubBaseNode10, public APlayerEntity {
public:
    TUnk7F0A7658();
};

#endif

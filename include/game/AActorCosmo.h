#ifndef GAME_AACTORCOSMO_H
#define GAME_AACTORCOSMO_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes). Its main vtable has
// lbl_8008F368, which differs from AActorTokenMiniGame's in five slots:
// the destructor, 69, 84, 94 and 96, plus a new slot 97. Its pooled name is
// "actor_cosmo"; the constructor also sets the entity's own name to "cosmo".
class AActorCosmo : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorCosmo();
    virtual ~AActorCosmo();

    virtual TFLOAT Unk7F08479C(); // slot 69
    virtual void Unk7F1A19F8();   // slot 84
    virtual void Unk7F1A1CAC(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut);   // slot 94
    virtual TINT Unk7F1A228C();   // slot 96
    virtual TINT Unk7F19EB20();   // slot 97
};

// Inline: the original emits these after the static initialiser, in this order.
inline AActorCosmo::~AActorCosmo() {}
inline TFLOAT AActorCosmo::Unk7F08479C() { return 0.8f; }
inline void AActorCosmo::Unk7F1A19F8() {}
inline TINT AActorCosmo::Unk7F19EB20() { return 1; }
inline TINT AActorCosmo::Unk7F1A228C() { return 0x11; }

#endif

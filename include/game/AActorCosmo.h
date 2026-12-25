#ifndef GAME_AACTORCOSMO_H
#define GAME_AACTORCOSMO_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes). Its main vtable has
// _vt.11AActorCosmo, which differs from AActorTokenMiniGame's in five slots:
// the destructor, 69, 84, 94 and 96, plus a new slot 97. Its pooled name is
// "actor_cosmo"; the constructor also sets the entity's own name to "cosmo".
class AActorCosmo : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorCosmo();
    virtual ~AActorCosmo();

    virtual TFLOAT GetMarkerHeight(); // slot 69
    virtual void PlayTalkAnimation();   // slot 84
    virtual void OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut);   // slot 94
    virtual TINT GetPortrait();   // slot 96
    virtual TINT Unk7F19EB20();   // slot 97
};

// Inline: the original emits these after the static initialiser, in this order.
inline AActorCosmo::~AActorCosmo() {}
inline TFLOAT AActorCosmo::GetMarkerHeight() { return 0.8f; }
inline void AActorCosmo::PlayTalkAnimation() {}
inline TINT AActorCosmo::Unk7F19EB20() { return 1; }
inline TINT AActorCosmo::GetPortrait() { return 0x11; }

#endif

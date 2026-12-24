#ifndef GAME_AMUSICTRIGGER_H
#define GAME_AMUSICTRIGGER_H

#include "game/APropTrigger.h"

// 0x110 bytes, TClass version 0. APropTrigger with a music id from the
// "Music" property, a "played once" flag and two overrides for the music.
class AMusicTrigger : public APropTrigger {
    TDECLARE_CLASS();

public:
    AMusicTrigger();
    virtual ~AMusicTrigger();

    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34, ATriggerUtil slot 2
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3);                                  // slot 32
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TINT m_iUnk100;        // 0x100: id from "Music", -1 until set
    TINT m_iUnk104;        // 0x104: set to 1 when the music is first used
    TUINT8 m_aUnk108[0x8]; // 0x108
};

#endif

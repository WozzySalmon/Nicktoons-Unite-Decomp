#ifndef GAME_AMUSICTRIGGER_H
#define GAME_AMUSICTRIGGER_H

#include "game/APropTrigger.h"

// 0x110 bytes, TClass version 0. APropTrigger with a music id from the
// "Music" property, a "played once" flag and two overrides for the music.
class TPString8;
class AMusicTrigger : public APropTrigger {
    TDECLARE_CLASS();

public:
    AMusicTrigger();
    virtual ~AMusicTrigger();

    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34, ATriggerUtil slot 2
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup);                                  // slot 32
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    TINT m_iMusic;        // 0x100: id from "Music", -1 until set
    TINT m_iUsed;        // 0x104: set to 1 when the music is first used
    TUINT8 m_aUnk108[0x8]; // 0x108
};

#endif

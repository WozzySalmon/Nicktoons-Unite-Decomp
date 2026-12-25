#ifndef GAME_AFLYINGDUTCHMAN_H
#define GAME_AFLYINGDUTCHMAN_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4d0 bytes; its TClass says the size).
// Its main vtable differs from AActorTokenMiniGame's (_vt.19AActorTokenMiniGame) in the
// destructor and slots 11, 35, 61, 94 and 96 (tools/vtdiff.py). Slot 61
// keeps the base's no-argument slot 61 (the original writes its result through
// r4). Slot 61's code is in src/game/AFlyingDutchman.cpp; the
// two other inline functions are emitted after the static initialiser, in
// declaration order.
class AFlyingDutchman : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AFlyingDutchman();
    virtual ~AFlyingDutchman();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PostCreate();                    // slot 35
    virtual void OnTalkFinished(void *a_pSender, TINT a_iMessage, TVector4 *a_pOut);                    // slot 94
    virtual TINT GetPortrait();                    // slot 96
    virtual void GetTargetPosition(TVector4 &a_rOut); // slot 61: writes through r4

    static TFLOAT UnkStripped() TSTRIPPED;   // stand-in for the original's -1.0f
    const TCHAR *UnkStripped2() TSTRIPPED; // stand-in for the original's ""

    TINT m_iEffectState;         // 0x4C0: effect state, 0 or 1
    TINT m_iSpineBone;         // 0x4C4: index of the "c_spine" bone
    TUINT8 m_aUnk4C8[0x8]; // 0x4C8..0x4CF: unused here, TClass size is 0x4D0
};

inline AFlyingDutchman::~AFlyingDutchman() {}
inline TINT AFlyingDutchman::GetPortrait() { return 0x20; }
inline const TCHAR *AFlyingDutchman::UnkStripped2() { return ""; }

#endif

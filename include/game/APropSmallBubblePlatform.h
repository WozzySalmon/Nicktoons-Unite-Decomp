#ifndef GAME_APROPSMALLBUBBLEPLATFORM_H
#define GAME_APROPSMALLBUBBLEPLATFORM_H

#include "game/APropPlatform.h"

// A small bubble platform: a prop that plays "anim_idle" and "anim_move"
// and scales the collision filter's vector by 0.67. Its code is in
// src/game/APropSmallBubblePlatform.cpp.
class APropSmallBubblePlatform : public APropPlatform {
    TDECLARE_CLASS();

public:
    APropSmallBubblePlatform();
    virtual ~APropSmallBubblePlatform(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime);                         // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties);           // slot 34 and ATriggerUtil slot 2
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2);       // slot 43
    virtual void Unk7F1505B0();                                            // slot 84

    TFLOAT m_fUnk260;        // 0x260: 0.67
    TUINT8 m_aUnk264[0xC];   // 0x264..0x26F
};

#endif

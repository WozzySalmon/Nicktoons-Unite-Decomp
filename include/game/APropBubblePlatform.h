#ifndef GAME_APROPBUBBLEPLATFORM_H
#define GAME_APROPBUBBLEPLATFORM_H

#include "game/APropPlatform.h"

class APropTramp;

// The large bubble platform: it gives the player the bubble powerup when it
// is hit. Its eight overrides are the entries that differ from
// APropPlatform's main vtable (lbl_80080F80).
class APropBubblePlatform : public APropPlatform {
    TDECLARE_CLASS();

public:
    APropBubblePlatform();
    virtual ~APropBubblePlatform(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual void Unk7F150928(); // slot 85

    APropTramp *m_pUnk260;   // 0x260
    TUINT8 m_aUnk264[0xC];  // 0x264..0x26F
};

#endif

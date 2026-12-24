#ifndef GAME_APROPTRAMPPLATFORM_H
#define GAME_APROPTRAMPPLATFORM_H

#include "game/APropLift.h"
#include "game/APropTramp.h"
#include "game/ATimmyWeapon.h"

// A lift that carries a separate trampoline prop (0x290 bytes). The code is
// in src/game/APropTrampPlatform.cpp. Its main vtable differs from APropLift's
// in slots 1, 11, 12, 14, 32, 34, 43, 85, with slot 90 new; slot 34 is also
// ATriggerUtil's slot 2 and slot 1 is in the other two vtables too.
class APropTrampPlatform : public APropLift {
    TDECLARE_CLASS();

public:
    APropTrampPlatform();
    virtual ~APropTrampPlatform(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual void Unk7F150928(); // slot 85
    virtual void Unk7F1515E0(); // slot 90

    APropTramp *m_pUnk270;   // 0x270, the trampoline it carries
    TUnk7F022F6C *m_pUnk274; // 0x274, the named animation it adds
    TFLOAT m_fUnk278;        // 0x278
    TBOOL m_iUnk27C;         // 0x27C
    TPString8 m_strUnk280;   // 0x280, "Stopper"
    TUINT8 m_aUnk284[0xC];   // 0x284..0x28F, to the class's 0x290 alignment
};

#endif

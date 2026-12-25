#ifndef GAME_APROPTRAMPPLATFORM_H
#define GAME_APROPTRAMPPLATFORM_H

#include "game/APropLift.h"
#include "game/APropTramp.h"
#include "game/ATimmyWeapon.h"

// A lift that carries a separate trampoline prop (0x290 bytes). The code is
// in src/game/APropTrampPlatform.cpp. Its main vtable differs from APropLift's
// in slots 1, 11, 12, 14, 32, 34, 43, 85, with slot 90 new; slot 34 is also
// ATriggerUtil's slot 2 and slot 1 is in the other two vtables too.
class TPString8;
class APropTrampPlatform : public APropLift {
    TDECLARE_CLASS();

public:
    APropTrampPlatform();
    virtual ~APropTrampPlatform(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void Bounce(); // slot 85
    virtual void CreateAnimations(); // slot 90

    APropTramp *m_pTramp;   // 0x270, the trampoline it carries
    ANamedAnimation *m_pTrampAnimation; // 0x274, the named animation it adds
    TFLOAT m_fBounceSpeed;        // 0x278
    TBOOL m_iLiftPattern;         // 0x27C
    TPString8 m_strStopper;   // 0x280, "Stopper"
    TUINT8 m_aUnk284[0xC];   // 0x284..0x28F, to the class's 0x290 alignment
};

#endif

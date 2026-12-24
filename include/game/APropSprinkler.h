#ifndef GAME_APROPSPRINKLER_H
#define GAME_APROPSPRINKLER_H

#include "game/AWorldPropAnimated.h"
#include "game/AWeaponWaterSpray.h"
#include "game/AAnimationBreakpointFrame.h"
#include "toshi/TEvent.h"
#include "game/AAnimationEventsView.h"

extern TPString8 g_strSplashShieldImpact __asm__("g_strSprinkler");
extern TPString8 g_strAnimMove __asm__("g_strAnimMove");
extern TPString8 g_strStartFiring __asm__("g_strStartFiring");
extern TPString8 g_strStopFiring __asm__("g_strStopFiring");

// A sprinkler prop (0x190 bytes, alignment 16): a world prop with a water
// spray weapon. It plays "anim_move" while spraying and listens to animation
// breakpoints named "StartFiring" and "StopFiring".
class APropSprinkler : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropSprinkler();
    virtual ~APropSprinkler();

    virtual void Tick(TFLOAT a_fDeltaTime);                 // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform);      // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition);        // slot 14
    virtual void OnVisibilityChanged(TBOOL a_bOn);                         // slot 19
    virtual void ProcessParams(class AEntityParams *a_pProperties);   // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual TINT CanBeFrozen() { return 1; }                       // slot 56 (inline)
    virtual void GetIceCubeSize(TVector4 &a_rOut);                    // slot 57
    virtual void OnFrozen(TINT a_iUnk);                         // slot 58
    virtual void SetHalfSize(const TVector4 &a_rcColour);          // slot 66

    TINT HandleAnimationEvents(void *a_pUnk, AAnimationEventsView *a_pData);
    void OnFireBreakpoint(void *a_pUnk, AAnimationBreakpointFrame *a_pFrame);
    void Start();
    void Stop();
    // Stripped; only its -1.0f survives in the original's .rodata.
    TFLOAT UnkStripped() TSTRIPPED;

    TGenericListener m_oListener; // 0x170
    AWeaponWaterSpray *m_pWeapon; // 0x184
    TINT m_iSpraying;                // 0x188: whether the sprinkler is spraying
    TUINT8 m_aUnk18C[4];           // 0x18C..0x18F
};

TBOOL AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);

#endif

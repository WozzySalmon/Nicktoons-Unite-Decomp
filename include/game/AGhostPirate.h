#ifndef GAME_AGHOSTPIRATE_H
#define GAME_AGHOSTPIRATE_H

#include "game/AGhost.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AGhostPirateSchedule.h"
#include "game/AWeaponGhostCutlass.h"
#include "game/AMotorComponentView.h"

class AProjectile;
class AGhostPirateBehaviour;
class AProjectileShotView;
class AGhostPirateTargetView;

// The ghost pirate (0x4B0 bytes, align 16; TClass parent AGhost). Its main
// vtable is lbl_80065530, the ATriggerUtil base's lbl_80065510 and the
// TObject base's lbl_80065AF8. Its own data starts at 0x470: a trigger flag,
// a timer, and the swing/rage attack, with the last known target and its
// distance at 0x480. The code is in src/game/AGhostPirate.cpp.
class AGhostPirate : public AGhost {
public:

    TDECLARE_CLASS();

public:
    AGhostPirate();
    virtual ~AGhostPirate(); // slot 1: fn_7F0DCF54

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: fn_7F0DD13C
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33: fn_7F0DDA9C
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43: fn_7F0DDB40
    virtual void UpdateAttachments(); // slot 55: fn_7F0DD73C
    virtual TINT CanBeFrozen(); // slot 56: fn_7F0DDFCC
    virtual TINT CanBeControlled(); // slot 111: fn_7F0DE248
    virtual void StartHitCooldown(); // slot 121: fn_7F0DE250
    virtual void GetTurnSettings(TINT a_iUnk, TVector4 &a_rOut); // slot 126: fn_7F0DD2AC
    virtual void PlayStateAnimation(TINT a_iUnk); // slot 133: fn_7F0DDD94
    virtual AGhostPirateBehaviour *CreateBehaviour(); // slot 134: fn_7F0DD018
    virtual void CreateSchedule(); // slot 136: fn_7F0DD090
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141: fn_7F0DDE5C
    virtual TINT GetEnemyType(); // slot 145: fn_7F0DE240
    virtual void Reset(TINT a_iUnk); // slot 147: fn_7F0DD104
    virtual void Die(); // slot 166: fn_7F0DDBAC
    virtual void EndStun(); // slot 171: fn_7F0DDF6C
    virtual void OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iUnk); // slot 174: fn_7F0DD624
    virtual void CreateComponents(); // slot 182: fn_7F0DCFD8

    // Helpers before the static initialiser.
    void MeleeSwing();
    static void UpdateAttachmentsCallback(void *a_pArg);
    void SetGhostly(TINT a_iUnk);
    void SetStunned(TINT a_iUnk);
    void UnkStripped() TSTRIPPED;
    void UnkStripped2() TSTRIPPED;

    TINT m_iTouchedCounter;          // 0x470: set when a trigger counter is touched
    TFLOAT m_fAttackTime;        // 0x474: attack timer
    TBOOL m_bCanRage;         // 0x478: whether the rage attack may be started
    AProjectile *m_pRageProjectile;  // 0x47C: the current rage projectile
    TFLOAT m_fLastTargetDistanceSq;        // 0x480: squared distance to the last target
    TUINT8 m_aUnk484[0xC];   // 0x484..0x48F
    TVector4 m_vLastTargetPosition;      // 0x490: the last target's position
    TINT m_iTargetIsShield;          // 0x4A0: the target is a shield
    TUINT8 m_aUnk4A4[0xC];   // 0x4A4..0x4AF
};

// A target of the ghost pirate's attack: the pointer at 0x160 is compared
// with the behaviour's target (fn_7F0DD624). Its unit is still original code.
class AGhostPirateTargetView : public ANTWorldEntityAnimated {
public:
    TUINT8 m_aUnk150[0x10]; // 0x150..0x15F
    void *m_pUnk160;        // 0x160
};

#endif

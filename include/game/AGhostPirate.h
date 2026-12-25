#ifndef GAME_AGHOSTPIRATE_H
#define GAME_AGHOSTPIRATE_H

#include "game/AGhost.h"
#include "game/AGhostPirateBehaviour.h"
#include "game/AGhostPirateSchedule.h"
#include "game/AWeaponGhostCutlass.h"
#include "game/AEntityComponentList.h"

class AAIBehaviour;
class AProjectile;
class AGhostPirateBehaviour;
class AGhostPirateTargetView;

// The ghost pirate (0x4B0 bytes, align 16; TClass parent AGhost). Its main
// vtable is _vt.12AGhostPirate, the ATriggerUtil base's _vt.12AGhostPirate.12ATriggerUtil and the
// TObject base's _vt.12AGhostPirate.7TObject. Its own data starts at 0x470: a trigger flag,
// a timer, and the swing/rage attack, with the last known target and its
// distance at 0x480. The code is in src/game/AGhostPirate.cpp.
class AGhostPirate : public AGhost {
public:

    TDECLARE_CLASS();

public:
    AGhostPirate();
    virtual ~AGhostPirate(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void UpdateAttachments(); // slot 55
    virtual TINT CanBeFrozen(); // slot 56
    virtual TINT CanBeControlled(); // slot 111
    virtual void StartHitCooldown(); // slot 121
    virtual void GetTurnSettings(TINT a_iState, TVector4 &a_rOut); // slot 126
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void Die(); // slot 166
    virtual void EndStun(); // slot 171
    virtual void OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iAttack); // slot 174
    virtual void CreateComponents(); // slot 182

    // Helpers before the static initialiser.
    void MeleeSwing();
    static void UpdateAttachmentsCallback(void *a_pArg);
    void SetGhostly(TINT a_iGhostly);
    void SetStunned(TINT a_iStunned);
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

#endif

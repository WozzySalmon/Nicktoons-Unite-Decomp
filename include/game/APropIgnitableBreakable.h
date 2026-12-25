#ifndef GAME_APROPIGNITABLEBREAKABLE_H
#define GAME_APROPIGNITABLEBREAKABLE_H

#include "game/APropBreakable.h"
#include "game/AModelInstance.h"
#include "game/AEntityParams.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

class AParticleSystemGeneric;

// A breakable prop that can be set alight by a flare (0x2F0 bytes, as its
// TClass says). It reads "IgniteType", "IgniteState", "IgniteTime",
// "FireType", "SmokeType", "GlowSize", "GlowModel" and the two animation
// names from its properties, starts and stops smoke/flame effects and a
// fire sound, and tells its ATriggerUtil relatives when it ignites.
// The code is in src/game/APropIgnitableBreakable.cpp.
class APropIgnitableBreakable : public APropBreakable {
    TDECLARE_CLASS();

public:
    APropIgnitableBreakable();
    virtual ~APropIgnitableBreakable(); // slot 1

    // The overrides are the differences between _vt.23APropIgnitableBreakable and its
    // parent's _vt.14APropBreakable (tools/vtdiff.py); their signatures come from
    // the parent's headers.
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void Break(); // slot 96
    virtual void Ignite(); // slot 97, new in this class
    // Inline: the original emits it after the static initialiser.
    virtual TBOOL IsAttackableProp(); // slot 47

    void Extinguish();
    void TriggerIfTarget();
    TINT GetIgniteType(const char *a_pName);
    TINT GetIgniteState(const char *a_pName);
    void StartFire();
    void UpdateFirePosition();
    void StopFire();
    void StartFlameEffect(TBOOL a_bUnk);
    void StopFlameEffect();
    void PlayStateAnimationNamed(TPString8 *a_pName);
    void SetFireSound(TBOOL a_bOn);

    TFLOAT m_fFireTime;          // 0x2A0: time left before the fire goes out
    TFLOAT m_fIgniteTime;          // 0x2A4: "IgniteTime", default 5.0
    TINT m_iIgnited;            // 0x2A8: 0 not ignited, 1 ignited
    TINT m_iIgniteType;            // 0x2AC: "IgniteType"
    TPString8 m_strFireType;      // 0x2B0: "FireType"
    TPString8 m_strSmokeType;      // 0x2B4: "SmokeType"
    TPString8 m_strSmokeOffType;      // 0x2B8: "SmokeOffType"
    TFLOAT m_fSmokeOffset; // 0x2BC: "SmokeOffset", default 0.3
    AParticleSystemGeneric *m_pFireEffect; // 0x2C0: the ignite flame effect
    AParticleSystemGeneric *m_pSmokeEffect; // 0x2C4: the smoke effect
    TRef<AModelInstance> m_pGlowModel; // 0x2C8: "GlowModel", counted
    TINT m_iFlameBone;            // 0x2CC: the "flame" bone of the animatable
    TPString8 m_strAnimationOnIgnite;      // 0x2D0: "AnimationOnIgnite"
    TPString8 m_strAnimationOnPutOut;      // 0x2D4: "AnimationOnPutOut"
    TBOOL m_bAnimationPlayed;           // 0x2D8: an animation was played
    TINT m_iSoundHandle;       // 0x2DC: -1 when no sound is playing
    TINT m_iTriggerOnce;            // 0x2E0: "TriggerOnce"
    TINT m_iHasTriggered;            // 0x2E4
    TUINT8 m_aUnk2E8[0x2F0 - 0x2E8]; // 0x2E8..0x2EF
};

#endif

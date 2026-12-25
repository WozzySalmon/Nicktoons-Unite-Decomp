#ifndef GAME_AWEAPONCLEFTBOYWONDER_H
#define GAME_AWEAPONCLEFTBOYWONDER_H

#include "game/ATimmyWeapon.h"

class AAnimatableObject;
class AGeneralTuning;
class AMissileEffect;
class ATeamFunctorView;

// Timmy's Cleft the Boy Chin Wonder weapon (0x48 bytes, constructor
// AWeaponCleftBoyWonder::AWeaponCleftBoyWonder made by ATimmy): the "timmychin" model, a shot
// helper, and four trail effects ("fx_ttchintrail") shown for a moment after each of
// the attacks (the two combo hits, the slam and the chin shot). Its unit is
// src/game/AWeaponCleftBoyWonder.cpp.
class AWeaponCleftBoyWonder : public ATimmyWeapon {
    TDECLARE_CLASS();

public:
    AWeaponCleftBoyWonder();
    virtual ~AWeaponCleftBoyWonder();

    virtual TINT GetWeaponType();                                     // slot 4: 0xE
    // Advances the shot and the trails while the weapon is out.
    virtual void Update(TFLOAT a_fDeltaTime);                  // slot 5
    // Hits what is in front during the slam or the first two combo hits.
    // (Not matched yet: the last call's f1 and r5 moves are swapped.)
    virtual void Fire(const TVector4 &a_rVec, TBOOL a_bUnk); // slot 6
    virtual void AttachTo(void *a_pUnk);                               // slot 14
    // Takes the weapon out (1) or puts it away (0, hides the trails).
    virtual void SetFiring(TINT a_iUnk);                                // slot 15
    virtual void *GetWeaponModel();                                          // slot 16

    // Shows trail a_iIndex (0-3) for a moment.
    void ShowTrail(TINT a_iIndex);
    void UpdateTrails(TFLOAT a_fDeltaTime);
    void PlaceTrail(TINT a_iIndex);
    // Fires the chin shot (AProjectileCleft) from the chin's finger bone.
    void FireChinShot();
    // Moves a_rcFrom onto the ground below or above it (two collision
    // searches straight up), into a_rOut.
    // (Not matched yet: the original's frame has one more vector slot.)
    void FindGround(const TVector4 &a_rcFrom, TVector4 &a_rOut);

    TINT m_bOut;                         // 0x10: SetFiring's argument
    AAnimatableObject *m_pChin;          // 0x14: "timmychin"
    AGeneralTuning *m_pPlayerData;         // 0x18: AGameplayData's 0x20
    TINT m_iFingerBone;                  // 0x1C: "c_chin_finger02"
    AMissileEffect *m_pShot;               // 0x20
    TRef<AModelInstance> m_aTrails[4];   // 0x24: "fx_ttchintrail"
    TFLOAT m_afTrailTimes[4];            // 0x34
    ATeamFunctorView *m_pRayCallback;              // 0x44
};

#endif

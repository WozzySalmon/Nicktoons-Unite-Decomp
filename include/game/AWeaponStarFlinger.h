#ifndef GAME_AWEAPONSTARFLINGER_H
#define GAME_AWEAPONSTARFLINGER_H

#include "game/ATimmyWeapon.h"

class AAnimatableObject;

// Timmy's star flinger (0x34 bytes): two powerup-data objects (the Wanda and
// Cosmo parts), the current state, five animation/joint indices and the last
// attack's parameter. Its unit is src/game/AWeaponStarFlinger.cpp.
// The inherited virtual functions keep their parents' slot names; the last
// slot is this class's own and is named after its address.
class AWeaponStarFlinger : public ATimmyWeapon {
    TDECLARE_CLASS();

public:
    AWeaponStarFlinger();
    virtual ~AWeaponStarFlinger();

    virtual TINT GetWeaponType();                                  // slot 4
    virtual void Update(TFLOAT a_fDeltaTime);               // slot 5
    virtual void Fire(const TVector4 &a_rVec, TBOOL a_bUnk); // slot 6
    virtual void StopCharge();                                  // slot 10
    virtual void SetVisible(TBOOL a_bUnk);                      // slot 11
    virtual void AttachTo(void *a_pUnk);                            // slot 14
    virtual void SetFiring(TINT a_iUnk);                             // slot 15
    virtual void *GetWeaponModel();                                       // slot 16
    virtual void UpdateAttachments();                                        // slot 17
    virtual TVector4 GetMuzzlePosition();                                    // slot 18
    virtual void StartCharge();                                  // slot 19

    void DestroyModels();
    void CreateModels();
    void SetFairyScale(TFLOAT a_fValue);
    void AttachToBone(AAnimatableObject *a_pData, TINT a_iIndex);
    void SetFlingerState(TINT a_iState);

    TINT m_iState;                // 0x10
    AAnimatableObject *m_pHolder;  // 0x14: the holder passed to AttachTo
    AAnimatableObject *m_pWanda;  // 0x18
    AAnimatableObject *m_pCosmo;  // 0x1C
    TINT m_iCosmoBone;                // 0x20
    TINT m_iHandBone;                // 0x24
    TINT m_iFlingerBone;                // 0x28
    TINT m_iSpineBone;                // 0x2C
    TINT m_iNozzleBone;                // 0x30
}; // 0x34

#endif

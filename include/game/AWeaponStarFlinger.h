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

    virtual TINT Unk7F18BA04();                                  // slot 4
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);               // slot 5
    virtual void Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk); // slot 6
    virtual void Unk7F18BA1C();                                  // slot 10
    virtual void Unk7F18B490(TBOOL a_bUnk);                      // slot 11
    virtual void Unk64(void *a_pUnk);                            // slot 14
    virtual void Unk68(TINT a_iUnk);                             // slot 15
    virtual void *Unk6C();                                       // slot 16
    virtual void Unk70();                                        // slot 17
    virtual TVector4 Unk74();                                    // slot 18
    virtual void Unk7F19C510();                                  // slot 19

    void Unk7F19B98C();
    void Unk7F19B424();
    void Unk7F19BAB0(TFLOAT a_fValue);
    void Unk7F19C074(AAnimatableObject *a_pData, TINT a_iIndex);
    void Unk7F19C320(TINT a_iState);

    TINT m_iState;                // 0x10
    AAnimatableObject *m_pUnk14;  // 0x14: the holder passed to Unk64
    AAnimatableObject *m_pUnk18;  // 0x18
    AAnimatableObject *m_pUnk1C;  // 0x1C
    TINT m_iUnk20;                // 0x20
    TINT m_iUnk24;                // 0x24
    TINT m_iUnk28;                // 0x28
    TINT m_iUnk2C;                // 0x2C
    TINT m_iUnk30;                // 0x30
}; // 0x34

#endif

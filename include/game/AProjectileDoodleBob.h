#ifndef GAME_APROJECTILEDOODLEBOB_H
#define GAME_APROJECTILEDOODLEBOB_H

#include "game/AProjectile.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F12ACFC.h"
#include "game/TUnk7F17BA28Vector.h"
#include "toshi/T2DynamicVector.h"
#include "game/TUnk8019599C.h"

// A 0xC0-byte projectile named by the unit's "AProjectileDoodleBob" string.
// It flies towards DoodleBob, turns towards a pressure switch when it finds
// one, and bounces off the world and the player. The virtual slots after
// AProjectile's ten are from the unit's vtable (lbl_8008B2C8).
class AProjectileDoodleBob : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileDoodleBob();
    virtual ~AProjectileDoodleBob();

    virtual void Unk03(TFLOAT a_fDeltaTime);
    virtual void Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk11(void *a_pThrower);

    void Unk7F17BCF0();
    void Unk7F17C86C();
    void Unk7F17CC1C(TVector4 &a_rVelocity, const TVector4 &a_rcDirection, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime);
    void Unk7F17CCCC(TVector4 &a_rVelocity, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime);
    void Unk7F17CF94(TVector4 &a_rVelocity, TFLOAT a_fAcceleration, TFLOAT a_fDeltaTime);
    void Unk7F17CFA4();
    void Unk7F17D00C(TVector4 &a_rVelocity, const TVector4 &a_rcTarget);
    TBOOL Unk7F17D104(TVector4 &a_rOut, TFLOAT a_fUnk);
    ANTWorldEntity *Unk7F17D584(T2DynamicVector<ANTWorldEntity *> *a_pVector);
    void Unk7F17D768();
    void Unk7F17D9FC();
    void Unk7F17DA14(TFLOAT a_fDeltaTime);
    // Inline: its out-of-line copy was removed by the original linker.
    void SetFlagBit(TINT a_iIndex, TINT a_iBit) TSTRIPPED;

    AAnimatableObject *m_pAnim40; // 0x40
    TUnk7F022F6C *m_pAnim44; // 0x44
    TUnk7F022F6C *m_pAnim48; // 0x48
    TUnk7F022F6C *m_pAnim4C; // 0x4C
    void *m_pUnk50;          // 0x50: the entity that threw it (Unk11)
    TFLOAT m_fUnk54;         // 0x54
    TUINT8 m_aUnk58[8];      // 0x58
    TVector4 m_vUnk60;       // 0x60
    TVector4 m_vUnk70;       // 0x70
    TFLOAT m_fUnk80;         // 0x80
    TINT m_iUnk84;           // 0x84
    TUnk7F12ACFC *m_pUnk88;  // 0x88
    TUINT8 m_aUnk8C[4];      // 0x8C
    TVector4 m_vUnk90;       // 0x90
    TVector4 m_vUnkA0;       // 0xA0
    TFLOAT m_fUnkB0;         // 0xB0
    TINT m_aiFlagsB4[2];     // 0xB4
    TUINT8 m_aUnkBC[4];      // 0xBC
};

inline void AProjectileDoodleBob::SetFlagBit(TINT a_iIndex, TINT a_iBit) { m_aiFlagsB4[a_iIndex] |= a_iBit; }

// GCC emits the class's inline functions after the static initialiser.
inline void AProjectileDoodleBob::Unk11(void *a_pThrower) { m_pUnk50 = a_pThrower; }

#endif

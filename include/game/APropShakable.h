#ifndef GAME_APROPSHAKABLE_H
#define GAME_APROPSHAKABLE_H

#include "game/AWorldPropAnimated.h"
#include "game/ANTWorldEntity.h"
#include "game/AEntityParamList.h"
#include "game/AShakableSpawn.h"
#include "toshi/T2DynamicVector.h"

class AEntityParams;
class AShakableEnemy;
class ANamedAnimation;

// A shakable world prop (0x1D0 bytes, 16-aligned). It builds pickups from the
// "Target" property when a player reaches it and hands them the player's
// position and rotation. The code is in src/game/APropShakable.cpp.
class APropShakable : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropShakable();
    virtual ~APropShakable(); // slot 1: fn_7F16A3DC

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: fn_7F16A9A8
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33: fn_7F16A9E8
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34: fn_7F16A584
    virtual void PostCreate(); // slot 35: fn_7F16A890
    virtual TINT IsDead(); // slot 45: fn_7F16B2A8
    virtual TBOOL IsAttackableProp(); // slot 47: fn_7F16B2A0
    virtual TINT Unk7F16B2D0(); // slot 84
    virtual ANTWorldEntity *GetListener(); // slot 85
    virtual TBOOL ClaimBy(ANTWorldEntity *a_pTarget); // slot 86

    void CreateAnimations(); // fn_7F16AE70
    // Stand-in for the empty string the original keeps just after
    // "bad_alloc" (an inline member whose caller was linked away).
    const TCHAR *UnkStripped() TSTRIPPED;
    void LoadTargets(AEntityParams *a_pProperties); // fn_7F16A690

    ANamedAnimation *m_pShakeAnimation;            // 0x170: the named animation
    TPString8 m_strType;              // 0x174: "Type"
    TINT m_iNoOfPickups;                     // 0x178: "NoOfPickups"
    TINT m_iShaking;                     // 0x17C
    ANTWorldEntity *m_pListener;          // 0x180
    T2DynamicVector<AShakableSpawn> m_oVector; // 0x184..0x19B
    AShakableEnemy *m_apSpawnedEnemies[3];        // 0x19C..0x1A7: the enemies it spawned
    TFLOAT m_fShakeTime;                   // 0x1A8
    TINT m_iNumSpawned;                     // 0x1AC
    TINT m_iNumToSpawn;                     // 0x1B0
    TPString8 m_strParticleSystemType;              // 0x1B4: "ParticleSystemType"
    TINT m_iWasShaken;                     // 0x1B8
    TINT m_iTriggerOnce;                     // 0x1BC: "TriggerOnce"
    TINT m_iPickupType; // 0x1C0: the pickup type; its high byte is copied into each record
    TUINT8 m_aUnk1C4[0xC];              // 0x1C4..0x1CF
};

inline TBOOL APropShakable::IsAttackableProp() { return TTRUE; }
inline TINT APropShakable::IsDead()
{
    return (m_iWasShaken != 0 && m_iTriggerOnce != 0) ? 1 : 0;
}
inline TINT APropShakable::Unk7F16B2D0() { return m_iShaking; }
inline ANTWorldEntity *APropShakable::GetListener() { return m_pListener; }

inline const TCHAR *APropShakable::UnkStripped() { return ""; }
#endif

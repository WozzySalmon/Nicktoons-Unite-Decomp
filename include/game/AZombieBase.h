#ifndef GAME_AZOMBIEBASE_H
#define GAME_AZOMBIEBASE_H
class AAnimationBreakpoint;

#include "game/ANTCharEntity.h"
#include "toshi/TPString8.h"

class AAnimationBreakpointFrame;
class AGhost;
class TUnk7F1E5D34;

// The enemy a zombie spawns when its ghost leaves, with its pickups (read
// from the zombie's level properties).
struct AZombieBaseSpawn {
    AZombieBaseSpawn()
    {
        m_iType = -1;
        m_iMaxPickups = m_iMinPickups = 1;
    }

    TINT m_iType;        // 0x0: the class index (TUnk80195AE0), or -1 for none
    TINT m_iMinPickups;  // 0x4: "MinPickups"
    TINT m_iMaxPickups;  // 0x8: "MaxPickups"
    TINT8 m_cPickupType; // 0xC: "PickupType"
};

// AZombieBase (0x340 bytes), the parent of the zombies (AZombieMale,
// AZombieFemale, AZombieFemale2). A ghost can possess it (m_pGhost); it can
// summon up to four ghosts of its own and, from its level properties, spawn
// an enemy (m_oSpawn) when a possessing ghost leaves. Its main vtable is
// _vt.11AZombieBase; tools/vtdiff.py against _vt.13ANTCharEntity
// gives the overrides below and one new slot, 145. The code is in
// src/game/AZombieBase.cpp.
class AZombieBase : public ANTCharEntity {
    TDECLARE_CLASS();

public:
    TSTRIPPED AZombieBase();
    // Defined first: the inline virtual functions below call it.
    TBOOL IsPossessed() const TSTRIPPED;

    AZombieBase(const TPString8 &a_rName);
    virtual ~AZombieBase();

    virtual void Tick(TFLOAT a_fDeltaTime);                                // slot 11
    virtual void SetState(TINT a_iState, TFLOAT a_fTime);                      // slot 25
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F1A4FF8"); // slot 33
    virtual void ProcessParams(class AEntityParams *a_pProperties);                   // slot 34
    virtual void PostCreate();                                                   // slot 35
    virtual TINT IsDead();                                                   // slot 45
    // TTRUE while a ghost possesses it or it has an enemy to spawn.
    virtual TBOOL Unk7F0846BC();                                                  // slot 52
    virtual TFLOAT Unk7F07FA60();                                                 // slot 110
    virtual TINT CanBeControlled();                                                   // slot 111
    virtual void PlayStateAnimation(TINT a_iUnk);                                        // slot 133
    virtual void *CreateBehaviour();                                                  // slot 134
    virtual void CreateSchedule();                                                   // slot 136
    virtual void OnAnimationBreakpoint(class AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime);                                // slot 141
    virtual TINT Unk7F1A6650();                                                   // slot 145

    // Reads the first entry of the property list: the enemy to spawn and its
    // pickups ("MinPickups", "MaxPickups", "Target", "PickupType").
    void LoadSpawnParams(class AEntityParams *a_pProperties);
    // Sets the possessing ghost (TNULL when it leaves).
    void SetGhost(ANTCharEntity *a_pGhost);
    // Starts a stun for the given hit type; TTRUE if it is stunned.
    TBOOL StartStun(TINT a_iType);
    // TTRUE when it may summon its ghosts now.
    TBOOL CanSummonNow();
    // TTRUE if one more ghost (two with an enemy to spawn) fits.
    TBOOL HasRoomForGhosts();
    // Summons one or two ghosts beside it.
    void SummonGhosts() __asm__("fn_7F1A5914");
    // TTRUE if nothing blocks the two points beside it.
    TBOOL IsSummonSpaceFree() __asm__("fn_7F1A5BB0");
    // Adds a summoned ghost to the first free place.
    void AddGhost(AGhost *a_pGhost);
    // Starts or ends the stun.
    void SetStunned(TBOOL a_bStunned);
    // Plays an animation unless it is playing (or restarts it).
    TBOOL PlayZombieAnimation(const TPString8 &a_rName, TBOOL a_bRestart);
    // Reserves the zombie for one of its ghosts; TTRUE if a_pGhost has it.
    TBOOL Reserve(ANTCharEntity *a_pGhost);
    // Frees the reservation of a_pGhost.
    void Unreserve(ANTCharEntity *a_pGhost);

    // Stand-in for a member removed by the linker: its -1.0f is in this
    // unit's .rodata (0x80092F50) but no retained code uses it.
    static TSTRIPPED TFLOAT StrippedNegOne();

    ANTCharEntity *m_pUnk2E0; // 0x2E0: the ghost it is reserved for
    TFLOAT m_fUnk2E4;         // 0x2E4: the time before the next fidget
    TFLOAT m_fUnk2E8;         // 0x2E8: the time before the next summon
    TFLOAT m_fUnk2EC;         // 0x2EC: the ghost tests this time
    ANTCharEntity *m_pGhost;  // 0x2F0: the possessing ghost
    AZombieBaseSpawn m_oSpawn; // 0x2F4: the enemy to spawn
    TPString8 m_strTarget;    // 0x304
    TINT m_iUnk308;           // 0x308
    AGhost *m_apGhosts[4];    // 0x30C: its summoned ghosts
    TINT m_iNumGhosts;        // 0x31C
    TBOOL m_bUnk320;          // 0x320: the target was told
    ANTWorldEntity *m_pTarget; // 0x324
    TINT m_iUnk328;           // 0x328: stunned (fn_7F1A5FAC)
    TFLOAT m_fUnk32C;         // 0x32C: the stun time
    TFLOAT m_fUnk330;         // 0x330: the stun time left
    TUnk7F1E5D34 *m_pUnk334;  // 0x334: the stun effect
    TUINT8 m_aUnk338[8];      // 0x338..0x33F: not used in this unit
};

inline AZombieBase::AZombieBase()
{
}

inline TBOOL AZombieBase::IsPossessed() const { return m_oSpawn.m_iType != -1 || m_pGhost != TNULL; }

// The inline virtual functions, in the order the original emits them.
inline TINT AZombieBase::Unk7F1A6650() { return -1; }
inline TINT AZombieBase::CanBeControlled() { return IsPossessed() && m_iUnk328; }
inline TBOOL AZombieBase::Unk7F0846BC() { return IsPossessed(); }
inline TINT AZombieBase::IsDead() { return 0; }
inline TFLOAT AZombieBase::Unk7F07FA60() { return 2.5f; }

#endif

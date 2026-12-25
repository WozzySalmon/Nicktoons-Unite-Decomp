#ifndef GAME_ASHIELD_H
#define GAME_ASHIELD_H

#include "game/ANTWorldEntityAnimated.h"
#include "toshi/TRef.h"

class AShieldEffect;
class AAnimatableObject;
class AModelInstance;
class ANamedAnimation;

// AShield (0x180 bytes), the parent of the shields in this part of the
// game. Its main vtable, _vt.7AShield, differs from
// ANTWorldEntityAnimated's (_vt.22ANTWorldEntityAnimated) in slots 1, 11, 14, 22, 33 and
// 66, and adds six slots at 81-86 (tools/vtdiff.py). Only the members
// read by game/AShieldCrockerValve.cpp and game/AShieldInvulnerability.cpp
// are named.
class AShield : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AShield();
    // The shields' constructors call this base constructor
    // with their pooled name (passed on to ANTWorldEntityAnimated's
    // constructor), the glow effect's name, the value kept at 0x160 and the
    // float kept at 0x174.
    AShield(const TPString8 &a_rName, const TString8 &a_rEffectName, void *a_pOwner,
            TFLOAT a_fSize);
    ~AShield(); // slot 1: AShield::~AShield (renamed _._7AShield)

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66

    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82
    // Slot 83: AShieldDanny's override spawns an effect at the position,
    // facing the direction (r4, r5); the base ignores both.
    virtual void OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection); // slot 83
    virtual void SetPhase(TINT a_iPhase); // slot 84
    // AProjectileAirBlastGrenade tests the result of this slot.
    virtual TBOOL GetPhase(); // slot 85
    // Returns m_iShieldUp.
    virtual TBOOL IsUp(); // slot 86

    // Looks for one of the three effects at 0x150, by a word at its 0x14 or
    // by its byte at 0x8 (AShield::HasEffectFor and AShield::FindFreeEffect).
    TBOOL HasEffectFor(void *a_pUnk);
    AShieldEffect *FindFreeEffect();

    // The other functions defined in the unit.
    void CreateAnimations();
    void SetHumSound(TBOOL a_bSet);
    void UpdateHumSound();
    void FollowOwner();

    AShieldEffect *m_apEffects[3]; // 0x150, 0x154, 0x158
    TINT m_iShieldUp;              // 0x15C: 1 while a shield is up
    ANTWorldEntity *m_pProtected;  // 0x160: translation copied for slot 14
    TINT m_iPhase;              // 0x164
    TRef<AModelInstance> m_pModel168; // 0x168: the glow effect's model
    TINT m_iSound;              // 0x16C: its sound handle
    TINT m_iHumCue;              // 0x170: AShieldDoomsday sets it to 0xA0
    TFLOAT m_fSize;            // 0x174: set by the base constructor
    TUINT8 m_aUnk178[0x4];       // 0x178..0x17B
    ANamedAnimation *m_pAnimation;  // 0x17C: the named animation
};

// Inline in the header: ADoomsdayTrooper's slot 20 calls slot 86 on its
// member shield and the original inlines it there. The out-of-line copies
// come last in AShield's unit.
inline void AShield::SetPhase(TINT a_iPhase) { m_iPhase = a_iPhase; }
inline TINT AShield::GetPhase() { return m_iPhase; }
inline TBOOL AShield::IsUp() { return m_iShieldUp; }

#endif

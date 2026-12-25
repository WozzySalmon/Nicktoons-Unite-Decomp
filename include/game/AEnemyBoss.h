#ifndef GAME_AENEMYBOSS_H
#define GAME_AENEMYBOSS_H

#include "game/AEnemy.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ACharacterVoice.h"

class TPString8;
class TVector4;

// The base of the bosses (0x410 bytes), parent AEnemy: it keeps a small
// health value at 0x400, a HUD walk-bar at 0x404, a 0x20-byte helper at
// 0x408 and a flag at 0x40C. Its main vtable is _vt.10AEnemyBoss (AEnemy's
// 178 slots plus one), its table for ATriggerUtil _vt.10AEnemyBoss.12ATriggerUtil and its
// TObject table _vt.10AEnemyBoss.7TObject. The code is in src/game/AEnemyBoss.cpp.
class AEnemyBoss : public AEnemy {
    TDECLARE_CLASS();

public:
    AEnemyBoss(const TPString8 &a_rName);
    virtual ~AEnemyBoss(); // slot 1, and slot 1 of ATriggerUtil

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void UpdateVisibility(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TINT CanBeShrunk();                 // slot 40
    virtual TINT CanBeFrozen();                 // slot 56
    virtual void OnIceCubeBroken();                 // slot 59
    virtual void StartKnockback1();                 // slot 99
    virtual TINT CanBeControlled();                 // slot 111
    virtual void Reset(TINT a_iUnk);                 // slot 147
    virtual TINT Stun(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4); // slot 157
    virtual void JumpAwayFrom(const TVector4 &a_rcFrom);                 // slot 159
    virtual void SetLure(class ADoodleLure *a_pUnk);                 // slot 160
    virtual TINT HasLureStarted();                 // slot 161
    virtual void SetLureStarted(TBOOL a_bOn);                 // slot 162
    virtual TINT HasLureEnded();                 // slot 163
    virtual void SetLureEnded(TBOOL a_bOn);                 // slot 164
    virtual void ClearLure();                 // slot 165
    virtual void PutInPoofer();                 // slot 167
    virtual void ReleaseFromPoofer();                 // slot 168
    virtual void KnockDown();                 // slot 170
    virtual TFLOAT GetBossHealthFraction();              // slot 179

    // Non-virtual helpers (all before the static initialiser).
    void CreateVoice();
    TFLOAT GetNearestCharacterDistanceSq(const TVector4 &a_rPosition, TFLOAT a_fRadius);
    TBOOL UpdateBar();
    void SetHudElement(AHarvesterWalkBar *a_pElement);
    void SayMaybe(TINT a_iUnk, TINT a_iRange);
    void SetBossIdleCue(TINT a_iUnk);
    void SetIdleSound(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2);

    TFLOAT m_fBarDelay;         // 0x400: starts at -1.0
    AHarvesterWalkBar *m_pBossBar;  // 0x404
    ACharacterVoice *m_pVoice;  // 0x408
    TINT m_iIntroOver;           // 0x40C
};

#endif

#ifndef GAME_AENEMYBOSS_H
#define GAME_AENEMYBOSS_H

#include "game/AEnemy.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F0873E0.h"

class TPString8;
class TVector4;

// The base of the bosses (0x410 bytes), parent AEnemy: it keeps a small
// health value at 0x400, a HUD walk-bar at 0x404, a 0x20-byte helper at
// 0x408 and a flag at 0x40C. Its main vtable is lbl_8005D2D0 (AEnemy's
// 178 slots plus one), its table for ATriggerUtil lbl_8005D2B0 and its
// TObject table lbl_8005D878. The code is in src/game/AEnemyBoss.cpp.
class AEnemyBoss : public AEnemy {
    TDECLARE_CLASS();

public:
    AEnemyBoss(const TPString8 &a_rName);
    virtual ~AEnemyBoss(); // slot 1, and slot 1 of ATriggerUtil

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void UpdateVisibility(void *a_pUnk, TINT a_iCount); // slot 20
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TINT Unk7F084664();                 // slot 40
    virtual TINT Unk7F08470C();                 // slot 56
    virtual void Unk7F084718();                 // slot 59
    virtual void Unk7F07E24C();                 // slot 99
    virtual TINT CanBeControlled();                 // slot 111
    virtual void Unk7F0BCCC0(TINT a_iUnk);                 // slot 147
    virtual TINT Unk7F0BE9C8(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4); // slot 157
    virtual void Unk7F0BEBC0(const TVector4 &a_rcFrom);                 // slot 159
    virtual void Unk7F0BFCB8(class TUnk7F129738 *a_pUnk);                 // slot 160
    virtual TINT Unk7F0C0848();                 // slot 161
    virtual void Unk7F0C0860(TBOOL a_bOn);                 // slot 162
    virtual TINT Unk7F0C088C();                 // slot 163
    virtual void Unk7F0C08A4(TBOOL a_bOn);                 // slot 164
    virtual void Unk7F0BFD10();                 // slot 165
    virtual void Unk7F0BF248();                 // slot 167
    virtual void Unk7F0BF42C();                 // slot 168
    virtual void Unk7F0BECEC();                 // slot 170
    virtual TFLOAT Unk7F0C3D00();              // slot 179

    // Non-virtual helpers (all before the static initialiser).
    void Unk7F0C37D0();
    TFLOAT Unk7F0C3818(const TVector4 &a_rPosition, TFLOAT a_fRadius);
    TBOOL Unk7F0C3AE0();
    void Unk7F0C3B14(TUnk7F01C4FC *a_pElement);
    void Unk7F0C3BC8(TINT a_iUnk, TINT a_iRange);
    void Unk7F0C3BF4(TINT a_iUnk);
    void Unk7F0C3C08(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2);

    TFLOAT m_fUnk400;         // 0x400: starts at -1.0
    TUnk7F01C4FC *m_pUnk404;  // 0x404
    TUnk7F0873E0 *m_pUnk408;  // 0x408
    TINT m_iUnk40C;           // 0x40C
};

#endif

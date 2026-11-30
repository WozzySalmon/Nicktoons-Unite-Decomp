#ifndef GAME_AGHOSTBEHAVIOUR_H
#define GAME_AGHOSTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

class TUnk7F0AEBDCNode;

// Placeholder for the base of the ghost behaviours (0x130 bytes). Its own
// unit, game/Unk7F0D9524.cpp, is still original code; its constructor is
// fn_7F0D958C. Only the slots it overrides (tools/vtdiff.py against
// AEnemyBehaviour's vtable) and the functions this unit's code calls are
// declared here; the inherited slots come from AEnemyBehaviour.h.
class AGhostBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AGhostBehaviour() __asm__("fn_7F0D958C");
    void Unk7F0DAAB0() __asm__("fn_7F0DAAB0");

    virtual void Unk7F1B9C00() __asm__("fn_7F0D964C");                     // slot 11
    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F0D968C"); // slot 12
    virtual void Unk7F1B7760() __asm__("fn_7F0D98F0");                     // slot 14
    virtual TFLOAT Unk7F1B9C14() __asm__("fn_7F0DAD60");                   // slot 29
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F0D9E34"); // slot 33
    virtual TBOOL Unk7F1B9C28() __asm__("fn_7F0D9F94");                    // slot 34
    virtual void Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget) __asm__("fn_7F0DA0E4"); // slot 40
    virtual TBOOL Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk) __asm__("fn_7F0DA1E4"); // slot 60
    virtual TINT Unk7F0C35EC() __asm__("fn_7F0DA348");                     // slot 61
    virtual TFLOAT Unk7F0C35F4() __asm__("fn_7F0DAD70");                  // slot 62
    virtual void Unk7F0C1E2C(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F0D9F9C"); // slot 63
    virtual TINT Unk7F0C3610(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0DA00C"); // slot 65
    virtual void Unk7F0C1E6C() __asm__("fn_7F0DA084");                     // slot 66
    virtual void Unk7F0DA0C4() __asm__("fn_7F0DA0C4");                     // slot 67

    TINT m_iUnk120;       // 0x120
    void *m_pUnk124;       // 0x124
    TUINT8 m_aUnk128[0x8]; // 0x128..0x12F
};

#endif

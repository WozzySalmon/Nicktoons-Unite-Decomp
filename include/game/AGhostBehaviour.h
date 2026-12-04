#ifndef GAME_AGHOSTBEHAVIOUR_H
#define GAME_AGHOSTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/TUnk80195B28.h"
#include "game/AZombieBase.h"

class AEnemy;
class AGhostSchedule;
class TVector4;
class AZombieBehaviour;
class TUnk80195B28Inner;
class TUnk7F0DB188Target;
class TUnk7F0AEBDCNode;

// The behaviour of the ghosts (0x130 bytes), in
// src/game/AGhostBehaviour.cpp (was game/Unk7F0D9524.cpp). Its vtable is
// lbl_80064748: tools/vtdiff.py against AEnemyBehaviour's vtable lists the
// overrides below and the new slot 67. The class owns a target (a zombie or
// another world entity) at 0x124 and its pursuit state at 0x120.
class AGhostBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AGhostBehaviour();
    virtual ~AGhostBehaviour();

    virtual void Unk7F1B9C00(TINT a_iUnk);          // slot 11
    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk); // slot 12
    virtual void Unk7F1B7760();                     // slot 14
    virtual TFLOAT Unk7F1B9C14();                   // slot 29
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual TBOOL Unk7F1B9C28(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed); // slot 34
    virtual void Unk7F1B9C64(TUnk7F0AEBDCNode *a_pTarget); // slot 40
    virtual TBOOL Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk); // slot 60
    virtual TINT Unk7F0C35EC();                     // slot 61
    virtual TFLOAT Unk7F0C35F4();                  // slot 62
    virtual void Unk7F0C1E2C(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3); // slot 63
    virtual TINT Unk7F0C3610(TINT a_iUnk1, TINT a_iUnk2); // slot 65
    virtual void Unk7F0C1E6C();                     // slot 66
    // Slot 67: AGhost's slot 179 passes its own arguments on; this ignores them.
    virtual void Unk7F0DA0C4(TINT a_iUnk1, TINT a_iUnk2, const TVector4 *a_pVector); // slot 67

    AEnemy *Unk7F0D9640();
    void Unk7F0D9A58();
    void Unk7F0D9CF4();
    void Unk7F0DA3AC(TVector4 &a_rOut);
    TINT Unk7F0DA5FC(TFLOAT a_fDistance);
    TINT Unk7F0DA7B8();
    void Unk7F0DA148();
    void Unk7F0DAAB0();
    TBOOL Unk7F0DAB34(void *a_pEntity);
    TBOOL Unk7F0DABB8(void *a_pEntity);

    TINT m_iUnk120;       // 0x120: pursuit state (0, 1 or 2)
    void *m_pUnk124;      // 0x124: the target entity
    TUINT8 m_aUnk128[0x8]; // 0x128..0x12F
};

// The two inline slots and the inline destructor, emitted after the static
// initialiser (like the original's fn_7F0DAD30/AD60/AD70).
inline AGhostBehaviour::~AGhostBehaviour() {}
inline TFLOAT AGhostBehaviour::Unk7F1B9C14() { return TUnk80195B28::ms_pSingleton->m_pUnk0->m_fUnkC; }
inline TFLOAT AGhostBehaviour::Unk7F0C35F4() { return 1.3f; }

// Functions of other units, called by this one (their names are their
// addresses until their own code is decompiled).
void Unk7F1A63CC(void *a_pTarget, void *a_pOwner) __asm__("fn_7F1A63CC");
void Unk7F1A54C0(void *a_pTarget, void *a_pOwner) __asm__("fn_7F1A54C0");
TBOOL Unk7F1A6350(void *a_pTarget, void *a_pOwner) __asm__("fn_7F1A6350");
void *Unk7F0C1308(TINT a_iUnk) __asm__("fn_7F0C1308");

#endif

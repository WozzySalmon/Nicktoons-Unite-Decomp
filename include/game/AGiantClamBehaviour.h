#ifndef GAME_AGIANTCLAMBEHAVIOUR_H
#define GAME_AGIANTCLAMBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AGiantClam.h"

// The giant clam's enemy behaviour (0x120 bytes, like its parent). Its
// slot-14 override chooses one of the schedules in AGiantClamSchedule from
// the target's height, distance and bearing. The names and slots come from
// tools/vtdiff.py against AEnemyBehaviour's vtable; the body is in
// src/game/AGiantClamBehaviour.cpp.
class AGiantClamBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AGiantClamBehaviour();
    virtual ~AGiantClamBehaviour();

    virtual void Unk7F1B7760(); // slot 14
    virtual T2GenericDList::Node *Unk7F1B9280(); // slot 22
    virtual TINT Unk7F1B833C(ANTCharEntity *a_pEntity); // slot 27
    virtual TFLOAT Unk7F1B9C14(); // slot 29: inline, after the static initialiser
    virtual void Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk); // slot 35: inline, empty
    virtual void Unk7F1B9C6C(); // slot 41
    // AEnemyBehaviour's slot-40 implementation, called directly: it stores
    // its r4 argument at 0xC4.
    void Unk7F0C3618(void *a_pUnk) __asm__("fn_7F0C3618");
    virtual TINT Unk7F1B91EC(ANTCharEntity *a_pEntity); // slot 42

    // Stand-ins for inline functions whose data the original linker left in
    // this unit's .rodata: the empty string before "[ERROR] ..." and the
    // -1.0f after slot 22's constants.
    const TCHAR *UnkStrippedEmpty() TSTRIPPED;
    TFLOAT UnkStrippedFloat() TSTRIPPED;
};

inline const TCHAR *AGiantClamBehaviour::UnkStrippedEmpty() { return ""; }

inline TFLOAT AGiantClamBehaviour::UnkStrippedFloat() { return -1.0f; }

#endif

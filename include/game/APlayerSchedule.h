#ifndef GAME_APLAYERSCHEDULE_H
#define GAME_APLAYERSCHEDULE_H

#include "toshi/TObject.h"

// Placeholder for APlayerSchedule (0x60 bytes) and its parent AAISchedule,
// for the derived schedules. Only what game/AJimmySchedule.cpp shows is declared:
// the base constructor and destructor, its TClass, and the 14 virtual slots
// after TObject's GetClass, Delete and destructor. Names for the first seven
// of those slots are the ones already used in ANTEntityComponent.h; the rest
// are numbered after their slot (Unk11 is slot 10, and so on). The code is in
// src/game/Unk7F0B2868.cpp and src/game/Unk7F1C01DC.cpp.
// The TClass objects give the real chain: AAISchedule (0x40 bytes) derives
// from AAISchedulePure (0x18, no runtime), which derives from
// ANTEntityComponent: the first seven slots here are ANTEntityComponent's
// functions. Deriving from ANTEntityComponent.h's class would make this
// unit write local copies of its inline virtual functions, so AAISchedule
// derives from TObject here and lists the slots itself.
class AAISchedule : public TObject {
public:
    virtual ~AAISchedule();
    static TClass ms_oClass;
};

class APlayerSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~APlayerSchedule() {}

    APlayerSchedule() __asm__("fn_7F0B2A40");

    virtual void SetUnk10(TINT a_iUnk) __asm__("fn_7F0BB474");
    virtual void Unk5() __asm__("fn_7F0BB47C");
    virtual void Unk6() __asm__("fn_7F0BB480");
    virtual void Unk7() __asm__("fn_7F0BB484");
    virtual void Unk8() __asm__("fn_7F1C18EC");
    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F1C0968");
    virtual void Unk10() __asm__("fn_7F0BB490");
    virtual void Unk11() __asm__("fn_7F0B46E4");
    virtual void Unk12() __asm__("fn_7F1C1548");
    virtual void Unk13() __asm__("fn_7F1C168C");
    virtual void Unk14() __asm__("fn_7F0B2AFC");
    virtual void Unk15() __asm__("fn_7F0B2B6C");
    virtual TBOOL Unk16(TINT a_iUnk) __asm__("fn_7F0B2D30");
    virtual void Unk17() __asm__("fn_7F0B3708");
};

#endif

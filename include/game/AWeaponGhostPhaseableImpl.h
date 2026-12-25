#ifndef GAME_AWEAPONGHOSTPHASEABLEIMPL_H
#define GAME_AWEAPONGHOSTPHASEABLEIMPL_H

// Placeholders for the engine objects used by game/AWeaponGhostPhaseable.cpp.
// Their units are still the original's code, so their functions keep their
// addresses' names.

#include "game/AModelManager.h"


// g_pModelManager is a pointer to the model manager at AApplication+0x40.
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

// The vtable slots of the 8-byte object the weapon creates for its ghost
// form: seven functions, then the deleting destructor (fn_7F069904) in slot 7.
class ATeamFunctorViewBase {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual ~ATeamFunctorViewBase();
};

// The object itself: its constructor is out of line (fn_7F069724), and the
// vptr is at 0 because the virtual functions are inherited.
class ATeamFunctorView : public ATeamFunctorViewBase {
public:
    ATeamFunctorView() __asm__("__12ATeamFunctor");

    TINT m_iGhostly; // 0x4
};

#endif

#ifndef GAME_AFRIENDENTITY_H
#define GAME_AFRIENDENTITY_H

#include "game/ANTCharEntity.h"

class TPString8;

// Placeholder for AFriendEntity (a character entity), whose unit,
// game/Unk7F076214.cpp, is not decompiled yet. Slots 145-147 are not used
// here; slot 148 is called by ASanyEscortSchedule when the friend is the
// Sandy the escort follows.
class AFriendEntity : public ANTCharEntity {
public:
    static TClass ms_oClass;
    AFriendEntity();
    // The unit's constructor passes the pooled name to fn_7F076450.
    AFriendEntity(const TPString8 &a_rName) __asm__("fn_7F076450");
    virtual ~AFriendEntity();

    // Other units' functions called directly by ABikiniBottomRebelEntity.
    void Unk7F079494() __asm__("fn_7F079494");
    void Unk7F079564() __asm__("fn_7F079564");
    void Unk7F082720() __asm__("fn_7F082720");
    void Unk7F07A5C4(TINT a_iUnk) __asm__("fn_7F07A5C4");

    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
};

#endif

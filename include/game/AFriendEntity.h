#ifndef GAME_AFRIENDENTITY_H
#define GAME_AFRIENDENTITY_H

#include "game/ANTCharEntity.h"

// Placeholder for AFriendEntity (a character entity), whose unit,
// game/Unk7F076214.cpp, is not decompiled yet. Slots 145-147 are not used
// here; slot 148 is called by ASanyEscortSchedule when the friend is the
// Sandy the escort follows.
class AFriendEntity : public ANTCharEntity {
public:
    static TClass ms_oClass;
    AFriendEntity();

    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
};

#endif

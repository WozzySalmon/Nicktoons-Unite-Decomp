#ifndef GAME_TUNK7F028174_H
#define GAME_TUNK7F028174_H

#include "toshi/Defines.h"
#include "toshi/TDList.h"

// A 0x32C-byte polymorphic list node. Its key function and virtual
// functions are in game/AInputMap.cpp; the loading world (TUnk7F06A114)
// inlines the node's constructor and this class's empty destructor around
// its member at 0x218.
class TUnk7F028174 : public TGenericDList::TNode {
public:
    TBOOL Unk7F028164();
    void Unk7F02816C();
    virtual void Unk7F028170();
    virtual ~TUnk7F028174() {}

    TUINT8 m_aUnk08[0x320];    // 0x8
};

#endif

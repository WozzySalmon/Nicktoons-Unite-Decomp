#ifndef GAME_TUNK7F21C30C_H
#define GAME_TUNK7F21C30C_H

#include "toshi/TNodeList.h"

class TString8;
class TUnk7F221854;

// A list node that owns one particle-system object (0x10 bytes). Its
// destructor is inline, in game/Unk7F21C30C.cpp (the class TUnk7F221854 has
// two declarations, game/TUnk7F221854.h and game/TUnk7F226548.h, so this
// header names neither).
class TUnk7F21C30CNode : public TNodeList<TUnk7F21C30CNode>::TNode {
public:
    TUnk7F21C30CNode(TUnk7F221854 *a_pType) : m_pType(a_pType) {}
    inline ~TUnk7F21C30CNode();

    TUnk7F221854 *m_pType; // 0xC
};

// The list of particle-system types: one object of each of the seven
// particle-system classes. The code is in game/Unk7F21C30C.cpp; the effect
// loader (TUnk7F21D4E8::ReadLibrary) builds one on its stack.
class TUnk7F21C30C : public TNodeList<TUnk7F21C30CNode> {
public:
    TUnk7F21C30C();
    ~TUnk7F21C30C();

    // The particle-system object whose IsType accepts a_rName (TNULL if none).
    TUnk7F221854 *Find(const TString8 &a_rName);
};

#endif

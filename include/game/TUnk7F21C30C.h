#ifndef GAME_TUNK7F21C30C_H
#define GAME_TUNK7F21C30C_H

#include "toshi/TNodeList.h"

class TString8;
class AParticleSystemBase;

// A list node that owns one particle-system object (0x10 bytes). Its
// destructor is inline, in game/Unk7F21C30C.cpp (the class AParticleSystemBase has
// two declarations, game/AParticleSystemBase.h and game/ASplashParticles.h, so this
// header names neither).
class TUnk7F21C30CNode : public TNodeList<TUnk7F21C30CNode>::TNode {
public:
    TUnk7F21C30CNode(AParticleSystemBase *a_pType) : m_pType(a_pType) {}
    inline ~TUnk7F21C30CNode();

    AParticleSystemBase *m_pType; // 0xC
};

// The list of particle-system types: one object of each of the seven
// particle-system classes. The code is in game/Unk7F21C30C.cpp; the effect
// loader (AParticleManager::ReadLibrary) builds one on its stack.
class TUnk7F21C30C : public TNodeList<TUnk7F21C30CNode> {
public:
    TUnk7F21C30C();
    ~TUnk7F21C30C();

    // The particle-system object whose IsType accepts a_rName (TNULL if none).
    AParticleSystemBase *Find(const TString8 &a_rName);
};

#endif

#ifndef GAME_APARTICLESYSTEMTYPES_H
#define GAME_APARTICLESYSTEMTYPES_H

#include "toshi/TNodeList.h"

class TString8;
class AParticleSystemBase;

// A list node that owns one particle-system object (0x10 bytes). Its
// destructor is inline, in game/AParticleSystemTypes.cpp (the class AParticleSystemBase has
// two declarations, game/AParticleSystemBase.h and game/ASplashParticles.h, so this
// header names neither).
class AParticleSystemTypeNode : public TNodeList<AParticleSystemTypeNode>::TNode {
public:
    AParticleSystemTypeNode(AParticleSystemBase *a_pType) : m_pType(a_pType) {}
    inline ~AParticleSystemTypeNode();

    AParticleSystemBase *m_pType; // 0xC
};

// The list of particle-system types: one object of each of the seven
// particle-system classes. The code is in game/AParticleSystemTypes.cpp; the effect
// loader (AParticleManager::ReadLibrary) builds one on its stack.
class AParticleSystemTypes : public TNodeList<AParticleSystemTypeNode> {
public:
    AParticleSystemTypes();
    ~AParticleSystemTypes();

    // The particle-system object whose IsType accepts a_rName (TNULL if none).
    AParticleSystemBase *Find(const TString8 &a_rName);
};

#endif

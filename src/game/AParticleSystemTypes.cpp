// Unit 0x7F21C30C-0x7F21C73C: the list of particle-system types. It owns one
// object of each of the seven particle-system classes (ASplashParticles.h's
// family) and finds the one whose IsType accepts a name. The effect loader
// (AParticleManager::ReadLibrary in game/AParticleManager.cpp) builds one on its stack.
#include <new>
#include "toshi/TNodeList.h"
#include "game/ASplashParticles.h"

#include "game/AGenericParticles.h"
#include "game/AMilkParticles.h"
#include "game/ASmokeParticles.h"
#include "game/ABoneRibbonParticles.h"
#include "game/AParticleSystemTypes.h"

inline AParticleSystemTypeNode::~AParticleSystemTypeNode()
{
    delete m_pType;
    m_pType = TNULL;
}

AParticleSystemTypes::AParticleSystemTypes()
{
    InsertTail(new AParticleSystemTypeNode(new AGenericParticles));
    InsertTail(new AParticleSystemTypeNode(new AMilkParticles));
    InsertTail(new AParticleSystemTypeNode(new ASmokeParticles));
    InsertTail(new AParticleSystemTypeNode(new ASplashParticles));
    InsertTail(new AParticleSystemTypeNode(new ARibbonParticles));
    InsertTail(new AParticleSystemTypeNode(new ABoneRibbonParticles));
    InsertTail(new AParticleSystemTypeNode(new AInterpRibbonParticles));
}

AParticleSystemTypes::~AParticleSystemTypes()
{
}

AParticleSystemBase *AParticleSystemTypes::Find(const TString8 &a_rName)
{
    for (Iterator it = Begin(); it != End(); it++) {
        if (it->m_pType && it->m_pType->IsType(a_rName))
            return it->m_pType;
    }
    return TNULL;
}

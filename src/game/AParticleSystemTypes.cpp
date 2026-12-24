// Unit 0x7F21C30C-0x7F21C73C: the list of particle-system types. It owns one
// object of each of the seven particle-system classes (ASplashParticles.h's
// family) and finds the one whose IsType accepts a name. The effect loader
// (AParticleManager::ReadLibrary in game/AParticleManager.cpp) builds one on its stack.
#include <new>
#include "toshi/TNodeList.h"
#include "game/ASplashParticles.h"

// The other particle-system classes, as far as this unit needs them (their
// own units declare them in full): the constructor, the size and the
// overrides of the base's pure virtual functions.
#define PARTICLE_TYPE_OVERRIDES                    \
    virtual void InitParticles();                          \
    virtual TBOOL Update(TFLOAT a_fDelta);          \
    virtual void Render();                          \
    virtual TBOOL IsType(const TString8 &a_rName); \
    virtual AParticleSystemBase *Create();                \
    virtual TINT GetType();

class AGenericParticles : public AParticleSystemBase {
public:
    AGenericParticles();
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0x1E0 - 0x30];
};

class AMilkParticles : public AParticleSystemBase {
public:
    AMilkParticles() __asm__("__14AMilkParticles");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0x1C0 - 0x30];
};

class ASmokeParticles : public AParticleSystemBase {
public:
    ASmokeParticles() __asm__("__15ASmokeParticles");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0xC0 - 0x30];
};

class ARibbonParticles : public AParticleSystemBase {
public:
    ARibbonParticles() __asm__("__16ARibbonParticles");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0x90 - 0x30];
};

class ABoneRibbonParticles : public AParticleSystemBase {
public:
    ABoneRibbonParticles() __asm__("__20ABoneRibbonParticles");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0xC0 - 0x30];
};

class AInterpRibbonParticles : public AParticleSystemBase {
public:
    AInterpRibbonParticles() __asm__("__22AInterpRibbonParticles");
    PARTICLE_TYPE_OVERRIDES
    TUINT8 m_aUnk30[0xB0 - 0x30];
};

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

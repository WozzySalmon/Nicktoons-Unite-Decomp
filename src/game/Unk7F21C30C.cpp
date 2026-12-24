// Unit 0x7F21C30C-0x7F21C73C: the list of particle-system types. It owns one
// object of each of the seven particle-system classes (ASplashParticles.h's
// family) and finds the one whose IsType accepts a name. The effect loader
// (AParticleManager::ReadLibrary in game/Unk7F21C73C.cpp) builds one on its stack.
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

class TUnk7F2204E4 : public AParticleSystemBase {
public:
    TUnk7F2204E4() __asm__("__12TUnk7F2204E4");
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

#include "game/TUnk7F21C30C.h"

inline TUnk7F21C30CNode::~TUnk7F21C30CNode()
{
    delete m_pType;
    m_pType = TNULL;
}

TUnk7F21C30C::TUnk7F21C30C()
{
    InsertTail(new TUnk7F21C30CNode(new AGenericParticles));
    InsertTail(new TUnk7F21C30CNode(new TUnk7F2204E4));
    InsertTail(new TUnk7F21C30CNode(new ASmokeParticles));
    InsertTail(new TUnk7F21C30CNode(new ASplashParticles));
    InsertTail(new TUnk7F21C30CNode(new ARibbonParticles));
    InsertTail(new TUnk7F21C30CNode(new ABoneRibbonParticles));
    InsertTail(new TUnk7F21C30CNode(new AInterpRibbonParticles));
}

TUnk7F21C30C::~TUnk7F21C30C()
{
}

AParticleSystemBase *TUnk7F21C30C::Find(const TString8 &a_rName)
{
    for (Iterator it = Begin(); it != End(); it++) {
        if (it->m_pType && it->m_pType->IsType(a_rName))
            return it->m_pType;
    }
    return TNULL;
}

// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleEffectTrigger: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AParticleEffectTrigger : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticleEffectTrigger();

    AParticleEffectTrigger() __asm__("fn_7F123824");

    TUINT8 m_aUnk[0xd4];
};

TClass *AParticleEffectTrigger::GetClass() const { return &ms_oClass; }
TObject *AParticleEffectTrigger::CreateTObject() { return new AParticleEffectTrigger(); }
TObject *AParticleEffectTrigger::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AParticleEffectTrigger(); }
void AParticleEffectTrigger::InitialiseClass() {}
void AParticleEffectTrigger::DeinitialiseClass() {}
TClass AParticleEffectTrigger::ms_oClass("AParticleEffectTrigger", &ANTWorldEntity::ms_oClass, AParticleEffectTrigger::CreateTObject, AParticleEffectTrigger::CreateTObjectInPlace,
                       AParticleEffectTrigger::InitialiseClass, AParticleEffectTrigger::DeinitialiseClass, 0x10000,
                       sizeof(AParticleEffectTrigger), 16);

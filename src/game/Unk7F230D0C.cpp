// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleEmitSphere: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleEmitStrategy {
public:
    static TClass ms_oClass;
};

class AParticleEmitSphere {
    TDECLARE_CLASS();

public:
    AParticleEmitSphere() __asm__("fn_7F230D7C");

    TUINT8 m_aUnk[0x8];
};

TClass *AParticleEmitSphere::GetClass() const { return &ms_oClass; }
TObject *AParticleEmitSphere::CreateTObject() { return (TObject *)new AParticleEmitSphere(); }
TObject *AParticleEmitSphere::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleEmitSphere(); }
void AParticleEmitSphere::InitialiseClass() {}
void AParticleEmitSphere::DeinitialiseClass() {}
TClass AParticleEmitSphere::ms_oClass("AParticleEmitSphere", &AParticleEmitStrategy::ms_oClass, AParticleEmitSphere::CreateTObject, AParticleEmitSphere::CreateTObjectInPlace,
                       AParticleEmitSphere::InitialiseClass, AParticleEmitSphere::DeinitialiseClass, 0x10000,
                       sizeof(AParticleEmitSphere), 4);

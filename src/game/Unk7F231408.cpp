// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AParticleEmitter and AParticleEmitterType: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleEmitter {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x1c];
};

class AParticleEmitterType {
    TDECLARE_CLASS();

public:
    AParticleEmitterType() __asm__("fn_7F23149C");

    TUINT8 m_aUnk[0xec];
};

TDEFINE_CLASS_NORUNTIME(AParticleEmitter, TObject, 0x10000, 1);

TClass *AParticleEmitterType::GetClass() const { return &ms_oClass; }
TObject *AParticleEmitterType::CreateTObject() { return (TObject *)new AParticleEmitterType(); }
TObject *AParticleEmitterType::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleEmitterType(); }
void AParticleEmitterType::InitialiseClass() {}
void AParticleEmitterType::DeinitialiseClass() {}
TClass AParticleEmitterType::ms_oClass("AParticleEmitterType", &TObject::ms_oClass, AParticleEmitterType::CreateTObject, AParticleEmitterType::CreateTObjectInPlace,
                       AParticleEmitterType::InitialiseClass, AParticleEmitterType::DeinitialiseClass, 0x10000,
                       sizeof(AParticleEmitterType), 16);

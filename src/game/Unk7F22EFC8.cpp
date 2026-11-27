// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleEmitBox: the TClass object, GetClass, the functions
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

class AParticleEmitBox {
    TDECLARE_CLASS();

public:
    AParticleEmitBox() __asm__("fn_7F22F038");

    TUINT8 m_aUnk[0x18];
};

TClass *AParticleEmitBox::GetClass() const { return &ms_oClass; }
TObject *AParticleEmitBox::CreateTObject() { return (TObject *)new AParticleEmitBox(); }
TObject *AParticleEmitBox::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleEmitBox(); }
void AParticleEmitBox::InitialiseClass() {}
void AParticleEmitBox::DeinitialiseClass() {}
TClass AParticleEmitBox::ms_oClass("AParticleEmitBox", &AParticleEmitStrategy::ms_oClass, AParticleEmitBox::CreateTObject, AParticleEmitBox::CreateTObjectInPlace,
                       AParticleEmitBox::InitialiseClass, AParticleEmitBox::DeinitialiseClass, 0x10000,
                       sizeof(AParticleEmitBox), 4);

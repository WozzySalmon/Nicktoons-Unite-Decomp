// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticle: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticle : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticle();

    AParticle() __asm__("fn_7F22C198");

    TUINT8 m_aUnk[0x7c];
};

TClass *AParticle::GetClass() const { return &ms_oClass; }
TObject *AParticle::CreateTObject() { return (TObject *)new AParticle(); }
TObject *AParticle::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticle(); }
void AParticle::InitialiseClass() {}
void AParticle::DeinitialiseClass() {}
TClass AParticle::ms_oClass("AParticle", &TObject::ms_oClass, AParticle::CreateTObject, AParticle::CreateTObjectInPlace,
                       AParticle::InitialiseClass, AParticle::DeinitialiseClass, 0x10000,
                       sizeof(AParticle), 16);

AParticle::~AParticle() {}

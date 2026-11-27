// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AParticleSystemCreateData, AParticleSystemType and AParticleSystemGeneric: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleSystemCreateData : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticleSystemCreateData();

    TUINT8 m_aUnk[0x3c];
};

class AParticleSystemType {
    TDECLARE_CLASS();

public:
    AParticleSystemType() __asm__("fn_7F22C674");

    TUINT8 m_aUnk[0x11c];
};

class AParticleSystemGeneric {
    TDECLARE_CLASS();

public:
    AParticleSystemGeneric() __asm__("fn_7F22C8D4");

    TUINT8 m_aUnk[0x19c];
};

TDEFINE_CLASS_NORUNTIME(AParticleSystemCreateData, TObject, 0x10000, 1);

AParticleSystemCreateData::~AParticleSystemCreateData() {}

TClass *AParticleSystemType::GetClass() const { return &ms_oClass; }
TObject *AParticleSystemType::CreateTObject() { return (TObject *)new AParticleSystemType(); }
TObject *AParticleSystemType::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleSystemType(); }
void AParticleSystemType::InitialiseClass() {}
void AParticleSystemType::DeinitialiseClass() {}
TClass AParticleSystemType::ms_oClass("AParticleSystemType", &TObject::ms_oClass, AParticleSystemType::CreateTObject, AParticleSystemType::CreateTObjectInPlace,
                       AParticleSystemType::InitialiseClass, AParticleSystemType::DeinitialiseClass, 0x10000,
                       sizeof(AParticleSystemType), 16);

TClass *AParticleSystemGeneric::GetClass() const { return &ms_oClass; }
TObject *AParticleSystemGeneric::CreateTObject() { return (TObject *)new AParticleSystemGeneric(); }
TObject *AParticleSystemGeneric::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleSystemGeneric(); }
void AParticleSystemGeneric::InitialiseClass() {}
void AParticleSystemGeneric::DeinitialiseClass() {}
TClass AParticleSystemGeneric::ms_oClass("AParticleSystemGeneric", &TObject::ms_oClass, AParticleSystemGeneric::CreateTObject, AParticleSystemGeneric::CreateTObjectInPlace,
                       AParticleSystemGeneric::InitialiseClass, AParticleSystemGeneric::DeinitialiseClass, 0x10000,
                       sizeof(AParticleSystemGeneric), 16);

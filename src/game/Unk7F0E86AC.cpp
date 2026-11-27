// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGoddardISD: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AGoddardISD : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AGoddardISD();

    AGoddardISD() __asm__("fn_7F0E8744");

    TUINT8 m_aUnk[0x4d4];
};

TClass *AGoddardISD::GetClass() const { return &ms_oClass; }
TObject *AGoddardISD::CreateTObject() { return new AGoddardISD(); }
TObject *AGoddardISD::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGoddardISD(); }
void AGoddardISD::InitialiseClass() {}
void AGoddardISD::DeinitialiseClass() {}
TClass AGoddardISD::ms_oClass("AGoddardISD", &AEnemy::ms_oClass, AGoddardISD::CreateTObject, AGoddardISD::CreateTObjectInPlace,
                       AGoddardISD::InitialiseClass, AGoddardISD::DeinitialiseClass, 0x10000,
                       sizeof(AGoddardISD), 16);

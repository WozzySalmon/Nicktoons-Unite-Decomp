// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleAgeTest: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleTest {
public:
    static TClass ms_oClass;
};

class AParticleAgeTest {
    TDECLARE_CLASS();

public:
    AParticleAgeTest() __asm__("fn_7F23801C");

    TUINT8 m_aUnk[0xc];
};

TClass *AParticleAgeTest::GetClass() const { return &ms_oClass; }
TObject *AParticleAgeTest::CreateTObject() { return (TObject *)new AParticleAgeTest(); }
TObject *AParticleAgeTest::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleAgeTest(); }
void AParticleAgeTest::InitialiseClass() {}
void AParticleAgeTest::DeinitialiseClass() {}
TClass AParticleAgeTest::ms_oClass("AParticleAgeTest", &AParticleTest::ms_oClass, AParticleAgeTest::CreateTObject, AParticleAgeTest::CreateTObjectInPlace,
                       AParticleAgeTest::InitialiseClass, AParticleAgeTest::DeinitialiseClass, 0x10000,
                       sizeof(AParticleAgeTest), 4);

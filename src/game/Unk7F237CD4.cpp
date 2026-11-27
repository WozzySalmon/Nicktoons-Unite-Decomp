// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleAgeFractionTest: the TClass object, GetClass, the functions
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

class AParticleAgeFractionTest {
    TDECLARE_CLASS();

public:
    AParticleAgeFractionTest() __asm__("fn_7F237D44");

    TUINT8 m_aUnk[0xc];
};

TClass *AParticleAgeFractionTest::GetClass() const { return &ms_oClass; }
TObject *AParticleAgeFractionTest::CreateTObject() { return (TObject *)new AParticleAgeFractionTest(); }
TObject *AParticleAgeFractionTest::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleAgeFractionTest(); }
void AParticleAgeFractionTest::InitialiseClass() {}
void AParticleAgeFractionTest::DeinitialiseClass() {}
TClass AParticleAgeFractionTest::ms_oClass("AParticleAgeFractionTest", &AParticleTest::ms_oClass, AParticleAgeFractionTest::CreateTObject, AParticleAgeFractionTest::CreateTObjectInPlace,
                       AParticleAgeFractionTest::InitialiseClass, AParticleAgeFractionTest::DeinitialiseClass, 0x10000,
                       sizeof(AParticleAgeFractionTest), 4);

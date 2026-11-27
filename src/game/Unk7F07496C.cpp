// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEntityAnimUnitTest: the TClass object, GetClass, the functions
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

class AEntityAnimUnitTest : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AEntityAnimUnitTest();

    AEntityAnimUnitTest() __asm__("fn_7F074C94");

    TUINT8 m_aUnk[0xc4];
};

TClass *AEntityAnimUnitTest::GetClass() const { return &ms_oClass; }
TObject *AEntityAnimUnitTest::CreateTObject() { return new AEntityAnimUnitTest(); }
TObject *AEntityAnimUnitTest::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AEntityAnimUnitTest(); }
void AEntityAnimUnitTest::InitialiseClass() {}
void AEntityAnimUnitTest::DeinitialiseClass() {}
TClass AEntityAnimUnitTest::ms_oClass("AEntityAnimUnitTest", &ANTWorldEntity::ms_oClass, AEntityAnimUnitTest::CreateTObject, AEntityAnimUnitTest::CreateTObjectInPlace,
                       AEntityAnimUnitTest::InitialiseClass, AEntityAnimUnitTest::DeinitialiseClass, 0x10000,
                       sizeof(AEntityAnimUnitTest), 16);

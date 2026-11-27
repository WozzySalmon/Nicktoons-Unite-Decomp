// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATimmy: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ATimmy : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ATimmy();

    ATimmy() __asm__("fn_7F0A9AA0");

    TUINT8 m_aUnk[0x594];
};

TClass *ATimmy::GetClass() const { return &ms_oClass; }
TObject *ATimmy::CreateTObject() { return new ATimmy(); }
TObject *ATimmy::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ATimmy(); }
void ATimmy::InitialiseClass() {}
void ATimmy::DeinitialiseClass() {}
TClass ATimmy::ms_oClass("ATimmy", &APlayerEntity::ms_oClass, ATimmy::CreateTObject, ATimmy::CreateTObjectInPlace,
                       ATimmy::InitialiseClass, ATimmy::DeinitialiseClass, 0x10000,
                       sizeof(ATimmy), 16);

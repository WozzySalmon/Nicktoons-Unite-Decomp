// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJimmy: the TClass object, GetClass, the functions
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

class AJimmy : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AJimmy();

    AJimmy() __asm__("fn_7F095C78");

    TUINT8 m_aUnk[0x554];
};

TClass *AJimmy::GetClass() const { return &ms_oClass; }
TObject *AJimmy::CreateTObject() { return new AJimmy(); }
TObject *AJimmy::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJimmy(); }
void AJimmy::InitialiseClass() {}
void AJimmy::DeinitialiseClass() {}
TClass AJimmy::ms_oClass("AJimmy", &APlayerEntity::ms_oClass, AJimmy::CreateTObject, AJimmy::CreateTObjectInPlace,
                       AJimmy::InitialiseClass, AJimmy::DeinitialiseClass, 0x10000,
                       sizeof(AJimmy), 16);

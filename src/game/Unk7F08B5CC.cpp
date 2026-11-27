// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABob: the TClass object, GetClass, the functions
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

class ABob : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ABob();

    ABob() __asm__("fn_7F08B664");

    TUINT8 m_aUnk[0x5a4];
};

TClass *ABob::GetClass() const { return &ms_oClass; }
TObject *ABob::CreateTObject() { return new ABob(); }
TObject *ABob::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ABob(); }
void ABob::InitialiseClass() {}
void ABob::DeinitialiseClass() {}
TClass ABob::ms_oClass("ABob", &APlayerEntity::ms_oClass, ABob::CreateTObject, ABob::CreateTObjectInPlace,
                       ABob::InitialiseClass, ABob::DeinitialiseClass, 0x10000,
                       sizeof(ABob), 16);

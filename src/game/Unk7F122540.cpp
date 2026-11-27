// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADripEmitter: the TClass object, GetClass, the functions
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

class ADripEmitter : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ADripEmitter();

    ADripEmitter() __asm__("fn_7F1225D8");

    TUINT8 m_aUnk[0xe4];
};

TClass *ADripEmitter::GetClass() const { return &ms_oClass; }
TObject *ADripEmitter::CreateTObject() { return new ADripEmitter(); }
TObject *ADripEmitter::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ADripEmitter(); }
void ADripEmitter::InitialiseClass() {}
void ADripEmitter::DeinitialiseClass() {}
TClass ADripEmitter::ms_oClass("ADripEmitter", &ANTWorldEntity::ms_oClass, ADripEmitter::CreateTObject, ADripEmitter::CreateTObjectInPlace,
                       ADripEmitter::InitialiseClass, ADripEmitter::DeinitialiseClass, 0x10000,
                       sizeof(ADripEmitter), 16);

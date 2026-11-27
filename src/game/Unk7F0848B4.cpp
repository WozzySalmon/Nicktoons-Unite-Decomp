// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTWorldEntityAnimated: the TClass object, GetClass, the functions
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

class ANTWorldEntityAnimated : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ANTWorldEntityAnimated();

    ANTWorldEntityAnimated() __asm__("fn_7F084BA4");

    TUINT8 m_aUnk[0x134];
};

TClass *ANTWorldEntityAnimated::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntityAnimated::CreateTObject() { return new ANTWorldEntityAnimated(); }
TObject *ANTWorldEntityAnimated::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntityAnimated(); }
void ANTWorldEntityAnimated::InitialiseClass() {}
void ANTWorldEntityAnimated::DeinitialiseClass() {}
TClass ANTWorldEntityAnimated::ms_oClass("ANTWorldEntityAnimated", &ANTWorldEntity::ms_oClass, ANTWorldEntityAnimated::CreateTObject, ANTWorldEntityAnimated::CreateTObjectInPlace,
                       ANTWorldEntityAnimated::InitialiseClass, ANTWorldEntityAnimated::DeinitialiseClass, 0x10000,
                       sizeof(ANTWorldEntityAnimated), 16);

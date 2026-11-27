// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostGeneric: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGhost {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AGhostGeneric : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AGhostGeneric();

    AGhostGeneric() __asm__("fn_7F0DF3C0");

    TUINT8 m_aUnk[0x444];
};

TClass *AGhostGeneric::GetClass() const { return &ms_oClass; }
TObject *AGhostGeneric::CreateTObject() { return new AGhostGeneric(); }
TObject *AGhostGeneric::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostGeneric(); }
void AGhostGeneric::InitialiseClass() {}
void AGhostGeneric::DeinitialiseClass() {}
TClass AGhostGeneric::ms_oClass("AGhostGeneric", &AGhost::ms_oClass, AGhostGeneric::CreateTObject, AGhostGeneric::CreateTObjectInPlace,
                       AGhostGeneric::InitialiseClass, AGhostGeneric::DeinitialiseClass, 0x10000,
                       sizeof(AGhostGeneric), 16);

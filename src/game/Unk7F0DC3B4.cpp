// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostGuard: the TClass object, GetClass, the functions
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

class AGhostGuard : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AGhostGuard();

    AGhostGuard() __asm__("fn_7F0DC44C");

    TUINT8 m_aUnk[0x444];
};

TClass *AGhostGuard::GetClass() const { return &ms_oClass; }
TObject *AGhostGuard::CreateTObject() { return new AGhostGuard(); }
TObject *AGhostGuard::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostGuard(); }
void AGhostGuard::InitialiseClass() {}
void AGhostGuard::DeinitialiseClass() {}
TClass AGhostGuard::ms_oClass("AGhostGuard", &AGhost::ms_oClass, AGhostGuard::CreateTObject, AGhostGuard::CreateTObjectInPlace,
                       AGhostGuard::InitialiseClass, AGhostGuard::DeinitialiseClass, 0x10000,
                       sizeof(AGhostGuard), 16);

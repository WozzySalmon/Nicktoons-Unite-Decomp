// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostPirate: the TClass object, GetClass, the functions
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

class AGhostPirate : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AGhostPirate();

    AGhostPirate() __asm__("fn_7F0DCC5C");

    TUINT8 m_aUnk[0x484];
};

TClass *AGhostPirate::GetClass() const { return &ms_oClass; }
TObject *AGhostPirate::CreateTObject() { return new AGhostPirate(); }
TObject *AGhostPirate::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGhostPirate(); }
void AGhostPirate::InitialiseClass() {}
void AGhostPirate::DeinitialiseClass() {}
TClass AGhostPirate::ms_oClass("AGhostPirate", &AGhost::ms_oClass, AGhostPirate::CreateTObject, AGhostPirate::CreateTObjectInPlace,
                       AGhostPirate::InitialiseClass, AGhostPirate::DeinitialiseClass, 0x10000,
                       sizeof(AGhostPirate), 16);

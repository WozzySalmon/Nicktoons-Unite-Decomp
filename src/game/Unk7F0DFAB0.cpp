// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGiantClam: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AGiantClam : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AGiantClam();

    AGiantClam() __asm__("fn_7F0DFB48");

    TUINT8 m_aUnk[0x414];
};

TClass *AGiantClam::GetClass() const { return &ms_oClass; }
TObject *AGiantClam::CreateTObject() { return new AGiantClam(); }
TObject *AGiantClam::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGiantClam(); }
void AGiantClam::InitialiseClass() {}
void AGiantClam::DeinitialiseClass() {}
TClass AGiantClam::ms_oClass("AGiantClam", &AEnemy::ms_oClass, AGiantClam::CreateTObject, AGiantClam::CreateTObjectInPlace,
                       AGiantClam::InitialiseClass, AGiantClam::DeinitialiseClass, 0x10000,
                       sizeof(AGiantClam), 16);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropIgnitableBreakable: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropBreakable {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropIgnitableBreakable : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropIgnitableBreakable();

    APropIgnitableBreakable() __asm__("fn_7F13058C");

    TUINT8 m_aUnk[0x2d4];
};

TClass *APropIgnitableBreakable::GetClass() const { return &ms_oClass; }
TObject *APropIgnitableBreakable::CreateTObject() { return new APropIgnitableBreakable(); }
TObject *APropIgnitableBreakable::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropIgnitableBreakable(); }
void APropIgnitableBreakable::InitialiseClass() {}
void APropIgnitableBreakable::DeinitialiseClass() {}
TClass APropIgnitableBreakable::ms_oClass("APropIgnitableBreakable", &APropBreakable::ms_oClass, APropIgnitableBreakable::CreateTObject, APropIgnitableBreakable::CreateTObjectInPlace,
                       APropIgnitableBreakable::InitialiseClass, APropIgnitableBreakable::DeinitialiseClass, 0x10000,
                       sizeof(APropIgnitableBreakable), 16);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropBall: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropPickupable {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropBall : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropBall();

    APropBall() __asm__("fn_7F124174");

    TUINT8 m_aUnk[0x254];
};

TClass *APropBall::GetClass() const { return &ms_oClass; }
TObject *APropBall::CreateTObject() { return new APropBall(); }
TObject *APropBall::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropBall(); }
void APropBall::InitialiseClass() {}
void APropBall::DeinitialiseClass() {}
TClass APropBall::ms_oClass("APropBall", &APropPickupable::ms_oClass, APropBall::CreateTObject, APropBall::CreateTObjectInPlace,
                       APropBall::InitialiseClass, APropBall::DeinitialiseClass, 0x10000,
                       sizeof(APropBall), 16);

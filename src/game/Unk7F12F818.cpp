// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropGlowStatic: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropStatic {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropGlowStatic : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropGlowStatic();

    APropGlowStatic() __asm__("fn_7F12F8B0");

    TUINT8 m_aUnk[0x114];
};

TClass *APropGlowStatic::GetClass() const { return &ms_oClass; }
TObject *APropGlowStatic::CreateTObject() { return new APropGlowStatic(); }
TObject *APropGlowStatic::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropGlowStatic(); }
void APropGlowStatic::InitialiseClass() {}
void APropGlowStatic::DeinitialiseClass() {}
TClass APropGlowStatic::ms_oClass("APropGlowStatic", &AWorldPropStatic::ms_oClass, APropGlowStatic::CreateTObject, APropGlowStatic::CreateTObjectInPlace,
                       APropGlowStatic::InitialiseClass, APropGlowStatic::DeinitialiseClass, 0x10000,
                       sizeof(APropGlowStatic), 16);

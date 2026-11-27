// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupNickTokenSilver: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSolid {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APickupNickTokenSilver : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupNickTokenSilver();

    APickupNickTokenSilver() __asm__("fn_7F146FAC");

    TUINT8 m_aUnk[0x184];
};

TClass *APickupNickTokenSilver::GetClass() const { return &ms_oClass; }
TObject *APickupNickTokenSilver::CreateTObject() { return new APickupNickTokenSilver(); }
TObject *APickupNickTokenSilver::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupNickTokenSilver(); }
void APickupNickTokenSilver::InitialiseClass() {}
void APickupNickTokenSilver::DeinitialiseClass() {}
TClass APickupNickTokenSilver::ms_oClass("APickupNickTokenSilver", &APickupSolid::ms_oClass, APickupNickTokenSilver::CreateTObject, APickupNickTokenSilver::CreateTObjectInPlace,
                       APickupNickTokenSilver::InitialiseClass, APickupNickTokenSilver::DeinitialiseClass, 0x10000,
                       sizeof(APickupNickTokenSilver), 16);

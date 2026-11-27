// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupInvulnerability: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSphere {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APickupInvulnerability : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupInvulnerability();

    APickupInvulnerability() __asm__("fn_7F143DF0");

    TUINT8 m_aUnk[0x2e4];
};

TClass *APickupInvulnerability::GetClass() const { return &ms_oClass; }
TObject *APickupInvulnerability::CreateTObject() { return new APickupInvulnerability(); }
TObject *APickupInvulnerability::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupInvulnerability(); }
void APickupInvulnerability::InitialiseClass() {}
void APickupInvulnerability::DeinitialiseClass() {}
TClass APickupInvulnerability::ms_oClass("APickupInvulnerability", &APickupSphere::ms_oClass, APickupInvulnerability::CreateTObject, APickupInvulnerability::CreateTObjectInPlace,
                       APickupInvulnerability::InitialiseClass, APickupInvulnerability::DeinitialiseClass, 0x10000,
                       sizeof(APickupInvulnerability), 16);

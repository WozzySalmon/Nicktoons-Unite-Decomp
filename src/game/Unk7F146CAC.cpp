// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupNickTokenGold: the TClass object, GetClass, the functions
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

class APickupNickTokenGold : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APickupNickTokenGold();

    APickupNickTokenGold() __asm__("fn_7F146D44");

    TUINT8 m_aUnk[0x184];
};

TClass *APickupNickTokenGold::GetClass() const { return &ms_oClass; }
TObject *APickupNickTokenGold::CreateTObject() { return new APickupNickTokenGold(); }
TObject *APickupNickTokenGold::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APickupNickTokenGold(); }
void APickupNickTokenGold::InitialiseClass() {}
void APickupNickTokenGold::DeinitialiseClass() {}
TClass APickupNickTokenGold::ms_oClass("APickupNickTokenGold", &APickupSolid::ms_oClass, APickupNickTokenGold::CreateTObject, APickupNickTokenGold::CreateTObjectInPlace,
                       APickupNickTokenGold::InitialiseClass, APickupNickTokenGold::DeinitialiseClass, 0x10000,
                       sizeof(APickupNickTokenGold), 16);

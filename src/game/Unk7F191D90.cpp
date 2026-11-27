// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponFreezeRay: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ATimmyWeapon {
public:
    static TClass ms_oClass;
};

class AWeaponFreezeRay {
    TDECLARE_CLASS();

public:
    AWeaponFreezeRay() __asm__("fn_7F191E00");

    TUINT8 m_aUnk[0x24];
};

TClass *AWeaponFreezeRay::GetClass() const { return &ms_oClass; }
TObject *AWeaponFreezeRay::CreateTObject() { return (TObject *)new AWeaponFreezeRay(); }
TObject *AWeaponFreezeRay::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponFreezeRay(); }
void AWeaponFreezeRay::InitialiseClass() {}
void AWeaponFreezeRay::DeinitialiseClass() {}
TClass AWeaponFreezeRay::ms_oClass("AWeaponFreezeRay", &ATimmyWeapon::ms_oClass, AWeaponFreezeRay::CreateTObject, AWeaponFreezeRay::CreateTObjectInPlace,
                       AWeaponFreezeRay::InitialiseClass, AWeaponFreezeRay::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponFreezeRay), 4);

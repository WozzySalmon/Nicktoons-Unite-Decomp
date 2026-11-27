// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponFlareGun: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeapon {
public:
    static TClass ms_oClass;
};

class AWeaponFlareGun {
    TDECLARE_CLASS();

public:
    AWeaponFlareGun() __asm__("fn_7F18F55C");

    TUINT8 m_aUnk[0x18];
};

TClass *AWeaponFlareGun::GetClass() const { return &ms_oClass; }
TObject *AWeaponFlareGun::CreateTObject() { return (TObject *)new AWeaponFlareGun(); }
TObject *AWeaponFlareGun::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponFlareGun(); }
void AWeaponFlareGun::InitialiseClass() {}
void AWeaponFlareGun::DeinitialiseClass() {}
TClass AWeaponFlareGun::ms_oClass("AWeaponFlareGun", &AWeapon::ms_oClass, AWeaponFlareGun::CreateTObject, AWeaponFlareGun::CreateTObjectInPlace,
                       AWeaponFlareGun::InitialiseClass, AWeaponFlareGun::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponFlareGun), 4);

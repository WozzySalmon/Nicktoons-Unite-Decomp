// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeapon: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeapon {
    TDECLARE_CLASS();

public:
    AWeapon() __asm__("fn_7F18B370");

    TUINT8 m_aUnk[0xc];
};

TClass *AWeapon::GetClass() const { return &ms_oClass; }
TObject *AWeapon::CreateTObject() { return (TObject *)new AWeapon(); }
TObject *AWeapon::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeapon(); }
void AWeapon::InitialiseClass() {}
void AWeapon::DeinitialiseClass() {}
TClass AWeapon::ms_oClass("AWeapon", &TObject::ms_oClass, AWeapon::CreateTObject, AWeapon::CreateTObjectInPlace,
                       AWeapon::InitialiseClass, AWeapon::DeinitialiseClass, 0x10000,
                       sizeof(AWeapon), 4);

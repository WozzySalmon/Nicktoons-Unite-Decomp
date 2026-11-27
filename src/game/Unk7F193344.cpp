// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponGhostFist: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeaponGhostFist {
    TDECLARE_CLASS();

public:
    AWeaponGhostFist() __asm__("fn_7F1933B4");

    TUINT8 m_aUnk[0x5c];
};

TClass *AWeaponGhostFist::GetClass() const { return &ms_oClass; }
TObject *AWeaponGhostFist::CreateTObject() { return (TObject *)new AWeaponGhostFist(); }
TObject *AWeaponGhostFist::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponGhostFist(); }
void AWeaponGhostFist::InitialiseClass() {}
void AWeaponGhostFist::DeinitialiseClass() {}
TClass AWeaponGhostFist::ms_oClass("AWeaponGhostFist", &TObject::ms_oClass, AWeaponGhostFist::CreateTObject, AWeaponGhostFist::CreateTObjectInPlace,
                       AWeaponGhostFist::InitialiseClass, AWeaponGhostFist::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponGhostFist), 16);

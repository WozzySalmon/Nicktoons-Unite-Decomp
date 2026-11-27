// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponGhostWail: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeaponGhostWail {
    TDECLARE_CLASS();

public:
    AWeaponGhostWail() __asm__("fn_7F19428C");

    TUINT8 m_aUnk[0x24];
};

TClass *AWeaponGhostWail::GetClass() const { return &ms_oClass; }
TObject *AWeaponGhostWail::CreateTObject() { return (TObject *)new AWeaponGhostWail(); }
TObject *AWeaponGhostWail::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponGhostWail(); }
void AWeaponGhostWail::InitialiseClass() {}
void AWeaponGhostWail::DeinitialiseClass() {}
TClass AWeaponGhostWail::ms_oClass("AWeaponGhostWail", &TObject::ms_oClass, AWeaponGhostWail::CreateTObject, AWeaponGhostWail::CreateTObjectInPlace,
                       AWeaponGhostWail::InitialiseClass, AWeaponGhostWail::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponGhostWail), 4);

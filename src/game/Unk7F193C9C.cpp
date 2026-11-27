// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponGhostMace: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeaponGhostPhaseable {
public:
    static TClass ms_oClass;
};

class AWeaponGhostMace {
    TDECLARE_CLASS();

public:
    AWeaponGhostMace() __asm__("fn_7F193D0C");

    TUINT8 m_aUnk[0x18];
};

TClass *AWeaponGhostMace::GetClass() const { return &ms_oClass; }
TObject *AWeaponGhostMace::CreateTObject() { return (TObject *)new AWeaponGhostMace(); }
TObject *AWeaponGhostMace::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponGhostMace(); }
void AWeaponGhostMace::InitialiseClass() {}
void AWeaponGhostMace::DeinitialiseClass() {}
TClass AWeaponGhostMace::ms_oClass("AWeaponGhostMace", &AWeaponGhostPhaseable::ms_oClass, AWeaponGhostMace::CreateTObject, AWeaponGhostMace::CreateTObjectInPlace,
                       AWeaponGhostMace::InitialiseClass, AWeaponGhostMace::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponGhostMace), 4);

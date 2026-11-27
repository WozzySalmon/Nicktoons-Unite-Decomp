// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponGhostCutlass: the TClass object, GetClass, the functions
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

class AWeaponGhostCutlass {
    TDECLARE_CLASS();

public:
    AWeaponGhostCutlass() __asm__("fn_7F1931CC");

    TUINT8 m_aUnk[0x18];
};

TClass *AWeaponGhostCutlass::GetClass() const { return &ms_oClass; }
TObject *AWeaponGhostCutlass::CreateTObject() { return (TObject *)new AWeaponGhostCutlass(); }
TObject *AWeaponGhostCutlass::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponGhostCutlass(); }
void AWeaponGhostCutlass::InitialiseClass() {}
void AWeaponGhostCutlass::DeinitialiseClass() {}
TClass AWeaponGhostCutlass::ms_oClass("AWeaponGhostCutlass", &AWeaponGhostPhaseable::ms_oClass, AWeaponGhostCutlass::CreateTObject, AWeaponGhostCutlass::CreateTObjectInPlace,
                       AWeaponGhostCutlass::InitialiseClass, AWeaponGhostCutlass::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponGhostCutlass), 4);

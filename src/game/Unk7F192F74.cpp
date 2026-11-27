// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponGhostBaton: the TClass object, GetClass, the functions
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

class AWeaponGhostBaton {
    TDECLARE_CLASS();

public:
    AWeaponGhostBaton() __asm__("fn_7F192FE4");

    TUINT8 m_aUnk[0x18];
};

TClass *AWeaponGhostBaton::GetClass() const { return &ms_oClass; }
TObject *AWeaponGhostBaton::CreateTObject() { return (TObject *)new AWeaponGhostBaton(); }
TObject *AWeaponGhostBaton::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponGhostBaton(); }
void AWeaponGhostBaton::InitialiseClass() {}
void AWeaponGhostBaton::DeinitialiseClass() {}
TClass AWeaponGhostBaton::ms_oClass("AWeaponGhostBaton", &AWeaponGhostPhaseable::ms_oClass, AWeaponGhostBaton::CreateTObject, AWeaponGhostBaton::CreateTObjectInPlace,
                       AWeaponGhostBaton::InitialiseClass, AWeaponGhostBaton::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponGhostBaton), 4);

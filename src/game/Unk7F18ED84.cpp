// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponDoodleBob: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeaponDoodleBob {
    TDECLARE_CLASS();

public:
    AWeaponDoodleBob() __asm__("fn_7F18EDF4");

    TUINT8 m_aUnk[0x1c];
};

TClass *AWeaponDoodleBob::GetClass() const { return &ms_oClass; }
TObject *AWeaponDoodleBob::CreateTObject() { return (TObject *)new AWeaponDoodleBob(); }
TObject *AWeaponDoodleBob::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponDoodleBob(); }
void AWeaponDoodleBob::InitialiseClass() {}
void AWeaponDoodleBob::DeinitialiseClass() {}
TClass AWeaponDoodleBob::ms_oClass("AWeaponDoodleBob", &TObject::ms_oClass, AWeaponDoodleBob::CreateTObject, AWeaponDoodleBob::CreateTObjectInPlace,
                       AWeaponDoodleBob::InitialiseClass, AWeaponDoodleBob::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponDoodleBob), 4);

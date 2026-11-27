// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponStarFlinger: the TClass object, GetClass, the functions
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

class AWeaponStarFlinger {
    TDECLARE_CLASS();

public:
    AWeaponStarFlinger() __asm__("fn_7F19B32C");

    TUINT8 m_aUnk[0x30];
};

TClass *AWeaponStarFlinger::GetClass() const { return &ms_oClass; }
TObject *AWeaponStarFlinger::CreateTObject() { return (TObject *)new AWeaponStarFlinger(); }
TObject *AWeaponStarFlinger::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponStarFlinger(); }
void AWeaponStarFlinger::InitialiseClass() {}
void AWeaponStarFlinger::DeinitialiseClass() {}
TClass AWeaponStarFlinger::ms_oClass("AWeaponStarFlinger", &ATimmyWeapon::ms_oClass, AWeaponStarFlinger::CreateTObject, AWeaponStarFlinger::CreateTObjectInPlace,
                       AWeaponStarFlinger::InitialiseClass, AWeaponStarFlinger::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponStarFlinger), 4);

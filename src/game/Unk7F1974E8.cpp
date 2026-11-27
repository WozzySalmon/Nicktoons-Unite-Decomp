// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponQuarterBackGear: the TClass object, GetClass, the functions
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

class AWeaponQuarterBackGear {
    TDECLARE_CLASS();

public:
    AWeaponQuarterBackGear() __asm__("fn_7F197558");

    TUINT8 m_aUnk[0x48];
};

TClass *AWeaponQuarterBackGear::GetClass() const { return &ms_oClass; }
TObject *AWeaponQuarterBackGear::CreateTObject() { return (TObject *)new AWeaponQuarterBackGear(); }
TObject *AWeaponQuarterBackGear::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponQuarterBackGear(); }
void AWeaponQuarterBackGear::InitialiseClass() {}
void AWeaponQuarterBackGear::DeinitialiseClass() {}
TClass AWeaponQuarterBackGear::ms_oClass("AWeaponQuarterBackGear", &AWeapon::ms_oClass, AWeaponQuarterBackGear::CreateTObject, AWeaponQuarterBackGear::CreateTObjectInPlace,
                       AWeaponQuarterBackGear::InitialiseClass, AWeaponQuarterBackGear::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponQuarterBackGear), 4);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponFoamGloves: the TClass object, GetClass, the functions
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

class AWeaponFoamGloves {
    TDECLARE_CLASS();

public:
    AWeaponFoamGloves() __asm__("fn_7F18FC48");

    TUINT8 m_aUnk[0x70];
};

TClass *AWeaponFoamGloves::GetClass() const { return &ms_oClass; }
TObject *AWeaponFoamGloves::CreateTObject() { return (TObject *)new AWeaponFoamGloves(); }
TObject *AWeaponFoamGloves::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponFoamGloves(); }
void AWeaponFoamGloves::InitialiseClass() {}
void AWeaponFoamGloves::DeinitialiseClass() {}
TClass AWeaponFoamGloves::ms_oClass("AWeaponFoamGloves", &AWeapon::ms_oClass, AWeaponFoamGloves::CreateTObject, AWeaponFoamGloves::CreateTObjectInPlace,
                       AWeaponFoamGloves::InitialiseClass, AWeaponFoamGloves::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponFoamGloves), 4);

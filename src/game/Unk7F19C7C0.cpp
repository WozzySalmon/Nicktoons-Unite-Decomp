// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponWaterSpray: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeaponWaterSpray {
    TDECLARE_CLASS();

public:
    AWeaponWaterSpray() __asm__("fn_7F19C934");

    TUINT8 m_aUnk[0x5c];
};

TClass *AWeaponWaterSpray::GetClass() const { return &ms_oClass; }
TObject *AWeaponWaterSpray::CreateTObject() { return (TObject *)new AWeaponWaterSpray(); }
TObject *AWeaponWaterSpray::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponWaterSpray(); }
void AWeaponWaterSpray::InitialiseClass() {}
void AWeaponWaterSpray::DeinitialiseClass() {}
TClass AWeaponWaterSpray::ms_oClass("AWeaponWaterSpray", &TObject::ms_oClass, AWeaponWaterSpray::CreateTObject, AWeaponWaterSpray::CreateTObjectInPlace,
                       AWeaponWaterSpray::InitialiseClass, AWeaponWaterSpray::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponWaterSpray), 16);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponCleftBoyWonder: the TClass object, GetClass, the functions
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

class AWeaponCleftBoyWonder {
    TDECLARE_CLASS();

public:
    AWeaponCleftBoyWonder() __asm__("fn_7F18D708");

    TUINT8 m_aUnk[0x44];
};

TClass *AWeaponCleftBoyWonder::GetClass() const { return &ms_oClass; }
TObject *AWeaponCleftBoyWonder::CreateTObject() { return (TObject *)new AWeaponCleftBoyWonder(); }
TObject *AWeaponCleftBoyWonder::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponCleftBoyWonder(); }
void AWeaponCleftBoyWonder::InitialiseClass() {}
void AWeaponCleftBoyWonder::DeinitialiseClass() {}
TClass AWeaponCleftBoyWonder::ms_oClass("AWeaponCleftBoyWonder", &AWeapon::ms_oClass, AWeaponCleftBoyWonder::CreateTObject, AWeaponCleftBoyWonder::CreateTObjectInPlace,
                       AWeaponCleftBoyWonder::InitialiseClass, AWeaponCleftBoyWonder::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponCleftBoyWonder), 4);

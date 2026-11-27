// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponBubbleWand: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeaponBubbleWand {
    TDECLARE_CLASS();

public:
    AWeaponBubbleWand() __asm__("fn_7F18CE4C");

    TUINT8 m_aUnk[0x1c];
};

TClass *AWeaponBubbleWand::GetClass() const { return &ms_oClass; }
TObject *AWeaponBubbleWand::CreateTObject() { return (TObject *)new AWeaponBubbleWand(); }
TObject *AWeaponBubbleWand::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponBubbleWand(); }
void AWeaponBubbleWand::InitialiseClass() {}
void AWeaponBubbleWand::DeinitialiseClass() {}
TClass AWeaponBubbleWand::ms_oClass("AWeaponBubbleWand", &TObject::ms_oClass, AWeaponBubbleWand::CreateTObject, AWeaponBubbleWand::CreateTObjectInPlace,
                       AWeaponBubbleWand::InitialiseClass, AWeaponBubbleWand::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponBubbleWand), 4);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponUpgradeInfoState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTGameState {
public:
    static TClass ms_oClass;
};

class AWeaponUpgradeInfoState {
    TDECLARE_CLASS();

public:
    AWeaponUpgradeInfoState() __asm__("fn_7F1D5710");

    TUINT8 m_aUnk[0x2d0];
};

TClass *AWeaponUpgradeInfoState::GetClass() const { return &ms_oClass; }
TObject *AWeaponUpgradeInfoState::CreateTObject() { return (TObject *)new AWeaponUpgradeInfoState(); }
TObject *AWeaponUpgradeInfoState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponUpgradeInfoState(); }
void AWeaponUpgradeInfoState::InitialiseClass() {}
void AWeaponUpgradeInfoState::DeinitialiseClass() {}
TClass AWeaponUpgradeInfoState::ms_oClass("AWeaponUpgradeInfoState", &ANTGameState::ms_oClass, AWeaponUpgradeInfoState::CreateTObject, AWeaponUpgradeInfoState::CreateTObjectInPlace,
                       AWeaponUpgradeInfoState::InitialiseClass, AWeaponUpgradeInfoState::DeinitialiseClass, 0x0,
                       sizeof(AWeaponUpgradeInfoState), 4);

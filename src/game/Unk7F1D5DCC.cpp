// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponUpgradeState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTGameState {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~ANTGameState();
    static TClass ms_oClass;
};

class AWeaponUpgradeState : public ANTGameState {
    TDECLARE_CLASS();

public:
    virtual ~AWeaponUpgradeState();

    AWeaponUpgradeState() __asm__("fn_7F1D5E3C");

    TUINT8 m_aUnk[0x74];
};

TClass *AWeaponUpgradeState::GetClass() const { return &ms_oClass; }
TObject *AWeaponUpgradeState::CreateTObject() { return (TObject *)new AWeaponUpgradeState(); }
TObject *AWeaponUpgradeState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponUpgradeState(); }
void AWeaponUpgradeState::InitialiseClass() {}
void AWeaponUpgradeState::DeinitialiseClass() {}
TClass AWeaponUpgradeState::ms_oClass("AWeaponUpgradeState", &ANTGameState::ms_oClass, AWeaponUpgradeState::CreateTObject, AWeaponUpgradeState::CreateTObjectInPlace,
                       AWeaponUpgradeState::InitialiseClass, AWeaponUpgradeState::DeinitialiseClass, 0x0,
                       sizeof(AWeaponUpgradeState), 4);

AWeaponUpgradeState::~AWeaponUpgradeState() {}

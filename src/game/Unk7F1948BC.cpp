// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWeaponPhaseShift: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWeapon {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AWeapon();
    static TClass ms_oClass;
};

class AWeaponPhaseShift : public AWeapon {
    TDECLARE_CLASS();

public:
    virtual ~AWeaponPhaseShift();

    AWeaponPhaseShift() __asm__("fn_7F196E20");

    TUINT8 m_aUnk[0x28];
};

TClass *AWeaponPhaseShift::GetClass() const { return &ms_oClass; }
TObject *AWeaponPhaseShift::CreateTObject() { return (TObject *)new AWeaponPhaseShift(); }
TObject *AWeaponPhaseShift::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWeaponPhaseShift(); }
void AWeaponPhaseShift::InitialiseClass() {}
void AWeaponPhaseShift::DeinitialiseClass() {}
TClass AWeaponPhaseShift::ms_oClass("AWeaponPhaseShift", &AWeapon::ms_oClass, AWeaponPhaseShift::CreateTObject, AWeaponPhaseShift::CreateTObjectInPlace,
                       AWeaponPhaseShift::InitialiseClass, AWeaponPhaseShift::DeinitialiseClass, 0x10000,
                       sizeof(AWeaponPhaseShift), 4);

AWeaponPhaseShift::~AWeaponPhaseShift() {}

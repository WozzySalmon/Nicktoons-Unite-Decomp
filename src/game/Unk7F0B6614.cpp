// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGndMotorComponent: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AMotorComponent {
public:
    static TClass ms_oClass;
};

class AGndMotorComponent {
    TDECLARE_CLASS();

public:
    AGndMotorComponent() __asm__("fn_7F0B6684");

    TUINT8 m_aUnk[0x18c];
};

TClass *AGndMotorComponent::GetClass() const { return &ms_oClass; }
TObject *AGndMotorComponent::CreateTObject() { return (TObject *)new AGndMotorComponent(); }
TObject *AGndMotorComponent::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGndMotorComponent(); }
void AGndMotorComponent::InitialiseClass() {}
void AGndMotorComponent::DeinitialiseClass() {}
TClass AGndMotorComponent::ms_oClass("AGndMotorComponent", &AMotorComponent::ms_oClass, AGndMotorComponent::CreateTObject, AGndMotorComponent::CreateTObjectInPlace,
                       AGndMotorComponent::InitialiseClass, AGndMotorComponent::DeinitialiseClass, 0x10000,
                       sizeof(AGndMotorComponent), 16);

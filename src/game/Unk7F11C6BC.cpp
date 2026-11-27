// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAbilityPod: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AWorldPropAnimated {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AAbilityPod : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AAbilityPod();

    AAbilityPod() __asm__("fn_7F11C754");

    TUINT8 m_aUnk[0x274];
};

TClass *AAbilityPod::GetClass() const { return &ms_oClass; }
TObject *AAbilityPod::CreateTObject() { return new AAbilityPod(); }
TObject *AAbilityPod::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AAbilityPod(); }
void AAbilityPod::InitialiseClass() {}
void AAbilityPod::DeinitialiseClass() {}
TClass AAbilityPod::ms_oClass("AAbilityPod", &AWorldPropAnimated::ms_oClass, AAbilityPod::CreateTObject, AAbilityPod::CreateTObjectInPlace,
                       AAbilityPod::InitialiseClass, AAbilityPod::DeinitialiseClass, 0x10000,
                       sizeof(AAbilityPod), 16);

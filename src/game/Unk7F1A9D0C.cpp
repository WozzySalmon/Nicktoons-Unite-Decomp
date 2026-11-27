// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAlarmLight: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AAlarmLight : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AAlarmLight();

    AAlarmLight() __asm__("fn_7F1A9DA4");

    TUINT8 m_aUnk[0xc4];
};

TClass *AAlarmLight::GetClass() const { return &ms_oClass; }
TObject *AAlarmLight::CreateTObject() { return new AAlarmLight(); }
TObject *AAlarmLight::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AAlarmLight(); }
void AAlarmLight::InitialiseClass() {}
void AAlarmLight::DeinitialiseClass() {}
TClass AAlarmLight::ms_oClass("AAlarmLight", &ANTWorldEntity::ms_oClass, AAlarmLight::CreateTObject, AAlarmLight::CreateTObjectInPlace,
                       AAlarmLight::InitialiseClass, AAlarmLight::DeinitialiseClass, 0x10000,
                       sizeof(AAlarmLight), 16);

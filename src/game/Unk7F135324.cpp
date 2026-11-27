// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropSectionRespawnPoint: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APropTrigger {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class APropSectionRespawnPoint : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropSectionRespawnPoint();

    APropSectionRespawnPoint() __asm__("fn_7F1353BC");

    TUINT8 m_aUnk[0x104];
};

TClass *APropSectionRespawnPoint::GetClass() const { return &ms_oClass; }
TObject *APropSectionRespawnPoint::CreateTObject() { return new APropSectionRespawnPoint(); }
TObject *APropSectionRespawnPoint::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropSectionRespawnPoint(); }
void APropSectionRespawnPoint::InitialiseClass() {}
void APropSectionRespawnPoint::DeinitialiseClass() {}
TClass APropSectionRespawnPoint::ms_oClass("APropSectionRespawnPoint", &APropTrigger::ms_oClass, APropSectionRespawnPoint::CreateTObject, APropSectionRespawnPoint::CreateTObjectInPlace,
                       APropSectionRespawnPoint::InitialiseClass, APropSectionRespawnPoint::DeinitialiseClass, 0x10000,
                       sizeof(APropSectionRespawnPoint), 16);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropTransporter: the TClass object, GetClass, the functions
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

class APropTransporter : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropTransporter();

    APropTransporter() __asm__("fn_7F139FE8");

    TUINT8 m_aUnk[0xe4];
};

TClass *APropTransporter::GetClass() const { return &ms_oClass; }
TObject *APropTransporter::CreateTObject() { return new APropTransporter(); }
TObject *APropTransporter::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropTransporter(); }
void APropTransporter::InitialiseClass() {}
void APropTransporter::DeinitialiseClass() {}
TClass APropTransporter::ms_oClass("APropTransporter", &ANTWorldEntity::ms_oClass, APropTransporter::CreateTObject, APropTransporter::CreateTObjectInPlace,
                       APropTransporter::InitialiseClass, APropTransporter::DeinitialiseClass, 0x10000,
                       sizeof(APropTransporter), 16);

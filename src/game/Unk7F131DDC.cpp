// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropPlayerTeleport: the TClass object, GetClass, the functions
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

class APropPlayerTeleport : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~APropPlayerTeleport();

    APropPlayerTeleport() __asm__("fn_7F131E74");

    TUINT8 m_aUnk[0x124];
};

TClass *APropPlayerTeleport::GetClass() const { return &ms_oClass; }
TObject *APropPlayerTeleport::CreateTObject() { return new APropPlayerTeleport(); }
TObject *APropPlayerTeleport::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) APropPlayerTeleport(); }
void APropPlayerTeleport::InitialiseClass() {}
void APropPlayerTeleport::DeinitialiseClass() {}
TClass APropPlayerTeleport::ms_oClass("APropPlayerTeleport", &ANTWorldEntity::ms_oClass, APropPlayerTeleport::CreateTObject, APropPlayerTeleport::CreateTObjectInPlace,
                       APropPlayerTeleport::InitialiseClass, APropPlayerTeleport::DeinitialiseClass, 0x0,
                       sizeof(APropPlayerTeleport), 16);

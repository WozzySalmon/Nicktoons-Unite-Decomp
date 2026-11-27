// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ATerrainInterface and ATerrainSection: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TResource {
public:
    static TClass ms_oClass;
};

// A base class with 0x4 bytes of data before TObject.
class TStubBase4 {
    TUINT8 m_aUnk[0x4];
};

class ATerrainInterface : public TStubBase4, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ATerrainInterface();

    ATerrainInterface() __asm__("fn_7F045E98");

    TUINT8 m_aUnk[0x54];
};

class ATerrainSection {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x295c];
};

TClass *ATerrainInterface::GetClass() const { return &ms_oClass; }
TObject *ATerrainInterface::CreateTObject() { return new ATerrainInterface(); }
TObject *ATerrainInterface::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ATerrainInterface(); }
void ATerrainInterface::InitialiseClass() {}
void ATerrainInterface::DeinitialiseClass() {}
TClass ATerrainInterface::ms_oClass("ATerrainInterface", &TResource::ms_oClass, ATerrainInterface::CreateTObject, ATerrainInterface::CreateTObjectInPlace,
                       ATerrainInterface::InitialiseClass, ATerrainInterface::DeinitialiseClass, 0x10000,
                       sizeof(ATerrainInterface), 4);

TDEFINE_CLASS_EXTERN(ATerrainSection, TObject, 0x10000, 16);

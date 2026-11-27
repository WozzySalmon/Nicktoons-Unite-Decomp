// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATeleporterHelper: the TClass object, GetClass, the functions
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

class ATeleporterHelper : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ATeleporterHelper();

    ATeleporterHelper() __asm__("fn_7F1AB2B0");

    TUINT8 m_aUnk[0xc4];
};

TClass *ATeleporterHelper::GetClass() const { return &ms_oClass; }
TObject *ATeleporterHelper::CreateTObject() { return new ATeleporterHelper(); }
TObject *ATeleporterHelper::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ATeleporterHelper(); }
void ATeleporterHelper::InitialiseClass() {}
void ATeleporterHelper::DeinitialiseClass() {}
TClass ATeleporterHelper::ms_oClass("ATeleporterHelper", &ANTWorldEntity::ms_oClass, ATeleporterHelper::CreateTObject, ATeleporterHelper::CreateTObjectInPlace,
                       ATeleporterHelper::InitialiseClass, ATeleporterHelper::DeinitialiseClass, 0x0,
                       sizeof(ATeleporterHelper), 16);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACalamitousCollisionEntity: the TClass object, GetClass, the functions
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

class ACalamitousCollisionEntity : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ACalamitousCollisionEntity();

    ACalamitousCollisionEntity() __asm__("fn_7F11B1D0");

    TUINT8 m_aUnk[0xb4];
};

TClass *ACalamitousCollisionEntity::GetClass() const { return &ms_oClass; }
TObject *ACalamitousCollisionEntity::CreateTObject() { return new ACalamitousCollisionEntity(); }
TObject *ACalamitousCollisionEntity::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitousCollisionEntity(); }
void ACalamitousCollisionEntity::InitialiseClass() {}
void ACalamitousCollisionEntity::DeinitialiseClass() {}
TClass ACalamitousCollisionEntity::ms_oClass("ACalamitousCollisionEntity", &ANTWorldEntity::ms_oClass, ACalamitousCollisionEntity::CreateTObject, ACalamitousCollisionEntity::CreateTObjectInPlace,
                       ACalamitousCollisionEntity::InitialiseClass, ACalamitousCollisionEntity::DeinitialiseClass, 0x10000,
                       sizeof(ACalamitousCollisionEntity), 16);

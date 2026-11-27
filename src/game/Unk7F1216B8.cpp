// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABikiniBottomRebelEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AFriendEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class ABikiniBottomRebelEntity : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ABikiniBottomRebelEntity();

    ABikiniBottomRebelEntity() __asm__("fn_7F121750");

    TUINT8 m_aUnk[0x3f4];
};

TClass *ABikiniBottomRebelEntity::GetClass() const { return &ms_oClass; }
TObject *ABikiniBottomRebelEntity::CreateTObject() { return new ABikiniBottomRebelEntity(); }
TObject *ABikiniBottomRebelEntity::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ABikiniBottomRebelEntity(); }
void ABikiniBottomRebelEntity::InitialiseClass() {}
void ABikiniBottomRebelEntity::DeinitialiseClass() {}
TClass ABikiniBottomRebelEntity::ms_oClass("ABikiniBottomRebelEntity", &AFriendEntity::ms_oClass, ABikiniBottomRebelEntity::CreateTObject, ABikiniBottomRebelEntity::CreateTObjectInPlace,
                       ABikiniBottomRebelEntity::InitialiseClass, ABikiniBottomRebelEntity::DeinitialiseClass, 0x10000,
                       sizeof(ABikiniBottomRebelEntity), 16);

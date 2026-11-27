// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGorilla: the TClass object, GetClass, the functions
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

class AGorilla : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AGorilla();

    AGorilla() __asm__("fn_7F1A8128");

    TUINT8 m_aUnk[0x2e4];
};

TClass *AGorilla::GetClass() const { return &ms_oClass; }
TObject *AGorilla::CreateTObject() { return new AGorilla(); }
TObject *AGorilla::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGorilla(); }
void AGorilla::InitialiseClass() {}
void AGorilla::DeinitialiseClass() {}
TClass AGorilla::ms_oClass("AGorilla", &AFriendEntity::ms_oClass, AGorilla::CreateTObject, AGorilla::CreateTObjectInPlace,
                       AGorilla::InitialiseClass, AGorilla::DeinitialiseClass, 0x10000,
                       sizeof(AGorilla), 16);

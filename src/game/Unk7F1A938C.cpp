// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGorillaBehaviour: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAIBehaviour {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AAIBehaviour();
    static TClass ms_oClass;
};

class AGorillaBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~AGorillaBehaviour() {};

    AGorillaBehaviour() __asm__("fn_7F1A93FC");

    TUINT8 m_aUnk[0xdc];
};

TClass *AGorillaBehaviour::GetClass() const { return &ms_oClass; }
TObject *AGorillaBehaviour::CreateTObject() { return (TObject *)new AGorillaBehaviour(); }
TObject *AGorillaBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGorillaBehaviour(); }
void AGorillaBehaviour::InitialiseClass() {}
void AGorillaBehaviour::DeinitialiseClass() {}
TClass AGorillaBehaviour::ms_oClass("AGorillaBehaviour", &AAIBehaviour::ms_oClass, AGorillaBehaviour::CreateTObject, AGorillaBehaviour::CreateTObjectInPlace,
                       AGorillaBehaviour::InitialiseClass, AGorillaBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AGorillaBehaviour), 16);

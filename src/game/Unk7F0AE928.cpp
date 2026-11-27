// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADannyBehaviour: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerBehaviour {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~APlayerBehaviour();
    static TClass ms_oClass;
};

class ADannyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~ADannyBehaviour();

    ADannyBehaviour() __asm__("fn_7F0AE998");

    TUINT8 m_aUnk[0x110c];
};

TClass *ADannyBehaviour::GetClass() const { return &ms_oClass; }
TObject *ADannyBehaviour::CreateTObject() { return (TObject *)new ADannyBehaviour(); }
TObject *ADannyBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADannyBehaviour(); }
void ADannyBehaviour::InitialiseClass() {}
void ADannyBehaviour::DeinitialiseClass() {}
TClass ADannyBehaviour::ms_oClass("ADannyBehaviour", &APlayerBehaviour::ms_oClass, ADannyBehaviour::CreateTObject, ADannyBehaviour::CreateTObjectInPlace,
                       ADannyBehaviour::InitialiseClass, ADannyBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ADannyBehaviour), 16);

ADannyBehaviour::~ADannyBehaviour() {}

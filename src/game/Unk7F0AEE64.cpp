// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoodleBobBehaviour: the TClass object, GetClass, the functions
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

class ADoodleBobBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~ADoodleBobBehaviour();

    ADoodleBobBehaviour() __asm__("fn_7F0AEED4");

    TUINT8 m_aUnk[0xdc];
};

TClass *ADoodleBobBehaviour::GetClass() const { return &ms_oClass; }
TObject *ADoodleBobBehaviour::CreateTObject() { return (TObject *)new ADoodleBobBehaviour(); }
TObject *ADoodleBobBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADoodleBobBehaviour(); }
void ADoodleBobBehaviour::InitialiseClass() {}
void ADoodleBobBehaviour::DeinitialiseClass() {}
TClass ADoodleBobBehaviour::ms_oClass("ADoodleBobBehaviour", &AAIBehaviour::ms_oClass, ADoodleBobBehaviour::CreateTObject, ADoodleBobBehaviour::CreateTObjectInPlace,
                       ADoodleBobBehaviour::InitialiseClass, ADoodleBobBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ADoodleBobBehaviour), 16);

ADoodleBobBehaviour::~ADoodleBobBehaviour() {}

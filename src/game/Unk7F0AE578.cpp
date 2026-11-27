// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABobBehaviour: the TClass object, GetClass, the functions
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

class ABobBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~ABobBehaviour();

    ABobBehaviour() __asm__("fn_7F0AE5E8");

    TUINT8 m_aUnk[0x110c];
};

TClass *ABobBehaviour::GetClass() const { return &ms_oClass; }
TObject *ABobBehaviour::CreateTObject() { return (TObject *)new ABobBehaviour(); }
TObject *ABobBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABobBehaviour(); }
void ABobBehaviour::InitialiseClass() {}
void ABobBehaviour::DeinitialiseClass() {}
TClass ABobBehaviour::ms_oClass("ABobBehaviour", &APlayerBehaviour::ms_oClass, ABobBehaviour::CreateTObject, ABobBehaviour::CreateTObjectInPlace,
                       ABobBehaviour::InitialiseClass, ABobBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ABobBehaviour), 16);

ABobBehaviour::~ABobBehaviour() {}

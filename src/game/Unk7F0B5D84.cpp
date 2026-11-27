// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATimmyBehaviour: the TClass object, GetClass, the functions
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

class ATimmyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~ATimmyBehaviour();

    ATimmyBehaviour() __asm__("fn_7F0B5DF4");

    TUINT8 m_aUnk[0x110c];
};

TClass *ATimmyBehaviour::GetClass() const { return &ms_oClass; }
TObject *ATimmyBehaviour::CreateTObject() { return (TObject *)new ATimmyBehaviour(); }
TObject *ATimmyBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATimmyBehaviour(); }
void ATimmyBehaviour::InitialiseClass() {}
void ATimmyBehaviour::DeinitialiseClass() {}
TClass ATimmyBehaviour::ms_oClass("ATimmyBehaviour", &APlayerBehaviour::ms_oClass, ATimmyBehaviour::CreateTObject, ATimmyBehaviour::CreateTObjectInPlace,
                       ATimmyBehaviour::InitialiseClass, ATimmyBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ATimmyBehaviour), 16);

ATimmyBehaviour::~ATimmyBehaviour() {}

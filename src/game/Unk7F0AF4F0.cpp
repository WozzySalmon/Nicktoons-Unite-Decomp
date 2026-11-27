// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJimmyBehaviour: the TClass object, GetClass, the functions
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

class AJimmyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~AJimmyBehaviour();

    AJimmyBehaviour() __asm__("fn_7F0AF560");

    TUINT8 m_aUnk[0x110c];
};

TClass *AJimmyBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJimmyBehaviour::CreateTObject() { return (TObject *)new AJimmyBehaviour(); }
TObject *AJimmyBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AJimmyBehaviour(); }
void AJimmyBehaviour::InitialiseClass() {}
void AJimmyBehaviour::DeinitialiseClass() {}
TClass AJimmyBehaviour::ms_oClass("AJimmyBehaviour", &APlayerBehaviour::ms_oClass, AJimmyBehaviour::CreateTObject, AJimmyBehaviour::CreateTObjectInPlace,
                       AJimmyBehaviour::InitialiseClass, AJimmyBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AJimmyBehaviour), 16);

AJimmyBehaviour::~AJimmyBehaviour() {}

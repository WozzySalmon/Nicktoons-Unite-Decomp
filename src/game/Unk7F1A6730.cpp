// Stub written by tools/gen_class_stubs.py: only the registration of
// class AZombieBehaviour: the TClass object, GetClass, the functions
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

class AZombieBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~AZombieBehaviour() {};

    AZombieBehaviour() __asm__("fn_7F1A67A0");

    TUINT8 m_aUnk[0xdc];
};

TClass *AZombieBehaviour::GetClass() const { return &ms_oClass; }
TObject *AZombieBehaviour::CreateTObject() { return (TObject *)new AZombieBehaviour(); }
TObject *AZombieBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AZombieBehaviour(); }
void AZombieBehaviour::InitialiseClass() {}
void AZombieBehaviour::DeinitialiseClass() {}
TClass AZombieBehaviour::ms_oClass("AZombieBehaviour", &AAIBehaviour::ms_oClass, AZombieBehaviour::CreateTObject, AZombieBehaviour::CreateTObjectInPlace,
                       AZombieBehaviour::InitialiseClass, AZombieBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AZombieBehaviour), 16);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFishBehaviour: the TClass object, GetClass, the functions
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

class AJellyFishBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~AJellyFishBehaviour();

    AJellyFishBehaviour() __asm__("fn_7F0D5384");

    TUINT8 m_aUnk[0xdc];
};

TClass *AJellyFishBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJellyFishBehaviour::CreateTObject() { return (TObject *)new AJellyFishBehaviour(); }
TObject *AJellyFishBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AJellyFishBehaviour(); }
void AJellyFishBehaviour::InitialiseClass() {}
void AJellyFishBehaviour::DeinitialiseClass() {}
TClass AJellyFishBehaviour::ms_oClass("AJellyFishBehaviour", &AAIBehaviour::ms_oClass, AJellyFishBehaviour::CreateTObject, AJellyFishBehaviour::CreateTObjectInPlace,
                       AJellyFishBehaviour::InitialiseClass, AJellyFishBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AJellyFishBehaviour), 16);

AJellyFishBehaviour::~AJellyFishBehaviour() {}

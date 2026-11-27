// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABikiniBottomRebelBehaviour: the TClass object, GetClass, the functions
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

class ABikiniBottomRebelBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~ABikiniBottomRebelBehaviour();

    ABikiniBottomRebelBehaviour() __asm__("fn_7F0ADEB8");

    TUINT8 m_aUnk[0xdc];
};

TClass *ABikiniBottomRebelBehaviour::GetClass() const { return &ms_oClass; }
TObject *ABikiniBottomRebelBehaviour::CreateTObject() { return (TObject *)new ABikiniBottomRebelBehaviour(); }
TObject *ABikiniBottomRebelBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABikiniBottomRebelBehaviour(); }
void ABikiniBottomRebelBehaviour::InitialiseClass() {}
void ABikiniBottomRebelBehaviour::DeinitialiseClass() {}
TClass ABikiniBottomRebelBehaviour::ms_oClass("ABikiniBottomRebelBehaviour", &AAIBehaviour::ms_oClass, ABikiniBottomRebelBehaviour::CreateTObject, ABikiniBottomRebelBehaviour::CreateTObjectInPlace,
                       ABikiniBottomRebelBehaviour::InitialiseClass, ABikiniBottomRebelBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(ABikiniBottomRebelBehaviour), 16);

ABikiniBottomRebelBehaviour::~ABikiniBottomRebelBehaviour() {}

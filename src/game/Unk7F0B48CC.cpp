// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandyBehaviourEscort: the TClass object, GetClass, the functions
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

class ASandyBehaviourEscort : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~ASandyBehaviourEscort();

    ASandyBehaviourEscort() __asm__("fn_7F0B493C");

    TUINT8 m_aUnk[0xfc];
};

TClass *ASandyBehaviourEscort::GetClass() const { return &ms_oClass; }
TObject *ASandyBehaviourEscort::CreateTObject() { return (TObject *)new ASandyBehaviourEscort(); }
TObject *ASandyBehaviourEscort::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandyBehaviourEscort(); }
void ASandyBehaviourEscort::InitialiseClass() {}
void ASandyBehaviourEscort::DeinitialiseClass() {}
TClass ASandyBehaviourEscort::ms_oClass("ASandyBehaviourEscort", &AAIBehaviour::ms_oClass, ASandyBehaviourEscort::CreateTObject, ASandyBehaviourEscort::CreateTObjectInPlace,
                       ASandyBehaviourEscort::InitialiseClass, ASandyBehaviourEscort::DeinitialiseClass, 0x10000,
                       sizeof(ASandyBehaviourEscort), 16);

ASandyBehaviourEscort::~ASandyBehaviourEscort() {}

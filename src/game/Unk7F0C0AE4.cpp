// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEnemyBehaviour: the TClass object, GetClass, the functions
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

class AEnemyBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~AEnemyBehaviour() {};

    TUINT8 m_aUnk[0x11c];
};

TClass *AEnemyBehaviour::GetClass() const { return &ms_oClass; }
TClass AEnemyBehaviour::ms_oClass("AEnemyBehaviour", &AAIBehaviour::ms_oClass, AEnemyBehaviour::CreateTObject, AEnemyBehaviour::CreateTObjectInPlace,
                       AEnemyBehaviour::InitialiseClass, AEnemyBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AEnemyBehaviour), 16);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEnemyTrigger: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AEnemyTrigger : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AEnemyTrigger();

    AEnemyTrigger() __asm__("fn_7F0C77E0");

    TUINT8 m_aUnk[0x1b4];
};

TClass *AEnemyTrigger::GetClass() const { return &ms_oClass; }
TObject *AEnemyTrigger::CreateTObject() { return new AEnemyTrigger(); }
TObject *AEnemyTrigger::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AEnemyTrigger(); }
void AEnemyTrigger::InitialiseClass() {}
void AEnemyTrigger::DeinitialiseClass() {}
TClass AEnemyTrigger::ms_oClass("AEnemyTrigger", &ANTWorldEntity::ms_oClass, AEnemyTrigger::CreateTObject, AEnemyTrigger::CreateTObjectInPlace,
                       AEnemyTrigger::InitialiseClass, AEnemyTrigger::DeinitialiseClass, 0x10000,
                       sizeof(AEnemyTrigger), 16);

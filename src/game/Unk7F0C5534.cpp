// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEnemySchedule: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAISchedule {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AAISchedule();
    static TClass ms_oClass;
};

class AEnemySchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~AEnemySchedule() {};

    AEnemySchedule() __asm__("fn_7F0C559C");

    TUINT8 m_aUnk[0x54];
};

TClass *AEnemySchedule::GetClass() const { return &ms_oClass; }
TObject *AEnemySchedule::CreateTObject() { return (TObject *)new AEnemySchedule(); }
TObject *AEnemySchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEnemySchedule(); }
void AEnemySchedule::DeinitialiseClass() {}
TClass AEnemySchedule::ms_oClass("AEnemySchedule", &AAISchedule::ms_oClass, AEnemySchedule::CreateTObject, AEnemySchedule::CreateTObjectInPlace,
                       AEnemySchedule::InitialiseClass, AEnemySchedule::DeinitialiseClass, 0x10000,
                       sizeof(AEnemySchedule), 4);

// Stub written by tools/gen_class_stubs.py: only the registration of
// class AZombieSchedule: the TClass object, GetClass, the functions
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

class AZombieSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~AZombieSchedule() {};

    TUINT8 m_aUnk[0x40];
};

TClass *AZombieSchedule::GetClass() const { return &ms_oClass; }
void AZombieSchedule::DeinitialiseClass() {}
TClass AZombieSchedule::ms_oClass("AZombieSchedule", &AAISchedule::ms_oClass, AZombieSchedule::CreateTObject, AZombieSchedule::CreateTObjectInPlace,
                       AZombieSchedule::InitialiseClass, AZombieSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AZombieSchedule), 4);

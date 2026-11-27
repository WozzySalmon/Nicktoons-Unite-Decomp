// Stub written by tools/gen_class_stubs.py: only the registration of
// class APlayerSchedule: the TClass object, GetClass, the functions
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

class APlayerSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~APlayerSchedule() {};

    TUINT8 m_aUnk[0x5c];
};

TClass *APlayerSchedule::GetClass() const { return &ms_oClass; }
void APlayerSchedule::DeinitialiseClass() {}
TClass APlayerSchedule::ms_oClass("APlayerSchedule", &AAISchedule::ms_oClass, APlayerSchedule::CreateTObject, APlayerSchedule::CreateTObjectInPlace,
                       APlayerSchedule::InitialiseClass, APlayerSchedule::DeinitialiseClass, 0x10000,
                       sizeof(APlayerSchedule), 16);

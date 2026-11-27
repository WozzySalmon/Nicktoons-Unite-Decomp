// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADoodleBobSchedule: the TClass object, GetClass, the functions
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

class ADoodleBobSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~ADoodleBobSchedule();

    ADoodleBobSchedule() __asm__("fn_7F0AF1D8");

    TUINT8 m_aUnk[0x3c];
};

TClass *ADoodleBobSchedule::GetClass() const { return &ms_oClass; }
TObject *ADoodleBobSchedule::CreateTObject() { return (TObject *)new ADoodleBobSchedule(); }
TObject *ADoodleBobSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADoodleBobSchedule(); }
void ADoodleBobSchedule::DeinitialiseClass() {}
TClass ADoodleBobSchedule::ms_oClass("ADoodleBobSchedule", &AAISchedule::ms_oClass, ADoodleBobSchedule::CreateTObject, ADoodleBobSchedule::CreateTObjectInPlace,
                       ADoodleBobSchedule::InitialiseClass, ADoodleBobSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ADoodleBobSchedule), 4);

ADoodleBobSchedule::~ADoodleBobSchedule() {}

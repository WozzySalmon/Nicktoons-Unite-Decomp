// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASanyEscortSchedule: the TClass object, GetClass, the functions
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

class ASanyEscortSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~ASanyEscortSchedule() {};

    ASanyEscortSchedule() __asm__("fn_7F0B5770");

    TUINT8 m_aUnk[0x3c];
};

TClass *ASanyEscortSchedule::GetClass() const { return &ms_oClass; }
TObject *ASanyEscortSchedule::CreateTObject() { return (TObject *)new ASanyEscortSchedule(); }
TObject *ASanyEscortSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASanyEscortSchedule(); }
void ASanyEscortSchedule::DeinitialiseClass() {}
TClass ASanyEscortSchedule::ms_oClass("ASanyEscortSchedule", &AAISchedule::ms_oClass, ASanyEscortSchedule::CreateTObject, ASanyEscortSchedule::CreateTObjectInPlace,
                       ASanyEscortSchedule::InitialiseClass, ASanyEscortSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ASanyEscortSchedule), 4);

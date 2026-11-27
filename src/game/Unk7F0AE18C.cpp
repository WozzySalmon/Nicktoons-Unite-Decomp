// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABikiniBottomRebelSchedule: the TClass object, GetClass, the functions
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

class ABikiniBottomRebelSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~ABikiniBottomRebelSchedule();

    ABikiniBottomRebelSchedule() __asm__("fn_7F0AE24C");

    TUINT8 m_aUnk[0x3c];
};

TClass *ABikiniBottomRebelSchedule::GetClass() const { return &ms_oClass; }
TObject *ABikiniBottomRebelSchedule::CreateTObject() { return (TObject *)new ABikiniBottomRebelSchedule(); }
TObject *ABikiniBottomRebelSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABikiniBottomRebelSchedule(); }
void ABikiniBottomRebelSchedule::DeinitialiseClass() {}
TClass ABikiniBottomRebelSchedule::ms_oClass("ABikiniBottomRebelSchedule", &AAISchedule::ms_oClass, ABikiniBottomRebelSchedule::CreateTObject, ABikiniBottomRebelSchedule::CreateTObjectInPlace,
                       ABikiniBottomRebelSchedule::InitialiseClass, ABikiniBottomRebelSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ABikiniBottomRebelSchedule), 4);

ABikiniBottomRebelSchedule::~ABikiniBottomRebelSchedule() {}

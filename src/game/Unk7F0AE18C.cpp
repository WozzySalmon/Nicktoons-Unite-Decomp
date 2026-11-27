// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABikiniBottomRebelSchedule: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAISchedule {
public:
    static TClass ms_oClass;
};

class ABikiniBottomRebelSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x3c];
};

TClass *ABikiniBottomRebelSchedule::GetClass() const { return &ms_oClass; }
void ABikiniBottomRebelSchedule::DeinitialiseClass() {}
TClass ABikiniBottomRebelSchedule::ms_oClass("ABikiniBottomRebelSchedule", &AAISchedule::ms_oClass, ABikiniBottomRebelSchedule::CreateTObject, ABikiniBottomRebelSchedule::CreateTObjectInPlace,
                       ABikiniBottomRebelSchedule::InitialiseClass, ABikiniBottomRebelSchedule::DeinitialiseClass, 0x10000,
                       sizeof(ABikiniBottomRebelSchedule), 4);

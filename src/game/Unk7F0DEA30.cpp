// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGhostPirateSchedule: the TClass object, GetClass and the functions
// the TClass is built from (a non-empty initialise function stays the
// original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGhostSchedule {
public:
    static TClass ms_oClass;
};

class AGhostPirateSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x8c];
};

TClass *AGhostPirateSchedule::GetClass() const { return &ms_oClass; }
void AGhostPirateSchedule::DeinitialiseClass() {}
TClass AGhostPirateSchedule::ms_oClass("AGhostPirateSchedule", &AGhostSchedule::ms_oClass, AGhostPirateSchedule::CreateTObject, AGhostPirateSchedule::CreateTObjectInPlace,
                       AGhostPirateSchedule::InitialiseClass, AGhostPirateSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AGhostPirateSchedule), 16);

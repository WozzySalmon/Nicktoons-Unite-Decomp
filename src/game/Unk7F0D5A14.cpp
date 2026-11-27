// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFishSchedule: the TClass object, GetClass and the functions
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

class AJellyFishSchedule {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x3c];
};

TClass *AJellyFishSchedule::GetClass() const { return &ms_oClass; }
void AJellyFishSchedule::DeinitialiseClass() {}
TClass AJellyFishSchedule::ms_oClass("AJellyFishSchedule", &AAISchedule::ms_oClass, AJellyFishSchedule::CreateTObject, AJellyFishSchedule::CreateTObjectInPlace,
                       AJellyFishSchedule::InitialiseClass, AJellyFishSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AJellyFishSchedule), 4);

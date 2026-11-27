// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFishHarvesterSchedule: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemySchedule {
public:
    static TClass ms_oClass;
};

class AJellyFishHarvesterSchedule {
    TDECLARE_CLASS();

public:
    AJellyFishHarvesterSchedule() __asm__("fn_7F0E82DC");

    TUINT8 m_aUnk[0x54];
};

TClass *AJellyFishHarvesterSchedule::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvesterSchedule::CreateTObject() { return (TObject *)new AJellyFishHarvesterSchedule(); }
TObject *AJellyFishHarvesterSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AJellyFishHarvesterSchedule(); }
void AJellyFishHarvesterSchedule::DeinitialiseClass() {}
TClass AJellyFishHarvesterSchedule::ms_oClass("AJellyFishHarvesterSchedule", &AEnemySchedule::ms_oClass, AJellyFishHarvesterSchedule::CreateTObject, AJellyFishHarvesterSchedule::CreateTObjectInPlace,
                       AJellyFishHarvesterSchedule::InitialiseClass, AJellyFishHarvesterSchedule::DeinitialiseClass, 0x10000,
                       sizeof(AJellyFishHarvesterSchedule), 4);

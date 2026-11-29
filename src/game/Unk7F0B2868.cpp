// Stub written by tools/gen_class_stubs.py: only the registration of
// class APlayerSchedule: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The classes are the shared ones in
// include/game/APlayerSchedule.h. The rest of the unit is still the
// original's code.
#include <new>
#include "game/APlayerSchedule.h"

TClass *APlayerSchedule::GetClass() const { return &ms_oClass; }
TObject *APlayerSchedule::CreateTObject() { return (TObject *)new APlayerSchedule(); }
TObject *APlayerSchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APlayerSchedule(); }
void APlayerSchedule::DeinitialiseClass() {}
TClass APlayerSchedule::ms_oClass("APlayerSchedule", &AAISchedule::ms_oClass, APlayerSchedule::CreateTObject, APlayerSchedule::CreateTObjectInPlace,
                       APlayerSchedule::InitialiseClass, APlayerSchedule::DeinitialiseClass, 0x10000,
                       sizeof(APlayerSchedule), 16);

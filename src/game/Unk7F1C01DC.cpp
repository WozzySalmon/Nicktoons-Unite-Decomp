// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AAISchedule and AAISchedulePure: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The classes are the shared ones in
// include/game/AAISchedule.h. The rest of the unit is still the
// original's code.
#include <new>
#include "game/AAISchedule.h"

TClass *AAISchedule::GetClass() const { return &ms_oClass; }
TObject *AAISchedule::CreateTObject() { return (TObject *)new AAISchedule(); }
TObject *AAISchedule::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAISchedule(); }
void AAISchedule::InitialiseClass() {}
void AAISchedule::DeinitialiseClass() {}
TClass AAISchedule::ms_oClass("AAISchedule", &AAISchedulePure::ms_oClass, AAISchedule::CreateTObject, AAISchedule::CreateTObjectInPlace,
                       AAISchedule::InitialiseClass, AAISchedule::DeinitialiseClass, 0x10000,
                       sizeof(AAISchedule), 4);

TDEFINE_CLASS_NORUNTIME(AAISchedulePure, ANTEntityComponent, 0x10000, 1);

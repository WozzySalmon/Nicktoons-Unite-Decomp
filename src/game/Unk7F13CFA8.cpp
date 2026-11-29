// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWorldPropAnimated: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class is the shared one in
// include/game/AWorldPropAnimated.h. The rest of the unit is still the
// original's code.
#include <new>
#include "game/AWorldPropAnimated.h"

TClass *AWorldPropAnimated::GetClass() const { return &ms_oClass; }
TObject *AWorldPropAnimated::CreateTObject() { return new AWorldPropAnimated(); }
TObject *AWorldPropAnimated::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWorldPropAnimated(); }
void AWorldPropAnimated::InitialiseClass() {}
void AWorldPropAnimated::DeinitialiseClass() {}
TClass AWorldPropAnimated::ms_oClass("AWorldPropAnimated", &ANTWorldEntityAnimated::ms_oClass, AWorldPropAnimated::CreateTObject, AWorldPropAnimated::CreateTObjectInPlace,
                       AWorldPropAnimated::InitialiseClass, AWorldPropAnimated::DeinitialiseClass, 0x10000,
                       sizeof(AWorldPropAnimated), 16);

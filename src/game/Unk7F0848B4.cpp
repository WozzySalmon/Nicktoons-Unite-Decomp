// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTWorldEntityAnimated: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class is the shared one in
// include/game/ANTWorldEntityAnimated.h. The rest of the unit is still
// the original's code.
#include <new>
#include "game/ANTWorldEntityAnimated.h"

TClass *ANTWorldEntityAnimated::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntityAnimated::CreateTObject() { return new ANTWorldEntityAnimated(); }
TObject *ANTWorldEntityAnimated::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntityAnimated(); }
void ANTWorldEntityAnimated::InitialiseClass() {}
void ANTWorldEntityAnimated::DeinitialiseClass() {}
TClass ANTWorldEntityAnimated::ms_oClass("ANTWorldEntityAnimated", &ANTWorldEntity::ms_oClass, ANTWorldEntityAnimated::CreateTObject, ANTWorldEntityAnimated::CreateTObjectInPlace,
                       ANTWorldEntityAnimated::InitialiseClass, ANTWorldEntityAnimated::DeinitialiseClass, 0x10000,
                       sizeof(ANTWorldEntityAnimated), 16);

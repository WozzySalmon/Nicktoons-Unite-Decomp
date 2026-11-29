// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTWorldEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class is declared in
// include/game/ANTWorldEntity.h. The rest of the unit is still the
// original's code.
#include <new>
#include "game/ANTWorldEntity.h"

TClass *ANTWorldEntity::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntity::CreateTObject() { return new ANTWorldEntity(); }
TObject *ANTWorldEntity::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntity(); }
void ANTWorldEntity::InitialiseClass() {}
void ANTWorldEntity::DeinitialiseClass() {}
TClass ANTWorldEntity::ms_oClass("ANTWorldEntity", &TObject::ms_oClass, ANTWorldEntity::CreateTObject, ANTWorldEntity::CreateTObjectInPlace,
                       ANTWorldEntity::InitialiseClass, ANTWorldEntity::DeinitialiseClass, 0x10000,
                       sizeof(ANTWorldEntity), 16);

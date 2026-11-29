// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTWorldEntityStaticMesh: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class is the shared one in
// include/game/ANTWorldEntityStaticMesh.h. The rest of the unit is still the
// original's code.
#include <new>
#include "game/ANTWorldEntityStaticMesh.h"

TClass *ANTWorldEntityStaticMesh::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntityStaticMesh::CreateTObject() { return new ANTWorldEntityStaticMesh(); }
TObject *ANTWorldEntityStaticMesh::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntityStaticMesh(); }
void ANTWorldEntityStaticMesh::InitialiseClass() {}
void ANTWorldEntityStaticMesh::DeinitialiseClass() {}
TClass ANTWorldEntityStaticMesh::ms_oClass("ANTWorldEntityStaticMesh", &ANTWorldEntity::ms_oClass, ANTWorldEntityStaticMesh::CreateTObject, ANTWorldEntityStaticMesh::CreateTObjectInPlace,
                       ANTWorldEntityStaticMesh::InitialiseClass, ANTWorldEntityStaticMesh::DeinitialiseClass, 0x10000,
                       sizeof(ANTWorldEntityStaticMesh), 16);

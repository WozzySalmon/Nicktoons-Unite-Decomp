// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWorldPropStatic: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class is the shared one in
// include/game/AWorldPropStatic.h. The rest of the unit is still the
// original's code.
#include <new>
#include "game/AWorldPropStatic.h"

TClass *AWorldPropStatic::GetClass() const { return &ms_oClass; }
TObject *AWorldPropStatic::CreateTObject() { return new AWorldPropStatic(); }
TObject *AWorldPropStatic::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWorldPropStatic(); }
void AWorldPropStatic::InitialiseClass() {}
void AWorldPropStatic::DeinitialiseClass() {}
TClass AWorldPropStatic::ms_oClass("AWorldPropStatic", &ANTWorldEntityStaticMesh::ms_oClass, AWorldPropStatic::CreateTObject, AWorldPropStatic::CreateTObjectInPlace,
                       AWorldPropStatic::InitialiseClass, AWorldPropStatic::DeinitialiseClass, 0x10000,
                       sizeof(AWorldPropStatic), 16);

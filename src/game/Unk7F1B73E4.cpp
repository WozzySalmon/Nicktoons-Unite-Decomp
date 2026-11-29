// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAIBehaviour: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class is the shared one in
// include/game/AAIBehaviour.h. The rest of the unit is still the
// original's code.
#include <new>
#include "game/AAIBehaviour.h"

TClass *AAIBehaviour::GetClass() const { return &ms_oClass; }
TObject *AAIBehaviour::CreateTObject() { return (TObject *)new AAIBehaviour(); }
TObject *AAIBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAIBehaviour(); }
void AAIBehaviour::InitialiseClass() {}
void AAIBehaviour::DeinitialiseClass() {}
TClass AAIBehaviour::ms_oClass("AAIBehaviour", &ANTEntityComponent::ms_oClass, AAIBehaviour::CreateTObject, AAIBehaviour::CreateTObjectInPlace,
                       AAIBehaviour::InitialiseClass, AAIBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AAIBehaviour), 16);

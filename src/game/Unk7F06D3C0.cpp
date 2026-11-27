// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANickToonsWorldState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldGameState {
public:
    static TClass ms_oClass;
};

class ANickToonsWorldState {
    TDECLARE_CLASS();

public:
    ANickToonsWorldState() __asm__("fn_7F06D750");

    TUINT8 m_aUnk[0x128];
};

TClass *ANickToonsWorldState::GetClass() const { return &ms_oClass; }
TObject *ANickToonsWorldState::CreateTObject() { return (TObject *)new ANickToonsWorldState(); }
TObject *ANickToonsWorldState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANickToonsWorldState(); }
void ANickToonsWorldState::InitialiseClass() {}
void ANickToonsWorldState::DeinitialiseClass() {}
TClass ANickToonsWorldState::ms_oClass("ANickToonsWorldState", &ANTWorldGameState::ms_oClass, ANickToonsWorldState::CreateTObject, ANickToonsWorldState::CreateTObjectInPlace,
                       ANickToonsWorldState::InitialiseClass, ANickToonsWorldState::DeinitialiseClass, 0x10000,
                       sizeof(ANickToonsWorldState), 4);
